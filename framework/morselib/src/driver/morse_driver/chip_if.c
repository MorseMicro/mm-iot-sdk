/*
 * Copyright 2026 Morse Micro
 * SPDX-License-Identifier: GPL-3.0-or-later OR LicenseRef-MorseMicroCommercial
 *
 */

#include "chip_if.h"

#include "mmlog.h"
#include "driver/driver.h"
#include "driver/morse_driver/morse.h"
#include "driver/morse_driver/skbq.h"

struct morse_skbq *skbq_tc_q_from_aci(struct driver_data *driverd, int aci)
{
    struct morse_chip_if_state *chip_if = &driverd->chip_if;

    if (aci >= (int)ARRAY_SIZE(chip_if->data_tx_qs))
    {
        return NULL;
    }
    return &chip_if->data_tx_qs[aci];
}

int skbq_get_tx_buffered_count(struct driver_data *driverd)
{
    int count = 0;
    struct morse_chip_if_state *chip_if = &driverd->chip_if;

    count += chip_if->beacon_q.skbq.len + chip_if->beacon_q.pending.len;
    count += chip_if->mgmt_q.skbq.len + chip_if->mgmt_q.pending.len;
    count += chip_if->cmd_q.skbq.len + chip_if->cmd_q.pending.len;

    for (size_t i = 0; i < ARRAY_SIZE(chip_if->data_tx_qs); i++)
    {
        count +=
            morse_skbq_count_tx_ready(&chip_if->data_tx_qs[i]) + chip_if->data_tx_qs[i].pending.len;
    }

    return count;
}

void morse_stale_tx_work(struct driver_data *driverd)
{
    int flushed = 0;
    struct morse_chip_if_state *chip_if = &driverd->chip_if;

    bool pending = driver_task_notification_check_and_clear(driverd, DRV_EVT_STALE_TX_STATUS_PEND);

    if (!pending || !driverd->stale_status.enabled)
    {
        return;
    }

    flushed += morse_skbq_check_for_stale_tx(&chip_if->beacon_q);
    flushed += morse_skbq_check_for_stale_tx(&chip_if->mgmt_q);

    for (size_t i = 0; i < ARRAY_SIZE(chip_if->data_tx_qs); i++)
    {
        flushed += morse_skbq_check_for_stale_tx(&chip_if->data_tx_qs[i]);
    }

    if (flushed)
    {
        MMLOG_WRN("Flushed %d stale TX SKBs\n", flushed);

        if (!driverd->ps.suspended && (skbq_get_tx_buffered_count(driverd) == 0))
        {
            driver_task_notify_event(driverd, DRV_EVT_PS_DELAYED_EVAL_PEND);
        }
    }
}

void morse_chip_if_finish(struct morse_chip_if_state *chip_if)
{
    morse_skbq_finish(&chip_if->beacon_q);
    morse_skbq_finish(&chip_if->mgmt_q);
    for (size_t i = 0; i < ARRAY_SIZE(chip_if->data_tx_qs); i++)
    {
        morse_skbq_finish(&chip_if->data_tx_qs[i]);
    }

    morse_skbq_finish(&chip_if->cmd_q);
}
