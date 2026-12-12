/*
 * Copyright 2025 Morse Micro
 * SPDX-License-Identifier: GPL-3.0-or-later OR LicenseRef-MorseMicroCommercial
 */


#pragma once

#include "mmwlan.h"
#include "mmwlan_internal.h"
#include "mmpkt.h"
#include "mmdrv.h"
#include "dot11/dot11_frames.h"
#include "umac/data/umac_data.h"
#include "umac/interface/umac_interface.h"

typedef void (*umac_ap_done_cb_t)(struct umac_data *umacd, void *arg, enum mmwlan_status status);

enum mmwlan_status umac_ap_enable_ap(struct umac_data *umacd,
                                     const struct mmwlan_ap_args *args,
                                     umac_ap_done_cb_t done_cb,
                                     void *done_cb_arg);

enum mmwlan_status umac_ap_disable_ap(struct umac_data *umacd,
                                      umac_ap_done_cb_t done_cb,
                                      void *done_cb_arg);

static inline bool umac_ap_enabled(struct umac_data *umacd)
{
    return umac_data_get_ap(umacd) != NULL;
}

static inline bool umac_ap_active(struct umac_data *umacd)
{
    return umac_interface_get_vif_id(umacd, UMAC_INTERFACE_AP) != MMDRV_VIF_ID_INVALID;
}

bool umac_ap_validate_ap_args(struct umac_data *umacd, const struct mmwlan_ap_args *args);

struct umac_ap_config
{
    uint8_t bssid[MMWLAN_MAC_ADDR_LEN];
    uint8_t ssid[MMWLAN_SSID_MAXLEN];
    size_t ssid_len;
    uint16_t beacon_interval_tus;
    uint8_t dtim_period;

    uint8_t *head;
    size_t head_len;
    uint8_t *tail;
    size_t tail_len;
};

enum mmwlan_status umac_ap_start(struct umac_data *umacd, const struct umac_ap_config *cfg);

const struct mmwlan_ap_args *umac_ap_get_args(struct umac_data *umacd);

const struct mmwlan_s1g_channel *umac_ap_get_specified_s1g_channel(struct umac_data *umacd);

bool umac_ap_is_scan_channel_allowed(struct umac_data *umacd,
                                     const struct mmwlan_s1g_channel *scan_ch);

enum mmwlan_status umac_ap_get_channel_info(struct umac_data *umacd,
                                            struct mmwlan_vif_channel_info *cfg);

struct mmpkt *umac_ap_get_beacon(struct umac_data *umacd);

void umac_ap_signal_beacon_critical_update(struct umac_data *umacd);

void umac_ap_handle_probe_req(struct umac_data *umacd, struct mmpktview *rxbufview);

void umac_ap_handle_ndp_probe_req(struct umac_data *umacd,
                                  uint16_t vif_id,
                                  uint8_t bw_mhz,
                                  bool is_pv1);

enum mmwlan_status umac_ap_get_bssid(struct umac_data *umacd, uint8_t *bssid);

const uint8_t *umac_ap_peek_bssid(struct umac_data *umacd);

struct umac_ap_sta_info
{
    uint8_t mac_addr[MMWLAN_MAC_ADDR_LEN];
    enum morse_sta_state sta_state;
};

enum mmwlan_status umac_ap_add_sta(struct umac_data *umacd,
                                   uint16_t aid,
                                   const struct umac_ap_sta_info *sta_info);

enum mmwlan_status umac_ap_update_sta(struct umac_data *umacd,
                                      const struct umac_ap_sta_info *sta_info);

enum mmwlan_status umac_ap_remove_sta(struct umac_data *umacd, const uint8_t *mac_addr);

enum mmwlan_sta_state umac_ap_get_sta_state(struct umac_sta_data *stad);

struct umac_sta_data *umac_ap_lookup_sta_by_addr(struct umac_data *umacd, const uint8_t *sta_addr);

struct umac_sta_data *umac_ap_lookup_sta_by_aid(struct umac_data *umacd, uint16_t aid);

void umac_ap_queue_pkt(struct umac_data *umacd, struct umac_sta_data *stad, struct mmpkt *mmpkt);

bool umac_ap_is_stad_paused(struct umac_sta_data *stad);

bool umac_ap_set_stad_sleep_state(struct umac_sta_data *stad, bool asleep);

enum mmwlan_status umac_ap_get_sta_status(struct umac_data *umacd,
                                          const uint8_t *sta_addr,
                                          struct mmwlan_ap_sta_status *sta_status);

void umac_ap_forward_frame(struct umac_data *umacd,
                           const uint8_t *da,
                           const uint8_t *sa,
                           uint16_t llc_ethertype,
                           uint8_t tid,
                           uint16_t vif_id,
                           const uint8_t *ra,
                           struct mmpktview *rxbufview);

void umac_ap_bridge_data_frame(struct umac_sta_data *stad,
                               uint8_t rx_tid,
                               const struct dot11_data_hdr *data_hdr,
                               uint16_t llc_ethertype,
                               struct mmpktview **rxbufview);

void umac_ap_update_stad_last_active(struct umac_sta_data *stad, uint32_t activity_ms);

uint32_t umac_ap_get_stad_last_active(struct umac_sta_data *stad);

bool umac_ap_tx_dequeue_frame(struct umac_data *umacd,
                              struct umac_sta_data **stad,
                              struct mmpkt **txbuf);
