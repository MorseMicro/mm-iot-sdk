/*
 * Copyright 2025 Morse Micro
 * SPDX-License-Identifier: GPL-3.0-or-later OR LicenseRef-MorseMicroCommercial
 */

#include "umac_relay.h"
#include "umac/config/umac_config.h"
#include "umac/supplicant_shim/umac_supp_shim.h"
#include "umac/umac_root_data.h"
#include "umac_relay_private.h"

#include "mmlog.h"
#include "mmpkt.h"

#include "dot11/dot11_utils.h"
#include "umac/ap/umac_ap.h"
#include "umac/connection/umac_connection.h"
#include "umac/core/umac_core.h"
#include "umac/datapath/umac_datapath.h"
#include "umac/frames/s1g_action.h"
#include "umac/ies/morse_ie.h"
#include "umac/interface/umac_interface.h"

#if defined(ENABLE_MMWLAN_RELAY) && ENABLE_MMWLAN_RELAY

#define ADDRESS_UPDATE_LATENCY_MS                 (100)
#define ADDRESS_UPDATE_RETRY_INTERVAL_MS          (1000)
#define ADDRESS_UPDATE_RETRY_ON_ERROR_INTERVAL_MS (100)

static void umac_relay_refresh_connection(struct umac_data *umacd)
{
    umac_connection_process_disassoc_req(umacd, NULL);
}

static bool is_root(struct umac_relay_data *data)
{
    MMOSAL_DEV_ASSERT(data);
    return !data->depth;
}

static bool has_relay_ap_registered(struct umac_relay_data *data)
{
    MMOSAL_DEV_ASSERT(data);
    return data->args.relay_ap_args != NULL;
}

bool umac_relay_validate_relay_ap_args(const struct mmwlan_relay_ap_args *args)
{
    if (mm_mac_addr_is_multicast(args->bssid))
    {
        return false;
    }

    if (args->max_stas > MMWLAN_AP_MAX_STAS_LIMIT)
    {
        MMLOG_ERR("Unable to support %u STAs\n", args->max_stas);
        return false;
    }

    return true;
}

bool umac_relay_validate_relay_args(const struct mmwlan_relay_args *args)
{
    if (args == NULL)
    {
        return false;
    }

    if (args->root_ap_args != NULL)
    {
        if (args->relay_ap_args != NULL || args->relay_sta_args != NULL)
        {
            return false;
        }
    }
    else if (args->relay_sta_args != NULL)
    {
        if (!umac_connection_validate_sta_args(args->relay_sta_args))
        {
            return false;
        }

        if (args->relay_ap_args != NULL && !umac_relay_validate_relay_ap_args(args->relay_ap_args))
        {
            return false;
        }
    }
    else
    {
        return false;
    }

    return true;
}

void umac_relay_do_status_update(struct umac_data *umacd, enum mmwlan_sta_state state)
{
    struct mmwlan_relay_status status = {
        .state = umac_relay_get_state(umacd),
        .sta_state = state,
        .depth = umac_relay_get_depth(umacd),
    };
    MMLOG_INF("State: %d, STA: %d, depth: %u\n", status.state, status.sta_state, status.depth);
    struct umac_root_data *rootd = umac_data_get_root(umacd);
    if (rootd->relay_status_cb)
    {
        rootd->relay_status_cb(&status, rootd->relay_status_cb_arg);
    }
}

static void ap_action_done_cb(struct umac_data *umacd, void *arg, enum mmwlan_status status)
{
    MM_UNUSED(arg);
    MMOSAL_ASSERT(status == MMWLAN_SUCCESS);
    umac_relay_do_status_update(umacd, umac_connection_get_state(umacd));
}

static void umac_relay_send_reachable_address_update(void *arg1, void *arg2)
{
    struct umac_data *umacd = (struct umac_data *)arg1;
    MM_UNUSED(arg2);
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        return;
    }

    struct umac_sta_data *stad = umac_connection_get_stad(umacd);
    if (stad == NULL)
    {
        MMLOG_INF("Not attempting Reachable Address Update: not connected\n");
        umac_core_register_timeout(umacd,
                                   ADDRESS_UPDATE_RETRY_INTERVAL_MS,
                                   umac_relay_send_reachable_address_update,
                                   umacd,
                                   data);
        return;
    }

    const uint8_t *bssid = umac_sta_data_peek_bssid(stad);
    if (bssid == NULL)
    {
        MMLOG_WRN("Not attempting Reachable Address Update: NULL BSSID\n");
        umac_core_register_timeout(umacd,
                                   ADDRESS_UPDATE_RETRY_INTERVAL_MS,
                                   umac_relay_send_reachable_address_update,
                                   umacd,
                                   data);
        return;
    }

    const uint8_t *own_addr = umac_interface_peek_mac_addr(stad);
    if (own_addr == NULL)
    {
        MMLOG_WRN("Not attempting Reachable Address Update: NULL MAC address\n");
        umac_core_register_timeout(umacd,
                                   ADDRESS_UPDATE_RETRY_INTERVAL_MS,
                                   umac_relay_send_reachable_address_update,
                                   umacd,
                                   data);
        return;
    }

    struct mmpkt *pkt = NULL;

    enum mmwlan_status status = umac_relay_get_update_packet(umacd, data, bssid, own_addr, &pkt);

    if (status == MMWLAN_NOT_FOUND)
    {
        return;
    }

    if (status != MMWLAN_SUCCESS)
    {
        MMLOG_WRN("Failed to generate Reachable Address Update\n");
        umac_core_register_timeout(umacd,
                                   ADDRESS_UPDATE_RETRY_ON_ERROR_INTERVAL_MS,
                                   umac_relay_send_reachable_address_update,
                                   umacd,
                                   data);
        return;
    }

    status = umac_datapath_tx_mgmt_frame(stad, pkt);
    if (status != MMWLAN_SUCCESS)
    {
        MMLOG_WRN("Failed to queue Reachable Address Update\n");
    }

    umac_core_register_timeout(umacd,
                               ADDRESS_UPDATE_RETRY_INTERVAL_MS,
                               umac_relay_send_reachable_address_update,
                               umacd,
                               data);
}

static void schedule_update(struct umac_data *umacd, struct umac_relay_data *data)
{
    if (!umac_core_is_timeout_registered(umacd,
                                         umac_relay_send_reachable_address_update,
                                         umacd,
                                         data))
    {
        umac_core_register_timeout(umacd,
                                   data->reachable_update_latency_ms,
                                   umac_relay_send_reachable_address_update,
                                   umacd,
                                   data);
    }
}

static enum mmwlan_status umac_relay_start_relay_ap(struct umac_data *umacd,
                                                    struct umac_relay_data *data)
{
    MMLOG_DBG("Start relay ap.\n");
    if (!has_relay_ap_registered(data) ||
        umac_ap_enabled(umacd) ||
        umac_connection_get_state(umacd) != MMWLAN_STA_CONNECTED)
    {
        return MMWLAN_UNAVAILABLE;
    }

    const struct mmwlan_relay_ap_args *relay_args = data->args.relay_ap_args;
    MMOSAL_DEV_ASSERT(relay_args != NULL);
    const struct mmwlan_sta_args *sta_args = umac_connection_get_sta_args(umacd);
    MMOSAL_DEV_ASSERT(sta_args != NULL);

    struct mmwlan_ap_args args = MMWLAN_AP_ARGS_INIT;

    memcpy(args.ssid, sta_args->ssid, sizeof(args.ssid));
    args.ssid_len = sta_args->ssid_len;
    memcpy(args.bssid, relay_args->bssid, sizeof(args.bssid));
    args.security_type = sta_args->security_type;
    memcpy(args.passphrase, sta_args->passphrase, sizeof(args.passphrase));
    args.passphrase_len = sta_args->passphrase_len;
    args.pmf_mode = sta_args->pmf_mode;
    memcpy(args.sae_owe_ec_groups, sta_args->sae_owe_ec_groups, sizeof(args.sae_owe_ec_groups));
    args.op_class = 0;
    args.s1g_chan_num = 0;
    args.beacon_interval_tus = relay_args->beacon_interval_tus;
    args.dtim_period = relay_args->dtim_period;
    args.pri_bw_mhz = 0;
    args.pri_1mhz_chan_idx = 0;
    args.sta_status_cb = relay_args->sta_status_cb;
    args.sta_status_cb_arg = relay_args->sta_status_cb_arg;
    args.max_stas = relay_args->max_stas;
    args.async_start = false;

    return umac_ap_enable_ap(umacd, &args, ap_action_done_cb, NULL);
}

static enum mmwlan_status umac_relay_stop_relay_ap(struct umac_data *umacd,
                                                   struct umac_relay_data *data)
{
    if (!has_relay_ap_registered(data) || !umac_ap_enabled(umacd))
    {
        return MMWLAN_SUCCESS;
    }

    return umac_ap_disable_ap(umacd, ap_action_done_cb, NULL);
}

static void relay_root_lost_timeout(void *arg1, void *arg2)
{
    MMLOG_WRN("Relay recovery timed out. Restarting...\n");
    MM_UNUSED(arg2);
    struct umac_data *umacd = (struct umac_data *)arg1;
    struct umac_relay_data *data = umac_data_get_relay(umacd);

    enum mmwlan_status status = umac_relay_stop_relay_ap(umacd, data);
    if (status != MMWLAN_SUCCESS)
    {
        MMLOG_ERR("Remove AP failed with code %d\n", status);
    }

    data->depth = MMWLAN_RELAY_DEPTH_UNKNOWN;
    data->recover_depth = MMWLAN_RELAY_DEPTH_UNKNOWN;

    umac_relay_refresh_connection(umacd);
}

enum mmwlan_status umac_relay_enable(struct umac_data *umacd, const struct mmwlan_relay_args *args)
{
    if (umac_data_get_relay(umacd))
    {
        MMLOG_WRN("Relay already active\n");
        return MMWLAN_UNAVAILABLE;
    }

    if (umac_connection_get_state(umacd) != MMWLAN_STA_DISABLED || umac_ap_enabled(umacd))
    {
        MMLOG_WRN("Must start relay before STA and AP\n");
        return MMWLAN_UNAVAILABLE;
    }

    if (!umac_relay_validate_relay_args(args))
    {
        return MMWLAN_INVALID_ARGUMENT;
    }

    unsigned forwarding_table_size = args->forwarding_table_size;
    if (forwarding_table_size == 0)
    {
        forwarding_table_size = MMWLAN_RELAY_DEFAULT_FORWARDING_TABLE_SIZE;
    }

    struct umac_relay_data *data = umac_data_alloc_relay(
        umacd,
        (sizeof(*data) + sizeof(data->table_pool[0]) * forwarding_table_size));
    if (data == NULL)
    {
        return MMWLAN_NO_MEM;
    }

    data->args = *args;
    if (args->relay_ap_args)
    {
        data->_relay_ap_args = *args->relay_ap_args;
        data->args.relay_ap_args = &data->_relay_ap_args;
    }

    data->args.relay_sta_args = NULL;
    data->args.root_ap_args = NULL;

    data->args.forwarding_table_size = forwarding_table_size;
    data->reachable_update_latency_ms = ADDRESS_UPDATE_LATENCY_MS;

    data->depth = (args->root_ap_args != NULL) ? 0 : MMWLAN_RELAY_DEPTH_UNKNOWN;
    data->recover_depth = data->depth;

    umac_relay_table_init(data);

    MMLOG_INF("S1G Relay enabled (%s node)\n", is_root(data) ? "root" : "non-root");
    return MMWLAN_SUCCESS;
}

enum mmwlan_status umac_relay_disable(struct umac_data *umacd)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        MMLOG_WRN("Relay not active\n");
        return MMWLAN_SUCCESS;
    }
    enum mmwlan_status status = MMWLAN_SUCCESS;

    MMOSAL_ASSERT(!umac_ap_enabled(umacd));

    status = umac_connection_stop(umacd);
    if (status != MMWLAN_SUCCESS)
    {
        MMLOG_ERR("%s tear down failed with code %d\n", "relay STA", status);
    }
    umac_core_cancel_timeout(umacd, relay_root_lost_timeout, umacd, NULL);
    umac_data_dealloc_relay(umacd);
    umac_relay_do_status_update(umacd, MMWLAN_STA_DISABLED);
    return MMWLAN_SUCCESS;
}

void umac_relay_emit_ies(struct umac_data *umacd,
                         struct consbuf *buf,
                         enum dot11_fc_type type,
                         enum dot11_fc_subtype subtype)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        return;
    }

    bool is_probe_req = (type == DOT11_FC_TYPE_MGMT && subtype == DOT11_FC_SUBTYPE_PROBE_REQ);
    bool is_probe_rsp = (type == DOT11_FC_TYPE_MGMT && subtype == DOT11_FC_SUBTYPE_PROBE_RSP);
    bool is_s1g_beacon = (type == DOT11_FC_TYPE_EXT && subtype == DOT11_FC_SUBTYPE_S1G_BEACON);

    if (is_probe_req || is_probe_rsp || is_s1g_beacon)
    {
        uint8_t depth = data->depth;
        if (is_probe_req)
        {
            uint8_t override_depth = umac_config_get_relay_depth_override(umacd);
            depth = override_depth ? override_depth : MM_MIN(depth, data->recover_depth);
        }
        ie_morse_s1g_relay_build(umacd, buf, depth);
    }
}

uint8_t umac_relay_get_depth(struct umac_data *umacd)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    return (data != NULL) ? data->depth : MMWLAN_RELAY_DEPTH_UNKNOWN;
}

static void relay_link_recovered(struct umac_data *umacd, struct umac_relay_data *data)
{
    MMLOG_DBG("Relay link recovered.\n");
    umac_core_cancel_timeout(umacd, relay_root_lost_timeout, umacd, NULL);

    if (has_relay_ap_registered(data) && !umac_ap_enabled(umacd))
    {
        enum mmwlan_status status = umac_relay_start_relay_ap(umacd, data);
        if (status != MMWLAN_SUCCESS)
        {
            MMLOG_ERR("Relay AP start failed with code %d\n", status);
            MMOSAL_ASSERT(0);
        }
    }
}

bool umac_relay_filter_scan_depth(struct umac_data *umacd, uint8_t *min, uint8_t *max)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    MMOSAL_DEV_ASSERT(min && max);
    if (data == NULL)
    {
        return false;
    }

    *min = 0;
    *max = MM_MIN(data->depth, data->recover_depth) - 1;

    uint8_t override_depth = umac_config_get_relay_depth_override(umacd);
    if (override_depth)
    {
        *min = override_depth - 1;
        *max = override_depth - 1;
    }
    return true;
}

void umac_relay_process_beacon_ies(struct umac_data *umacd, const uint8_t *ies, uint32_t ies_len)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        return;
    }

    if (umac_connection_get_state(umacd) != MMWLAN_STA_CONNECTED)
    {
        return;
    }

    uint8_t parent_depth = 0;

    {
        const struct dot11_ie_morse_s1g_relay *ie = ie_morse_s1g_relay_find(ies, ies_len);
        if (ie != NULL)
        {
            parent_depth = ie->depth;
        }
    }

    uint8_t new_depth = (parent_depth == MMWLAN_RELAY_DEPTH_UNKNOWN) ? MMWLAN_RELAY_DEPTH_UNKNOWN :
                                                                       (parent_depth + 1);
    if (new_depth == data->depth)
    {
        return;
    }

    if (new_depth == MMWLAN_RELAY_DEPTH_UNKNOWN)
    {
        MMLOG_WRN("Parent relay indicates path to root broken\n");
        data->recover_depth = data->depth;
        struct mmwlan_vif_state vif_state = {
            .vif = MMWLAN_VIF_STA,
            .link_state = MMWLAN_LINK_DOWN,
        };
        umac_interface_invoke_vif_state_cb(umacd, &vif_state);
        if (data->args.recovery_timeout_ms == 0 ||
            !umac_core_register_timeout(umacd,
                                        data->args.recovery_timeout_ms,
                                        relay_root_lost_timeout,
                                        umacd,
                                        NULL))
        {
            relay_root_lost_timeout(umacd, NULL);
        }
    }
    else
    {
        if (data->depth == MMWLAN_RELAY_DEPTH_UNKNOWN)
        {
            struct mmwlan_vif_state vif_state = {
                .vif = MMWLAN_VIF_STA,
                .link_state = MMWLAN_LINK_UP,
            };
            umac_interface_invoke_vif_state_cb(umacd, &vif_state);
        }
        uint8_t override_depth = umac_config_get_relay_depth_override(umacd);
        if (override_depth && new_depth != override_depth)
        {
            MMLOG_WRN("New depth %d does not match override depth %d. Finding new parent\n",
                      new_depth,
                      override_depth);
            umac_relay_refresh_connection(umacd);
            return;
        }
        MMOSAL_DEV_ASSERT(new_depth <= data->recover_depth);
        data->recover_depth = MMWLAN_RELAY_DEPTH_UNKNOWN;
        relay_link_recovered(umacd, data);
    }

    MMLOG_INF("Relay depth updated to %u (parent depth %u)\n", new_depth, parent_depth);
    data->depth = new_depth;

    umac_ap_signal_beacon_critical_update(umacd);

    umac_relay_do_status_update(umacd, umac_connection_get_state(umacd));
}

enum mmwlan_relay_state umac_relay_get_state(struct umac_data *umacd)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        return MMWLAN_RELAY_STATE_DISABLED;
    }
    if (is_root(data))
    {
        return MMWLAN_RELAY_STATE_ROOT;
    }
    return umac_ap_active(umacd) ? MMWLAN_RELAY_STATE_REPEATER : MMWLAN_RELAY_STATE_STA;
}

void umac_relay_process_data_frame(struct umac_sta_data *stad,
                                   enum mmwlan_vif rx_vif,
                                   uint8_t rx_tid,
                                   const struct dot11_data_hdr *data_hdr,
                                   uint16_t llc_ethertype,
                                   struct mmpktview **_rxbufview)
{
    struct umac_data *umacd = umac_sta_data_get_umacd(stad);
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        MMLOG_VRB("Relay not enabled\n");
        return;
    }

    const struct mmwlan_ap_args *ap_args = umac_ap_get_args(umacd);
    if (ap_args != NULL && ap_args->client_isolation)
    {
        MMLOG_VRB("Client isolation enabled\n");
        return;
    }

    const uint8_t *da = dot11_get_da(&data_hdr->base);
    struct umac_sta_data *sta_mode_stad = umac_connection_get_stad(umacd);
    if (sta_mode_stad != NULL && umac_interface_addr_matches_mac_addr(sta_mode_stad, da))
    {
        MMLOG_DBG("Packet destined for self -- do not relay\n");
        return;
    }

    bool is_multicast = mm_mac_addr_is_multicast(da);
    MMLOG_VRB("SA=" MM_MAC_ADDR_FMT ", DA=" MM_MAC_ADDR_FMT ", TA=" MM_MAC_ADDR_FMT
              ", RA=" MM_MAC_ADDR_FMT ", MC? %u\n",
              MM_MAC_ADDR_VAL(dot11_get_sa_data(data_hdr)),
              MM_MAC_ADDR_VAL(da),
              MM_MAC_ADDR_VAL(dot11_get_ta(&data_hdr->base)),
              MM_MAC_ADDR_VAL(dot11_get_ra(&data_hdr->base)),
              is_multicast);

    const uint8_t *ra = NULL;
    const uint8_t *sa = NULL;
    uint16_t vif_id = MMDRV_VIF_ID_INVALID;

    struct mmpktview *rxbufview = *_rxbufview;

    if (is_multicast)
    {
        if (rx_vif == MMWLAN_VIF_AP && !is_root(data))
        {

            if (sta_mode_stad != NULL)
            {
                ra = umac_sta_data_peek_bssid(sta_mode_stad);
                sa = dot11_get_sa_data(data_hdr);
                vif_id = umac_interface_get_vif_id(umacd, UMAC_INTERFACE_STA);
            }
            else
            {
                MMLOG_WRN("Do not know how to handle this %s frame. Dropping\n", "group addressed");
            }

            *_rxbufview = NULL;
        }
        else
        {

            sa = dot11_get_sa_data(data_hdr);
            vif_id = umac_interface_get_vif_id(umacd, UMAC_INTERFACE_AP);

            if (sta_mode_stad && umac_interface_addr_matches_mac_addr(sta_mode_stad, sa))
            {
                *_rxbufview = NULL;
            }
        }
    }
    else
    {

        if (rx_vif == MMWLAN_VIF_AP && !is_root(data))
        {

            if (sta_mode_stad != NULL)
            {
                ra = umac_sta_data_peek_bssid(sta_mode_stad);
                sa = dot11_get_sa_data(data_hdr);
                vif_id = umac_interface_get_vif_id(umacd, UMAC_INTERFACE_STA);
            }
            else
            {
                MMLOG_WRN("Do not know how to handle this %s frame. Dropping\n",
                          "individually addressed");
            }
        }
        else
        {

            sa = dot11_get_sa_data(data_hdr);
            vif_id = umac_interface_get_vif_id(umacd, UMAC_INTERFACE_AP);

            if (umac_ap_get_sta_status(umacd, da, NULL) == MMWLAN_SUCCESS)
            {
            }
            else
            {
                struct umac_relay_table_entry *entry = umac_relay_table_lookup_by_da(data, da);
                if (entry == NULL)
                {
                    MMLOG_INF("Do not know how to handle this %s frame. Passing up\n",
                              "individually addressed");
                    return;
                }

                ra = entry->next_hop;
            }
        }

        *_rxbufview = NULL;
    }

    if (vif_id == MMDRV_VIF_ID_INVALID)
    {
        MMLOG_DBG("Unknown dest VIF. Dropping\n");
        goto cleanup;
    }

    umac_ap_forward_frame(umacd, da, sa, llc_ethertype, rx_tid, vif_id, ra, rxbufview);

cleanup:
    if (*_rxbufview == NULL)
    {
        struct mmpkt *rxpkt = mmpkt_from_view(rxbufview);
        mmpkt_close(&rxbufview);
        MMLOG_VRB("Releasing packet\n");
        mmpkt_release(rxpkt);
    }
}

static void umac_relay_process_reachable_address_update(
    struct umac_sta_data *stad,
    enum reachable_address_update_type update_type,
    bool relay_capable,
    const uint8_t *initiator_mac,
    const uint8_t *mac)
{
    struct umac_data *umacd = umac_sta_data_get_umacd(stad);
    struct umac_relay_data *data = umac_data_get_relay(umacd);

    const uint8_t *sender_mac_addr = umac_sta_data_peek_peer_addr(stad);
    MMOSAL_DEV_ASSERT(sender_mac_addr != NULL);

    MMLOG_INF("Relay update: %s DA=" MM_MAC_ADDR_FMT " - initiator=" MM_MAC_ADDR_FMT
              " - next hop=" MM_MAC_ADDR_FMT "\n",
              update_type == REACHABLE_ADDRESS_ADD ? "add" : "remove",
              MM_MAC_ADDR_VAL(mac),
              MM_MAC_ADDR_VAL(initiator_mac),
              MM_MAC_ADDR_VAL(sender_mac_addr));

    if (update_type == REACHABLE_ADDRESS_ADD)
    {
        bool ok = umac_relay_table_add(data, mac, initiator_mac, relay_capable);
        MMOSAL_DEV_ASSERT(ok);
    }
    else
    {
        bool removed = umac_relay_table_remove(data, mac, initiator_mac);
        if (!removed)
        {
            MMLOG_WRN("No matching entry to remove\n");
            return;
        }
    }

    if (!is_root(data))
    {
        schedule_update(umacd, data);
    }
}

static void umac_relay_process_s1g_reachable_address_ie(struct umac_sta_data *stad,
                                                        const struct dot11_ie_reachable_address *ie)
{
    const uint8_t *initiator_mac = NULL;
    uint8_t address_count = 0;
    bool ok = ie_reachable_address_parse(ie, &initiator_mac, &address_count);
    if (!ok)
    {
        MMLOG_WRN("Failed to parse Reachable Address IE\n");
        return;
    }

    for (size_t ii = 0; ii < address_count; ii++)
    {
        enum reachable_address_update_type update_type;
        bool relay_capable;
        const uint8_t *mac;
        ok = ie_reachable_address_get_update(ie, ii, &update_type, &relay_capable, &mac);
        if (!ok)
        {
            MMLOG_WRN("Failed to parse Reachable Address IE subfield\n");
            return;
        }
#ifndef MOCK_umac_relay_process_reachable_address_update
        umac_relay_process_reachable_address_update(stad,
                                                    update_type,
                                                    relay_capable,
                                                    initiator_mac,
                                                    mac);
#else
        MOCK_umac_relay_process_reachable_address_update(stad,
                                                         update_type,
                                                         relay_capable,
                                                         initiator_mac,
                                                         mac);
#endif
    }
}

static void umac_relay_process_s1g_reachable_address_update_frame(
    struct umac_sta_data *stad,
    const struct frame_data_s1g_action *s1g_action)
{
    const uint8_t *ies_iter = s1g_action->payload;
    const uint8_t *ies_end = s1g_action->payload + s1g_action->payload_len;

    while (ies_iter < ies_end)
    {
        const struct dot11_ie_reachable_address *ie =
            ie_reachable_address_find(ies_iter, ies_end - ies_iter, NULL);
        if (ie == NULL)
        {
            return;
        }

        ies_iter = (const uint8_t *)ie + sizeof(ie->header) + ie->header.length;
        umac_relay_process_s1g_reachable_address_ie(stad, ie);
    }
}

void umac_relay_process_s1g_action_frame(struct umac_sta_data *stad, struct mmpktview *rxbufview)
{
    struct umac_data *umacd = umac_sta_data_get_umacd(stad);
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        return;
    }

    struct frame_data_s1g_action s1g_action = {};
    bool ok = frame_s1g_action_parse(rxbufview, &s1g_action);
    if (!ok)
    {
        return;
    }

    if (s1g_action.s1g_action == DOT11_S1G_ACTION_REACHABLE_ADDRESS_UPDATE)
    {
        umac_relay_process_s1g_reachable_address_update_frame(stad, &s1g_action);
        return;
    }

    MMLOG_INF("Ignoring S1G Action frame with type %u\n", s1g_action.s1g_action);
}

void umac_relay_handle_ap_sta_state(struct umac_sta_data *stad,
                                    struct mmwlan_ap_sta_status *sta_status,
                                    bool relay_capable)
{
    struct umac_data *umacd = umac_sta_data_get_umacd(stad);
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        MMLOG_VRB("Relay not enabled. Ignoring AP STA state update\n");
        return;
    }

    enum reachable_address_update_type update_type;
    switch (sta_status->state)
    {
        case MMWLAN_AP_STA_AUTHORIZED:
            update_type = REACHABLE_ADDRESS_ADD;
            break;
        case MMWLAN_AP_STA_UNKNOWN:
            update_type = REACHABLE_ADDRESS_REMOVE;
            break;
        default:
            MMLOG_DBG("Ignoring AP STA state update for " MM_MAC_ADDR_FMT " state %u\n",
                      MM_MAC_ADDR_VAL(sta_status->mac_addr),
                      sta_status->state);
            return;
    }

    umac_relay_process_reachable_address_update(stad,
                                                update_type,
                                                relay_capable,
                                                umac_interface_peek_mac_addr(stad),
                                                sta_status->mac_addr);

    if (update_type == REACHABLE_ADDRESS_REMOVE && relay_capable)
    {
        bool removed = umac_relay_table_remove_by_next_hop(data, sta_status->mac_addr);
        if (removed)
        {
            MMLOG_INF("Relay update: removed entries via " MM_MAC_ADDR_FMT "\n",
                      MM_MAC_ADDR_VAL(sta_status->mac_addr));
            if (!is_root(data))
            {
                schedule_update(umacd, data);
            }
        }
    }
}

void umac_relay_handle_ack_status(struct umac_data *umacd, struct mmpkt *pkt, bool frame_acked)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        return;
    }

    struct frame_data_s1g_action s1g_action;

    struct mmpktview *view = mmpkt_open(pkt);
    bool valid_s1g_action_frame = frame_s1g_action_parse(view, &s1g_action);

    if (valid_s1g_action_frame &&
        s1g_action.s1g_action == DOT11_S1G_ACTION_REACHABLE_ADDRESS_UPDATE)
    {
        if (frame_acked)
        {
            MMLOG_INF("Reachable Address Update ACKed\n");
            umac_relay_handle_update_acked(data, &s1g_action);
        }
        else
        {
            MMLOG_INF("Reachable Address Update not ACKed\n");
            schedule_update(umacd, data);
        }
    }

    mmpkt_close(&view);
}

void umac_relay_update_tx_metadata(struct umac_data *umacd,
                                   struct mmpkt *pkt,
                                   struct mmwlan_tx_metadata *metadata)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        MMLOG_VRB("Relay not enabled. Not updating TX metadata\n");
        return;
    }

    if (metadata->ra != NULL)
    {
        MMLOG_VRB("Not updating packet with RA\n");
        return;
    }

    struct mmpktview *txbufview = mmpkt_open(pkt);
    const struct umac_8023_hdr *header_8023 =
        (const struct umac_8023_hdr *)mmpkt_get_data_start(txbufview);

    MMLOG_VRB("Incoming packet SA=" MM_MAC_ADDR_FMT ", DA=" MM_MAC_ADDR_FMT ", vif=%u\n",
              MM_MAC_ADDR_VAL(header_8023->src_addr),
              MM_MAC_ADDR_VAL(header_8023->dest_addr),
              metadata->vif);

    if (!mm_mac_addr_is_multicast(header_8023->dest_addr) &&
        umac_ap_lookup_sta_by_addr(umacd, header_8023->dest_addr) != NULL)
    {
        if (metadata->vif != MMWLAN_VIF_AP)
        {
            MMLOG_DBG("Rewrite VIF for TX packet to connected STA\n");
        }
        metadata->vif = MMWLAN_VIF_AP;
        goto done;
    }

    struct umac_relay_table_entry *entry =
        umac_relay_table_lookup_by_da(data, header_8023->dest_addr);
    if (entry != NULL)
    {
        if (metadata->vif != MMWLAN_VIF_AP)
        {
            MMLOG_DBG("Rewrite VIF and RA for TX packet to connected STA\n");
        }

        metadata->ra = entry->next_hop;
        metadata->vif = MMWLAN_VIF_AP;
        goto done;
    }

    if (metadata->vif != MMWLAN_VIF_STA)
    {
        MMLOG_VRB("Rewriting VIF to TX packet via STA VIF\n");
    }
    metadata->vif = MMWLAN_VIF_STA;
done:
    mmpkt_close(&txbufview);
}

void umac_relay_handle_sta_state(struct umac_data *umacd, enum mmwlan_sta_state state)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        MMLOG_VRB("Relay not enabled. Ignoring STA state update\n");
        return;
    }

    if (state == MMWLAN_STA_CONNECTED)
    {
        schedule_update(umacd, data);
        relay_link_recovered(umacd, data);
        umac_relay_do_status_update(umacd, state);
        return;
    }

    umac_relay_table_mark_entries_as_newly_added(data);

    if (data->depth == MMWLAN_RELAY_DEPTH_UNKNOWN)
    {
        umac_relay_do_status_update(umacd, state);
        return;
    }

    if (umac_ap_active(umacd))
    {
        data->recover_depth = data->depth;

        if (data->args.recovery_timeout_ms == 0 ||
            !umac_core_register_timeout(umacd,
                                        data->args.recovery_timeout_ms,
                                        relay_root_lost_timeout,
                                        umacd,
                                        NULL))
        {
            relay_root_lost_timeout(umacd, NULL);
        }
    }

    data->depth = MMWLAN_RELAY_DEPTH_UNKNOWN;
    umac_relay_do_status_update(umacd, state);
}

enum mmwlan_status umac_relay_add_relay_ap(struct umac_data *umacd,
                                           const struct mmwlan_relay_ap_args *args)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL || is_root(data) || has_relay_ap_registered(data))
    {
        return MMWLAN_UNAVAILABLE;
    }
    MMOSAL_DEV_ASSERT(!umac_ap_enabled(umacd));

    data->_relay_ap_args = *args;
    data->args.relay_ap_args = &data->_relay_ap_args;

    enum mmwlan_status status = MMWLAN_SUCCESS;
    if (umac_connection_get_state(umacd) == MMWLAN_STA_CONNECTED)
    {
        status = umac_relay_start_relay_ap(umacd, data);
    }
    return status;
}

enum mmwlan_status umac_relay_remove_relay_ap(struct umac_data *umacd)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL || is_root(data))
    {
        return MMWLAN_UNAVAILABLE;
    }

    if (!has_relay_ap_registered(data))
    {
        return MMWLAN_SUCCESS;
    }

    enum mmwlan_status status = MMWLAN_SUCCESS;
    if (umac_ap_enabled(umacd))
    {
        status = umac_relay_stop_relay_ap(umacd, data);
    }

    data->args.relay_ap_args = NULL;
    memset(&data->_relay_ap_args, 0, sizeof(data->_relay_ap_args));

    return status;
}

bool umac_relay_should_ignore_probe_req(struct umac_data *umacd, struct mmpktview *rxbufview)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);
    if (data == NULL)
    {
        return false;
    }

    if (data->depth == MMWLAN_RELAY_DEPTH_UNKNOWN)
    {
        return true;
    }

    const struct dot11_hdr *header = (const struct dot11_hdr *)mmpkt_get_data_start(rxbufview);
    const uint8_t *ies = (const uint8_t *)header + sizeof(*header);
    size_t ies_len = mmpkt_get_data_length(rxbufview) - sizeof(*header);

    const struct dot11_ie_morse_s1g_relay *ie = ie_morse_s1g_relay_find(ies, ies_len);
    if (ie != NULL && ie->depth <= data->depth)
    {
        return true;
    }
    return false;
}

bool umac_relay_should_ignore_ndp_probe_req(struct umac_data *umacd)
{
    struct umac_relay_data *data = umac_data_get_relay(umacd);

    return (data != NULL) && (data->depth == MMWLAN_RELAY_DEPTH_UNKNOWN);
}
#endif
