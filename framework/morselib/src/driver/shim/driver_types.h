/*
 * Copyright 2021 Morse Micro
 * SPDX-License-Identifier: GPL-3.0-or-later OR LicenseRef-MorseMicroCommercial
 */

#pragma once

#include "common/common.h"
#include "mmlog.h"

#define MORSE_WARN_ON(x)        \
    do {                        \
        if (x)                  \
            MMLOG_WRN(#x "\n"); \
    } while (0)

#define GENMASK(h, l)     ((UINT32_MAX >> (31 - h)) & ((UINT32_MAX - (1 << l)) + 1))

#define ARRAY_SIZE(array) countof(array)
