/*
 * Copyright 2022-2024 Morse Micro
 * SPDX-License-Identifier: GPL-3.0-or-later OR LicenseRef-MorseMicroCommercial
 */
#pragma once

#include <stdint.h>

#include "mmpkt.h"

#include "driver/morse_driver/skbq.h"

#define test_bit(_n, _p) !!(_n & (1u << _p))

extern const struct chip_if_ops morse_yaps_ops;

enum morse_yaps_to_chip_q
{
    MORSE_YAPS_TX_Q = 0,
    MORSE_YAPS_CMD_Q,
    MORSE_YAPS_BEACON_Q,
    MORSE_YAPS_MGMT_Q,
    MORSE_YAPS_NUM_TC_Q
};

enum morse_yaps_from_chip_q
{
    MORSE_YAPS_RX_Q = 4,
    MORSE_YAPS_CMD_RESP_Q,
    MORSE_YAPS_TX_STATUS_Q,
    MORSE_YAPS_AUX_Q,

    MORSE_YAPS_NUM_FC_Q
};

struct morse_yaps
{
    struct driver_data *driverd;
    struct morse_yaps_hw_aux_data *aux_data;

    bool chip_queue_full;

    struct mmpkt *rx_scratch_pkt;
};

int morse_yaps_init(struct driver_data *driverd, struct morse_yaps *yaps);

void morse_yaps_work(struct driver_data *driverd);
