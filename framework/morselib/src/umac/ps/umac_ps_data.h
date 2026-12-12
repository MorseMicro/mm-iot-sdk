/*
 * Copyright 2022-2026 Morse Micro
 * SPDX-License-Identifier: GPL-3.0-or-later OR LicenseRef-MorseMicroCommercial
 */

#pragma once

struct umac_ps_data
{
    enum mmwlan_ps_mode pwr_mode;
    bool suspended;
    bool pwr_mode_sent;
};
