/*
 * Copyright 2022 Morse Micro
 * SPDX-License-Identifier: GPL-3.0-or-later OR LicenseRef-MorseMicroCommercial
 *
 */
#pragma once

#include "driver/morse_driver/mm6108/pageset.h"
#include "driver/morse_driver/mm6108/pager_if_hw.h"
#include "driver/morse_driver/mm8108/yaps.h"
#include "driver/morse_driver/mm8108/yaps-hw.h"

#define MORSE_CHIP_IF_IRQ_MASK_ALL                \
    (GENMASK(13, 0) |                             \
     MORSE_PAGER_IRQ_BYPASS_TX_STATUS_AVAILABLE | \
     MORSE_PAGER_IRQ_BYPASS_CMD_RESP_AVAILABLE)

#define DATA_TX_SKBQ_MAX 4

struct chip_if_ops
{
    int (*init)(struct driver_data *driverd);

    void (*finish)(struct driver_data *driverd);

    int (*chip_if_handle_irq)(struct driver_data *driverd, uint32_t status);

    void (*chip_if_work)(struct driver_data *driverd);
};

struct morse_chip_if_state
{
    struct morse_skbq data_tx_qs[DATA_TX_SKBQ_MAX];
    struct morse_skbq beacon_q;
    struct morse_skbq mgmt_q;
    struct morse_skbq cmd_q;

    union
    {
        struct
        {
            int pager_count;
            struct morse_pager pagers[MAX_PAGERS];
            struct morse_pageset to_chip_pageset;
            struct morse_pageset from_chip_pageset;

            struct
            {
                struct
                {
                    uint32_t location;
                    uint32_t to_process[MORSE_PAGER_BYPASS_TX_STATUS_FIFO_DEPTH];
                } tx_status;

                struct
                {
                    uint32_t location;
                    uint32_t to_process[MORSE_PAGER_BYPASS_CMD_RESP_FIFO_DEPTH];
                } cmd_resp;
            } bypass;
            struct morse_pager_pkt_memory pkt_memory;
        };

        struct
        {
            struct morse_yaps yaps;
        };
    };

    bool validate_skb_checksum;
};

struct MM_PACKED morse_chip_if_host_table
{
    union
    {
        struct MM_PACKED
        {
            uint32_t pager_count;
            struct morse_pager_hw_entry pager_table[];
        };
        struct morse_yaps_hw_table yaps_info;
    };
};

void morse_chip_if_finish(struct morse_chip_if_state *chip_if);

struct morse_skbq *skbq_tc_q_from_aci(struct driver_data *driverd, int aci);

int skbq_get_tx_buffered_count(struct driver_data *driverd);

void morse_stale_tx_work(struct driver_data *driverd);
