/*
 * Copyright 2021-2026 Morse Micro
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdatomic.h>

#include "lwip/err.h"
#include "mmosal.h"
#include "../common/mmiperf_private.h"
#include "mmiperf_lwip.h"
#include "mmutils.h"

#include "lwip/debug.h"
#include "lwip/ip_addr.h"
#include "lwip/tcpip.h"
#include "lwip/udp.h"

/* Currently, only UDP is implemented */
#if LWIP_UDP && LWIP_CALLBACK_API

struct iperf_client_state_udp
{
    struct mmiperf_state base;

    /* Given configuration */
    struct mmiperf_client_args args;
    ip_addr_t server_addr;

    /* State */
    struct udp_pcb *pcb;
    uint16_t local_port;
    uint32_t check_interval;
    struct mmosal_task *task;
    struct mmosal_semb *report_semb;
    bool awaiting_report;
    struct pbuf *report;
    int32_t next_packet_id;

    /* block parameter for bandwdith limit */
    uint32_t block_tx_amount;

    /** True when mmiperf_stop() has been called for this session. */
    bool stop_requested;
};

#ifndef min
#define min(a, b) ((b) < (a) ? (b) : (a))
#endif

/* ip_addr_cmp_zoneless may not be defined if IPv6 is not enabled. In that case we don't have
 * zones so a normal compare is sufficient. */
#ifndef ip_addr_cmp_zoneless
#define ip_addr_cmp_zoneless(addr1, addr2) ip_addr_cmp(addr1, addr2)
#endif

static err_t iperf_udp_client_send_packet(struct iperf_client_state_udp *session,
                                          uint32_t tx_amount,
                                          bool final)
{
    struct iperf_udp_header *udp_hdr;
    struct iperf_settings *settings;
    uint32_t hdrs_len = iperf_udp_header_len(session->args.version) + sizeof(*settings);

    struct pbuf *hdrs_pbuf = pbuf_alloc(PBUF_TRANSPORT, hdrs_len, PBUF_POOL);
    if (hdrs_pbuf == NULL)
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("iperf UDP tx failed to alloc hdrs\n"));
        return ERR_MEM;
    }

    /* Ensure we got allocated the right length and not chained pbufs */
    if (hdrs_pbuf->len != hdrs_len)
    {
        LWIP_PLATFORM_ASSERT("pbuf length mismatch");
    }

    int64_t datagrams_cnt = session->base.report.tx_frames;
    if (final)
    {
        datagrams_cnt = -datagrams_cnt;
    }

    udp_hdr = (struct iperf_udp_header *)hdrs_pbuf->payload;
    if (session->args.version == IPERF_VERSION_2_0_9)
    {
        udp_hdr->id_lo = htonl((uint32_t)datagrams_cnt);
    }
    else
    {
        udp_hdr->id_lo = htonl((uint32_t)((uint64_t)datagrams_cnt));
        udp_hdr->id_hi = htonl((uint32_t)(((uint64_t)datagrams_cnt) >> 32));
    }
    uint32_t now = sys_now();
    udp_hdr->tv_usec = htonl((now % 1000) * 1000);
    udp_hdr->tv_sec = htonl(now / 1000);

    /* The client settings are located at the end of the header block. */
    uint32_t settings_offset = hdrs_len - sizeof(*settings);
    settings = (struct iperf_settings *)((uint8_t *)udp_hdr + settings_offset);
    memset(settings, 0, sizeof(*settings));

    uint32_t payload_len = 0;
    if (tx_amount > hdrs_len)
    {
        payload_len = tx_amount - hdrs_len;
    }

    struct pbuf *payload_pbuf = iperf_get_data_pbuf(0, payload_len);
    if (payload_pbuf == NULL)
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("pbuf allocation failed\n"));
        pbuf_free(hdrs_pbuf);
        return ERR_MEM;
    }

    pbuf_cat(hdrs_pbuf, payload_pbuf);
    payload_pbuf = NULL;

    LOCK_TCPIP_CORE();
    err_t err =
        udp_sendto(session->pcb, hdrs_pbuf, &(session->server_addr), session->args.server_port);
    UNLOCK_TCPIP_CORE();
    pbuf_free(hdrs_pbuf);
    if (err != ERR_OK)
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("iperf UDP tx failed to send (err=%d)\n", err));
        return err;
    }

    return ERR_OK;
}

/**
 * Get the length of the header that precedes the report in a server report datagram.
 *
 * @param p The server report datagram.
 *
 * @returns the length of the header in bytes.
 */
static uint16_t iperf_udp_client_report_header_len(const struct pbuf *p)
{
    /* A server sends its report with the header layout of its own iperf version, whatever the
     * version of the client. The report is expected to start with the HEADER_VERSION1 flag. */
    uint16_t hdr_len_2_0_9 = iperf_udp_header_len(IPERF_VERSION_2_0_9);
    uint32_t flags = 0;
    if (pbuf_copy_partial(p, &flags, sizeof(flags), hdr_len_2_0_9) == sizeof(flags) &&
        flags == htonl(IPERF_HEADER_VERSION1))
    {
        return hdr_len_2_0_9;
    }
    return iperf_udp_header_len(IPERF_VERSION_2_0_13);
}

/**
 * Take the figures from the server report received by a client session.
 *
 * @param session           The client session, with its received server report.
 * @param final_duration_ms Receives the duration reported by the server.
 *
 * @returns @c true if the report was used, or @c false if it was not a valid report.
 */
static bool iperf_udp_client_report(struct iperf_client_state_udp *session,
                                    uint32_t *final_duration_ms)
{
    struct iperf_udp_header hdr = { 0 };
    struct iperf_udp_server_report report;
    uint16_t hdr_len = iperf_udp_header_len(session->args.version);

    uint16_t copy_len = pbuf_copy_partial(session->report, &hdr, hdr_len, 0);
    if (copy_len != hdr_len)
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("iperf UDP received report too short\n"));
        return false;
    }

    copy_len = pbuf_copy_partial(session->report, &report, sizeof(report), hdr_len);
    if (copy_len != sizeof(report))
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("iperf UDP received report too short\n"));
        return false;
    }

    if (!iperf_parse_udp_server_report(&session->base, &hdr, &report, session->args.version))
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("iperf UDP received invalid report\n"));
        return false;
    }
    *final_duration_ms = session->base.report.duration_ms;
    return true;
}

static void iperf_udp_client_task(void *arg)
{
    struct iperf_client_state_udp *session = (struct iperf_client_state_udp *)arg;

    uint32_t end_time = UINT32_MAX;
    uint64_t remaining_amount = UINT64_MAX;

    /* A negative amount means it is a time (in hundredths of seconds), a postive amount is
     * number of bytes. */
    if (session->args.amount < 0)
    {
        end_time = session->base.time_started_ms + (-(session->args.amount) * 10);
    }
    else
    {
        remaining_amount = session->args.amount;
    }

    uint32_t tx_amount = 0;
    bool final = false;
    unsigned failure_cnt = 0;
    uint32_t stall_deadline_ms = mmosal_get_time_ms() + IPERF_UDP_CLIENT_MAX_STALL_MS;

    /* if no input for bandwidth limit, set bw_limit flag to false */
    bool bw_limit = true;
    if (session->args.target_bw == 0)
    {
        bw_limit = false;
    }
    uint32_t block_end_time = sys_now() + BLOCK_DURATION_MS;
    uint32_t block_remaining_tx_amount = session->block_tx_amount;

    const char *result;

    result = ipaddr_ntoa_r(&session->pcb->local_ip,
                           session->base.report.local_addr,
                           sizeof(session->base.report.local_addr));
    session->base.report.local_port = session->pcb->local_port;
    LWIP_ASSERT("IP buf too short", result != NULL);
    mmosal_safer_strcpy(session->base.report.remote_addr,
                        session->args.server_addr,
                        sizeof(session->base.report.remote_addr));
    session->base.report.remote_port = session->args.server_port;

    while (!final && failure_cnt < IPERF_UDP_CLIENT_MAX_CONSEC_FAILURES)
    {
        if (session->stop_requested)
        {
            break;
        }
        /* If this is the last packet then set the counter to negative to inform the other side. */
        if (sys_now() > end_time ||
            remaining_amount <= (uint64_t)session->args.packet_size ||
            session->base.report.tx_frames >= UINT32_MAX - 10)
        {
            final = true;
            session->awaiting_report = true;
        }
        tx_amount = min(remaining_amount, session->args.packet_size);

        /* when bw_limit is set to false, always send packets without check block parameter */
        if (bw_limit && block_end_time < sys_now())
        {
            block_end_time = sys_now() + BLOCK_DURATION_MS;
            block_remaining_tx_amount += session->block_tx_amount;
        }
        if (!bw_limit || block_remaining_tx_amount >= tx_amount || sys_now() > end_time)
        {
            err_t err = iperf_udp_client_send_packet(session, tx_amount, final);

            if (err == ERR_OK)
            {
                session->base.report.bytes_transferred += tx_amount;
                session->base.report.tx_frames++;
                remaining_amount -= tx_amount;
                block_remaining_tx_amount -= tx_amount;
                failure_cnt = 0;
                stall_deadline_ms = mmosal_get_time_ms() + IPERF_UDP_CLIENT_MAX_STALL_MS;
            }
            else if (err == ERR_MEM)
            {
                if (!mmosal_time_has_passed(stall_deadline_ms))
                {
                    /* Out of buffers is flow control: wait for the queue to drain. */
                    mmosal_task_sleep(IPERF_UDP_CLIENT_RETRY_WAIT_TIME_MS);
                }
                else
                {
                    /* The transmit queue has not drained for too long, so give up. */
                    failure_cnt = IPERF_UDP_CLIENT_MAX_CONSEC_FAILURES;
                }
            }
            else
            {
                failure_cnt++;
                mmosal_task_sleep(IPERF_UDP_CLIENT_RETRY_WAIT_TIME_MS);
            }
        }
        else
        {
            mmosal_task_sleep(1);
        }
    }
    /* When stopped early, send final packet (negative count) to notify server. */
    if (session->stop_requested)
    {
        session->awaiting_report = true;
        tx_amount = min(remaining_amount, session->args.packet_size);
        if (tx_amount == 0)
        {
            tx_amount = session->args.packet_size;
        }
        iperf_udp_client_send_packet(session, tx_amount, true);
    }
    /* Wait for status report from other end.  Use a binary semaphore to block us until
     * we receive report. */
    mmosal_semb_wait(session->report_semb, IPERF_UDP_CLIENT_REPORT_TIMEOUT_MS);
    if (!ip_addr_ismulticast(&(session->server_addr)))
    {
        unsigned ii;
        for (ii = 0; ii < IPERF_UDP_CLIENT_REPORT_RETRIES && session->report == NULL; ii++)
        {
            iperf_udp_client_send_packet(session, tx_amount, true);
            mmosal_semb_wait(session->report_semb, IPERF_UDP_CLIENT_REPORT_TIMEOUT_MS);
        }
    }

    uint32_t final_duration_ms = 0;
    bool report_valid = false;
    if (session->report != NULL)
    {
        report_valid = iperf_udp_client_report(session, &final_duration_ms);
        pbuf_free(session->report);
        session->report = NULL;
    }
    if (!report_valid)
    {
        final_duration_ms = mmosal_get_time_ms() - session->base.time_started_ms;
        if (!ip_addr_ismulticast(&(session->server_addr)))
        {
            /* If we receive no response from the server in unicast mode then set
             * bytes_transferred to zero so it is obvious in the report. */
            session->base.report.bytes_transferred = 0;
        }
    }

    /* Clean up state and free allocated memory. */
    LOCK_TCPIP_CORE();
    udp_remove(session->pcb);
    UNLOCK_TCPIP_CORE();
    mmosal_semb_delete(session->report_semb);
    session->report_semb = NULL;
    session->pcb = NULL;
    iperf_list_remove(&(session->base));
    iperf_finalize_report_and_invoke_callback(&session->base,
                                              final_duration_ms,
                                              session->stop_requested ? MMIPERF_STOPPED :
                                                                        MMIPERF_UDP_DONE_CLIENT);
    IPERF_FREE(struct iperf_client_state_udp, session);
}

static void iperf_udp_client_recv(void *arg,
                                  struct udp_pcb *pcb,
                                  struct pbuf *p,
                                  const ip_addr_t *addr,
                                  uint16_t port)
{
    (void)pcb;

    struct iperf_client_state_udp *session = (struct iperf_client_state_udp *)arg;

    if (!ip_addr_cmp_zoneless(addr, &(session->server_addr)))
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("UDP client rx from invalid address\n"));

        goto cleanup;
    }

    if (port != session->args.server_port)
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("UDP client rx from invalid port\n"));
        goto cleanup;
    }

    if (!session->awaiting_report)
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_ALL, ("UDP client rx unexpected\n"));
        goto cleanup;
    }

    if (session->report != NULL)
    {
        /* Report already received; we can drop this one. */
        goto cleanup;
    }

    if (iperf_udp_client_report_header_len(p) != iperf_udp_header_len(session->args.version))
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_WARNING, ("UDP client rx report for another iperf version\n"));
        goto cleanup;
    }

    session->report = p;
    p = NULL;

    mmosal_semb_give(session->report_semb);

cleanup:
    if (p != NULL)
    {
        pbuf_free(p);
    }
}

bool iperf_udp_client_stop(mmiperf_handle_t handle)
{
    struct mmiperf_state *state = iperf_list_get(handle);
    if (state == NULL || state->tcp || state->server)
    {
        return false;
    }

    struct iperf_client_state_udp *session = (struct iperf_client_state_udp *)state;
    session->stop_requested = true;
    mmosal_semb_give(session->report_semb);
    return true;
}

mmiperf_handle_t mmiperf_start_udp_client(const struct mmiperf_client_args *args)
{
    LOCK_TCPIP_CORE();

    struct udp_pcb *pcb;
    struct iperf_client_state_udp *s;
    mmiperf_handle_t result = NULL;
    int ok;
    uint32_t pkt_size = 0;
    err_t err = ERR_VAL;

    LWIP_ASSERT_CORE_LOCKED();

    s = (struct iperf_client_state_udp *)IPERF_ALLOC(struct iperf_client_state_udp);
    if (s == NULL)
    {
        goto exit;
    }

    memset(s, 0, sizeof(*s));
    memcpy(&(s->args), args, sizeof(s->args));

    ok = ipaddr_aton(args->server_addr, &s->server_addr);
    if (!ok)
    {
        goto exit;
    }

    if (s->args.server_port == 0)
    {
        s->args.server_port = MMIPERF_DEFAULT_PORT;
    }

    if (s->args.packet_size == 0)
    {
#if LWIP_IPV4
        if (IP_IS_V4(&s->server_addr))
        {
            s->args.packet_size = MMIPERF_DEFAULT_UDP_PACKET_SIZE_V4;
        }
#endif
#if LWIP_IPV6
        if (IP_IS_V6(&s->server_addr))
        {
            s->args.packet_size = MMIPERF_DEFAULT_UDP_PACKET_SIZE_V6;
        }
#endif
    }

    if (s->args.amount == 0)
    {
        s->args.amount = MMIPERF_DEFAULT_AMOUNT;
    }

    LWIP_DEBUGF(LWIP_DBG_LEVEL_ALL,
                ("Starting UDP iperf client to %s:%u, amount %ld\n",
                 s->args.server_addr,
                 s->args.server_port,
                 args->amount));

    /* target_bw (kbps) convert to block_tx_amount (bytes) = bw * (BLOCK_DURATION_MS / 8) */
    s->block_tx_amount = s->args.target_bw * BLOCK_DURATION_MS / 8;
    /* check packet size. If the target_bw is too low, error message is printed. */
    pkt_size = s->args.target_bw * 1000 / 8;
    if (s->args.target_bw != 0 && s->args.packet_size > pkt_size)
    {
        LWIP_DEBUGF(LWIP_DBG_LEVEL_SERIOUS, ("bandwidth limit too low.\n"));
        s->pcb = NULL;
        goto exit;
    }

    if (s->args.local_port != 0)
    {
        s->local_port = s->args.local_port;
    }
    else
    {
        /* We use a counter across a range of local ports so we don't use the same port for
         * subsequent iterations. */
        static atomic_uint session_counter = 0;
        (void)atomic_fetch_add(&session_counter, 1);
        s->local_port = IPERF_UDP_CLIENT_LOCAL_PORT_RANGE_BASE +
                        (session_counter & (IPERF_UDP_CLIENT_LOCAL_PORT_RANGE_SIZE - 1));
    }
    s->report_semb = mmosal_semb_create("iperf_udp");

    s->base.report.report_type = MMIPERF_INTERRIM_REPORT;
    s->base.time_started_ms = mmosal_get_time_ms();
    s->base.report_fn = args->report_fn;
    s->base.report_arg = args->report_arg;

    /* Create PCB to receive response from server */
    pcb = udp_new_ip_type(IPADDR_TYPE_ANY);
    if (pcb == NULL)
    {
        goto exit;
    }

#if LWIP_IPV4
    if (IP_IS_V4(&(s->server_addr)))
    {
        err = udp_bind(pcb, IP4_ADDR_ANY, s->local_port);
    }
#endif
#if LWIP_IPV6
    if (IP_IS_V6(&(s->server_addr)))
    {
        err = udp_bind(pcb, IP6_ADDR_ANY, s->local_port);
    }
#endif

    if (err != ERR_OK)
    {
        goto exit;
    }

    udp_recv(pcb, iperf_udp_client_recv, s);

    s->pcb = pcb;

    iperf_list_add(&s->base);

    s->task = mmosal_task_create(iperf_udp_client_task,
                                 s,
                                 MMOSAL_TASK_PRI_LOW,
                                 MMIPERF_STACK_SIZE,
                                 "iperf_udp");
    MMOSAL_ASSERT(s->task != NULL);
    result = &(s->base);
    s = NULL;

exit:
    if (s != NULL)
    {
        IPERF_FREE(struct iperf_client_state_udp, s);
    }
    UNLOCK_TCPIP_CORE();
    return result;
}

#endif
