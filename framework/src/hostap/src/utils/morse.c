/*
 * Copyright 2022 Morse Micro
 *
 * This software may be distributed under the terms of the BSD license.
 * See README for more details.
 */

#include "includes.h"

#include <sys/stat.h>
#include "utils/common.h"
#include "drivers/driver.h"
#include "drivers/nl80211_copy.h"
#include "common/hw_features_common.h"
#include "common/morse/morse_commands.h"
#include "../../wpa_supplicant/wpa_supplicant_i.h"

#include "morse.h"
#include "config.h"

#ifdef CONFIG_MORSE_5GHZ_MAPPED
#define IN_LOWER_HT40_RANGE(ht_chan) (ht_chan >= 38 && ht_chan <= 62 ? 1 : 0)
#define IN_MIDDLE_HT40_RANGE(ht_chan) (ht_chan >= 102 && ht_chan <= 134 ? 1 : 0)
#define IN_HIGHER_HT40_RANGE(ht_chan) (ht_chan >= 151 && ht_chan <= 175 ? 1 : 0)
#endif

#define S1G_CHAN_SEP_KHZ (500)

#define PRIM_CHAN_INDEX_MIN (0)

#ifdef CONFIG_MORSE_5GHZ_MAPPED
struct s1g_ht_chan_pair {
	int s1g_channel;
	int ht_channel;
	int bw;
};

/* Compile-time check to ensure s1g_ht_chan_pairs_* covers every S1G channel */
#define S1G_CHAN_PAIRS_ASSERT_SIZE(arr) \
	static const char arr##_must_have_S1G_CHAN_COUNT_entries \
		[(ARRAY_SIZE(arr) == S1G_CHAN_COUNT) ? 1 : -1] __maybe_unused

static const int vht80_chans[] = {
	24, 32, 42, 58, 106, 122, 155, 171
};
static const unsigned int num_vht80_chans = ARRAY_SIZE(vht80_chans);

static const int vht160_chans[] = {
	50, 114, 151, 163
};
static const unsigned int num_vht160_chans = ARRAY_SIZE(vht160_chans);

static const int ht_40_pri_1mhz_offset[] = {
	-2, 2,
};

static const int vht_80_pri_1mhz_offset[] = {
	-6, -2, 2, 6
};

static const int vht_160_pri_1mhz_offset[] = {
	-14, -10, -6, -2, 2, 6, 10, 14
};
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

static const int s1g_pri_1mhz_offset_default[] = {
	-1, 1
};

static const int s1g_pri_1mhz_offset_jp[] = {
	-13, -11
};

static const int s1g_overlap_chan_jp[] = {
	4, 8, 38
};

#ifdef CONFIG_MORSE_5GHZ_MAPPED
/** Implements the channelisation scheme per regulatory domain (US, CA etc.) */
static const struct s1g_ht_chan_pair s1g_ht_chan_pairs_default[] = {
	/* nulls for alignment */
	{-1, -1, -1},
	{1, 132, 1},
	{2, 134, 2},
	{3, 136, 1},
	{4, -1, -1},	/* unmapped */
	{5, 36, 1},
	{6, 38, 2},
	{7, 40, 1},
	{8, 42, 4},
	{9, 44, 1},
	{10, 46, 2},
	{11, 48, 1},
	{12, 50, 8},
	{13, 52, 1},
	{14, 54, 2},
	{15, 56, 1},
	{16, 58, 4},
	{17, 60, 1},
	{18, 62, 2},
	{19, 64, 1},
	{20, -1, 16},	/* unmapped */
	{21, 100, 1},
	{22, 102, 2},
	{23, 104, 1},
	{24, 106, 4},
	{25, 108, 1},
	{26, 110, 2},
	{27, 112, 1},
	{28, 114, 8},
	{29, 116, 1},
	{30, 118, 2},
	{31, 120, 1},
	{32, 122, 4},
	{33, 124, 1},
	{34, 126, 2},
	{35, 128, 1},
	{36, -1, -1},	/* unmapped */
	{37, 149, 1},
	{38, 151, 2},
	{39, 153, 1},
	{40, 155, 4},
	{41, 157, 1},
	{42, 159, 2},
	{43, 161, 1},
	{44, 163, 8},
	{45, 165, 1},
	{46, 167, 2},
	{47, 169, 1},
	{48, 171, 4},
	{49, 173, 1},
	{50, 175, 2},
	{51, 177, 1},
	{52, -1, -1},	/* unmapped */
	{53, -1, -1},	/* unmapped */
	{54, -1, -1},	/* unmapped */
	{55, -1, -1},	/* unmapped */
	{56, -1, -1},	/* unmapped */
	{57, -1, -1},	/* unmapped */
	{58, -1, -1},	/* unmapped */
	{59, -1, -1},	/* unmapped */
	{60, -1, -1},	/* unmapped */
	{61, -1, -1},	/* unmapped */
	{62, -1, -1},	/* unmapped */
	{63, -1, -1},	/* unmapped */
	{64, -1, -1},	/* unmapped */
	{65, -1, -1},	/* unmapped */
	{66, -1, -1},	/* unmapped */
	{67, -1, -1},	/* unmapped */
	{68, -1, -1},	/* unmapped */
	{69, -1, -1},	/* unmapped */
	{70, -1, -1},	/* unmapped */
	{71, -1, -1},	/* unmapped */
	{72, -1, -1},	/* unmapped */
	{73, -1, -1},	/* unmapped */
	{74, -1, -1},	/* unmapped */
	{75, -1, -1},	/* unmapped */
	{76, -1, -1},	/* unmapped */
	{77, -1, -1},	/* unmapped */
	{78, -1, -1},	/* unmapped */
	{79, -1, -1},	/* unmapped */
	{80, -1, -1},	/* unmapped */
	{81, -1, -1},	/* unmapped */
	{82, -1, -1},	/* unmapped */
	{83, -1, -1},	/* unmapped */
	{84, -1, -1},	/* unmapped */
	{85, -1, -1},	/* unmapped */
	{86, -1, -1},	/* unmapped */
	{87, -1, -1},	/* unmapped */
	{88, -1, -1},	/* unmapped */
	{89, -1, -1},	/* unmapped */
	{90, -1, -1},	/* unmapped */
	{91, -1, -1},	/* unmapped */
	{92, -1, -1},	/* unmapped */
	{93, -1, -1},	/* unmapped */
	{94, -1, -1},	/* unmapped */
	{95, -1, -1},	/* unmapped */
	{96, -1, -1},	/* unmapped */
	{97, -1, -1},	/* unmapped */
	{98, -1, -1},	/* unmapped */
	{99, -1, -1},	/* unmapped */
	{100, -1, -1},	/* unmapped */
	{101, -1, -1},	/* unmapped */
	{102, -1, -1},	/* unmapped */
	{103, -1, -1},	/* unmapped */
	{104, -1, -1},	/* unmapped */
	{105, -1, -1},	/* unmapped */
	{106, -1, -1},	/* unmapped */
	{107, -1, -1},	/* unmapped */
	{108, -1, -1},	/* unmapped */
	{109, -1, -1},	/* unmapped */
	{110, -1, -1},	/* unmapped */
	{111, -1, -1},	/* unmapped */
	{112, -1, -1},	/* unmapped */
	{113, -1, -1},	/* unmapped */
	{114, -1, -1},	/* unmapped */
	{115, -1, -1},	/* unmapped */
	{116, -1, -1},	/* unmapped */
	{117, -1, -1},	/* unmapped */
	{118, -1, -1},	/* unmapped */
	{119, -1, -1},	/* unmapped */
	{120, -1, -1},	/* unmapped */
	{121, -1, -1},	/* unmapped */
	{122, -1, -1},	/* unmapped */
	{123, -1, -1},	/* unmapped */
	{124, -1, -1},	/* unmapped */
	{125, -1, -1},	/* unmapped */
	{126, -1, -1},	/* unmapped */
	{127, -1, -1},	/* unmapped */
	{128, -1, -1},	/* unmapped */
	{129, -1, -1},	/* unmapped */
	{130, -1, -1},	/* unmapped */
	{131, -1, -1},	/* unmapped */
	{132, -1, -1},	/* unmapped */
	{133, -1, -1},	/* unmapped */
	{134, -1, -1},	/* unmapped */
	{135, -1, -1},	/* unmapped */
	{136, -1, -1},	/* unmapped */
	{137, -1, -1},	/* unmapped */
	{138, -1, -1},	/* unmapped */
	{139, -1, -1},	/* unmapped */
	{140, -1, -1},	/* unmapped */
	{141, -1, -1},	/* unmapped */
	{142, -1, -1},	/* unmapped */
	{143, -1, -1},	/* unmapped */
	{144, -1, -1},	/* unmapped */
	{145, -1, -1},	/* unmapped */
	{146, -1, -1},	/* unmapped */
	{147, -1, -1},	/* unmapped */
	{148, -1, -1},	/* unmapped */
	{149, -1, -1},	/* unmapped */
	{150, -1, -1},	/* unmapped */
	{151, -1, -1},	/* unmapped */
	{152, -1, -1},	/* unmapped */
	{153, -1, -1},	/* unmapped */
	{154, -1, -1},	/* unmapped */
	{155, -1, -1},	/* unmapped */
	{156, -1, -1},	/* unmapped */
	{157, -1, -1},	/* unmapped */
	{158, -1, -1},	/* unmapped */
	{159, -1, -1},	/* unmapped */
	{160, -1, -1},	/* unmapped */
	{161, -1, -1},	/* unmapped */
	{162, -1, -1},	/* unmapped */
	{163, -1, -1},	/* unmapped */
	{164, -1, -1},	/* unmapped */
	{165, -1, -1},	/* unmapped */
	{166, -1, -1},	/* unmapped */
	{167, -1, -1},	/* unmapped */
	{168, -1, -1},	/* unmapped */
};
S1G_CHAN_PAIRS_ASSERT_SIZE(s1g_ht_chan_pairs_default);

/** Implements the AU specific channelization scheme per IEEE Std 802.11-REVmf */
static const struct s1g_ht_chan_pair s1g_ht_chan_pairs_au[] = {
	/* nulls for alignment */
	{-1, -1, -1},
	{1, -1, -1},
	{2, -1, -1},
	{3, -1, -1},
	{4, -1, -1},	/* unmapped */
	{5, -1, -1},
	{6, -1, -1},
	{7, -1, -1},
	{8, -1, -1},
	{9, -1, -1},
	{10, -1, -1},
	{11, -1, -1},
	{12, -1, -1},
	{13, -1, -1},
	{14, -1, -1},
	{15, -1, -1},
	{16, -1, -1},
	{17, -1, -1},
	{18, -1, -1},
	{19, -1, -1},
	{20, -1, -1},	/* unmapped */
	{21, -1, -1},
	{22, -1, -1},
	{23, -1, -1},
	{24, -1, -1},
	{25, -1, -1},
	{26, -1, -1},
	{27, -1, -1},  /* unmapped */
	{28, 36, 1},
	{29, 38, 2},
	{30, 40, 1},
	{31, 42, 4},
	{32, 44, 1},
	{33, 46, 2},
	{34, 48, 1},
	{35, 50, 8},
	{36, 52, 1},
	{37, 54, 2},
	{38, 56, 1},
	{39, 58, 4},
	{40, 60, 1},
	{41, 62, 2},
	{42, 64, 1},
	{43, 114, 8},
	{44, 116, 1},
	{45, 118, 2},
	{46, 120, 1},
	{47, 122, 4},
	{48, 124, 1},
	{49, 126, 2},
	{50, 128, 1},
	/* Proposed channels 51, 55 & 59 are not part of standard yet */
	{51, 155, 4},
	{52, -1, -1}, /* unmapped */
	{53, -1, -1}, /* unmapped */
	{54, -1, -1}, /* unmapped */
	{55, 163, 8},
	{56, -1, -1}, /* unmapped */
	{57, -1, -1}, /* unmapped */
	{58, -1, -1}, /* unmapped */
	{59, 171, 4},
	{60, -1, -1},	/* unmapped */
	{61, -1, -1},	/* unmapped */
	{62, -1, -1},	/* unmapped */
	{63, -1, -1},	/* unmapped */
	{64, -1, -1},	/* unmapped */
	{65, -1, -1},	/* unmapped */
	{66, -1, -1},	/* unmapped */
	{67, -1, -1},	/* unmapped */
	{68, -1, -1},	/* unmapped */
	{69, -1, -1},	/* unmapped */
	{70, -1, -1},	/* unmapped */
	{71, -1, -1},	/* unmapped */
	{72, -1, -1},	/* unmapped */
	{73, -1, -1},	/* unmapped */
	{74, -1, -1},	/* unmapped */
	{75, -1, -1},	/* unmapped */
	{76, -1, -1},	/* unmapped */
	{77, -1, -1},	/* unmapped */
	{78, -1, -1},	/* unmapped */
	{79, -1, -1},	/* unmapped */
	{80, -1, -1},	/* unmapped */
	{81, -1, -1},	/* unmapped */
	{82, -1, -1},	/* unmapped */
	{83, -1, -1},	/* unmapped */
	{84, -1, -1},	/* unmapped */
	{85, -1, -1},	/* unmapped */
	{86, -1, -1},	/* unmapped */
	{87, -1, -1},	/* unmapped */
	{88, -1, -1},	/* unmapped */
	{89, -1, -1},	/* unmapped */
	{90, -1, -1},	/* unmapped */
	{91, -1, -1},	/* unmapped */
	{92, -1, -1},	/* unmapped */
	{93, -1, -1},	/* unmapped */
	{94, -1, -1},	/* unmapped */
	{95, -1, -1},	/* unmapped */
	{96, -1, -1},	/* unmapped */
	{97, -1, -1},	/* unmapped */
	{98, -1, -1},	/* unmapped */
	{99, -1, -1},	/* unmapped */
	{100, -1, -1},	/* unmapped */
	{101, -1, -1},	/* unmapped */
	{102, -1, -1},	/* unmapped */
	{103, -1, -1},	/* unmapped */
	{104, -1, -1},	/* unmapped */
	{105, -1, -1},	/* unmapped */
	{106, -1, -1},	/* unmapped */
	{107, -1, -1},	/* unmapped */
	{108, -1, -1},	/* unmapped */
	{109, -1, -1},	/* unmapped */
	{110, -1, -1},	/* unmapped */
	{111, -1, -1},	/* unmapped */
	{112, -1, -1},	/* unmapped */
	{113, -1, -1},	/* unmapped */
	{114, -1, -1},	/* unmapped */
	{115, -1, -1},	/* unmapped */
	{116, -1, -1},	/* unmapped */
	{117, -1, -1},	/* unmapped */
	{118, -1, -1},	/* unmapped */
	{119, -1, -1},	/* unmapped */
	{120, -1, -1},	/* unmapped */
	{121, -1, -1},	/* unmapped */
	{122, -1, -1},	/* unmapped */
	{123, -1, -1},	/* unmapped */
	{124, -1, -1},	/* unmapped */
	{125, -1, -1},	/* unmapped */
	{126, -1, -1},	/* unmapped */
	{127, -1, -1},	/* unmapped */
	{128, -1, -1},	/* unmapped */
	{129, -1, -1},	/* unmapped */
	{130, -1, -1},	/* unmapped */
	{131, -1, -1},	/* unmapped */
	{132, -1, -1},	/* unmapped */
	{133, -1, -1},	/* unmapped */
	{134, -1, -1},	/* unmapped */
	{135, -1, -1},	/* unmapped */
	{136, -1, -1},	/* unmapped */
	{137, -1, -1},	/* unmapped */
	{138, -1, -1},	/* unmapped */
	{139, -1, -1},	/* unmapped */
	{140, -1, -1},	/* unmapped */
	{141, -1, -1},	/* unmapped */
	{142, -1, -1},	/* unmapped */
	{143, -1, -1},	/* unmapped */
	{144, -1, -1},	/* unmapped */
	{145, -1, -1},	/* unmapped */
	{146, -1, -1},	/* unmapped */
	{147, -1, -1},	/* unmapped */
	{148, -1, -1},	/* unmapped */
	{149, -1, -1},	/* unmapped */
	{150, -1, -1},	/* unmapped */
	{151, -1, -1},	/* unmapped */
	{152, -1, -1},	/* unmapped */
	{153, -1, -1},	/* unmapped */
	{154, -1, -1},	/* unmapped */
	{155, -1, -1},	/* unmapped */
	{156, -1, -1},	/* unmapped */
	{157, -1, -1},	/* unmapped */
	{158, -1, -1},	/* unmapped */
	{159, -1, -1},	/* unmapped */
	{160, -1, -1},	/* unmapped */
	{161, -1, -1},	/* unmapped */
	{162, -1, -1},	/* unmapped */
	{163, -1, -1},	/* unmapped */
	{164, -1, -1},	/* unmapped */
	{165, -1, -1},	/* unmapped */
	{166, -1, -1},	/* unmapped */
	{167, -1, -1},	/* unmapped */
	{168, -1, -1},	/* unmapped */
};
S1G_CHAN_PAIRS_ASSERT_SIZE(s1g_ht_chan_pairs_au);

/** Implements the AU specific channelization scheme per IEEE Std 802.11-2024 */
static const struct s1g_ht_chan_pair s1g_ht_chan_pairs_au_2024[] = {
	/* nulls for alignment */
	{-1, -1, -1},
	{1, -1, -1},
	{2, -1, -1},
	{3, -1, -1},
	{4, -1, -1},	/* unmapped */
	{5, -1, -1},
	{6, -1, -1},
	{7, -1, -1},
	{8, -1, -1},
	{9, -1, -1},
	{10, -1, -1},
	{11, -1, -1},
	{12, -1, -1},
	{13, -1, -1},
	{14, -1, -1},
	{15, -1, -1},
	{16, -1, -1},
	{17, -1, -1},
	{18, -1, -1},
	{19, -1, -1},
	{20, -1, -1},	/* unmapped */
	{21, -1, -1},
	{22, -1, -1},
	{23, -1, -1},
	{24, -1, -1},
	{25, -1, -1},
	{26, -1, -1},
	{27, -1, -1},  /* unmapped */
	{28, 36, 1},
	{29, 38, 2},
	{30, 40, 1},
	{31, 42, 4},
	{32, 44, 1},
	{33, 46, 2},
	{34, 48, 1},
	{35, 50, 8},
	{36, 52, 1},
	{37, 54, 2},
	{38, 56, 1},
	{39, 58, 4},
	{40, 60, 1},
	{41, 62, 2},
	{42, 64, 1},
	{43, 114, 8},
	{44, 116, 1},
	{45, 118, 2},
	{46, 120, 1},
	{47, 122, 4},
	{48, 124, 1},
	{49, 126, 2},
	{50, 128, 1},
	{51, -1, -1}, /* unmapped */
	{52, -1, -1}, /* unmapped */
	{53, -1, -1}, /* unmapped */
	{54, -1, -1}, /* unmapped */
	{55, -1, -1}, /* unmapped */
	{56, -1, -1}, /* unmapped */
	{57, -1, -1}, /* unmapped */
	{58, -1, -1}, /* unmapped */
	{59, -1, -1}, /* unmapped */
	{60, -1, -1},	/* unmapped */
	{61, -1, -1},	/* unmapped */
	{62, -1, -1},	/* unmapped */
	{63, -1, -1},	/* unmapped */
	{64, -1, -1},	/* unmapped */
	{65, -1, -1},	/* unmapped */
	{66, -1, -1},	/* unmapped */
	{67, -1, -1},	/* unmapped */
	{68, -1, -1},	/* unmapped */
	{69, -1, -1},	/* unmapped */
	{70, -1, -1},	/* unmapped */
	{71, -1, -1},	/* unmapped */
	{72, -1, -1},	/* unmapped */
	{73, -1, -1},	/* unmapped */
	{74, -1, -1},	/* unmapped */
	{75, -1, -1},	/* unmapped */
	{76, -1, -1},	/* unmapped */
	{77, -1, -1},	/* unmapped */
	{78, -1, -1},	/* unmapped */
	{79, -1, -1},	/* unmapped */
	{80, -1, -1},	/* unmapped */
	{81, -1, -1},	/* unmapped */
	{82, -1, -1},	/* unmapped */
	{83, -1, -1},	/* unmapped */
	{84, -1, -1},	/* unmapped */
	{85, -1, -1},	/* unmapped */
	{86, -1, -1},	/* unmapped */
	{87, -1, -1},	/* unmapped */
	{88, -1, -1},	/* unmapped */
	{89, -1, -1},	/* unmapped */
	{90, -1, -1},	/* unmapped */
	{91, -1, -1},	/* unmapped */
	{92, -1, -1},	/* unmapped */
	{93, -1, -1},	/* unmapped */
	{94, -1, -1},	/* unmapped */
	{95, -1, -1},	/* unmapped */
	{96, -1, -1},	/* unmapped */
	{97, -1, -1},	/* unmapped */
	{98, -1, -1},	/* unmapped */
	{99, -1, -1},	/* unmapped */
	{100, -1, -1},	/* unmapped */
	{101, -1, -1},	/* unmapped */
	{102, -1, -1},	/* unmapped */
	{103, -1, -1},	/* unmapped */
	{104, -1, -1},	/* unmapped */
	{105, -1, -1},	/* unmapped */
	{106, -1, -1},	/* unmapped */
	{107, -1, -1},	/* unmapped */
	{108, -1, -1},	/* unmapped */
	{109, -1, -1},	/* unmapped */
	{110, -1, -1},	/* unmapped */
	{111, -1, -1},	/* unmapped */
	{112, -1, -1},	/* unmapped */
	{113, -1, -1},	/* unmapped */
	{114, -1, -1},	/* unmapped */
	{115, -1, -1},	/* unmapped */
	{116, -1, -1},	/* unmapped */
	{117, -1, -1},	/* unmapped */
	{118, -1, -1},	/* unmapped */
	{119, -1, -1},	/* unmapped */
	{120, -1, -1},	/* unmapped */
	{121, -1, -1},	/* unmapped */
	{122, -1, -1},	/* unmapped */
	{123, -1, -1},	/* unmapped */
	{124, -1, -1},	/* unmapped */
	{125, -1, -1},	/* unmapped */
	{126, -1, -1},	/* unmapped */
	{127, -1, -1},	/* unmapped */
	{128, -1, -1},	/* unmapped */
	{129, -1, -1},	/* unmapped */
	{130, -1, -1},	/* unmapped */
	{131, -1, -1},	/* unmapped */
	{132, -1, -1},	/* unmapped */
	{133, -1, -1},	/* unmapped */
	{134, -1, -1},	/* unmapped */
	{135, -1, -1},	/* unmapped */
	{136, -1, -1},	/* unmapped */
	{137, -1, -1},	/* unmapped */
	{138, -1, -1},	/* unmapped */
	{139, -1, -1},	/* unmapped */
	{140, -1, -1},	/* unmapped */
	{141, -1, -1},	/* unmapped */
	{142, -1, -1},	/* unmapped */
	{143, -1, -1},	/* unmapped */
	{144, -1, -1},	/* unmapped */
	{145, -1, -1},	/* unmapped */
	{146, -1, -1},	/* unmapped */
	{147, -1, -1},	/* unmapped */
	{148, -1, -1},	/* unmapped */
	{149, -1, -1},	/* unmapped */
	{150, -1, -1},	/* unmapped */
	{151, -1, -1},	/* unmapped */
	{152, -1, -1},	/* unmapped */
	{153, -1, -1},	/* unmapped */
	{154, -1, -1},	/* unmapped */
	{155, -1, -1},	/* unmapped */
	{156, -1, -1},	/* unmapped */
	{157, -1, -1},	/* unmapped */
	{158, -1, -1},	/* unmapped */
	{159, -1, -1},	/* unmapped */
	{160, -1, -1},	/* unmapped */
	{161, -1, -1},	/* unmapped */
	{162, -1, -1},	/* unmapped */
	{163, -1, -1},	/* unmapped */
	{164, -1, -1},	/* unmapped */
	{165, -1, -1},	/* unmapped */
	{166, -1, -1},	/* unmapped */
	{167, -1, -1},	/* unmapped */
	{168, -1, -1},	/* unmapped */
};
S1G_CHAN_PAIRS_ASSERT_SIZE(s1g_ht_chan_pairs_au_2024);

/** Implements the JP specific channelisation scheme */
static const struct s1g_ht_chan_pair s1g_ht_chan_pairs_jp[] = {
	/* nulls for alignment */
	{-1, -1, -1},	/* unmapped */
	{1, -1, -1},	/* unmapped */
	{2, 38, 2},
	{3, -1, -1},	/* unmapped */
	{4, 54, 2},
	{5, -1, -1},	/* unmapped */
	{6, 46, 2},
	{7, -1, -1},	/* unmapped */
	{8, 62, 2},
	{9, 108, 1},
	{10, -1, -1},	/* unmapped */
	{11, -1, -1},	/* unmapped */
	{12, -1, -1},	/* unmapped */
	{13, 36, 1},
	{14, -1, -1},	/* unmapped */
	{15, 40, 1},
	{16, -1, -1},	/* unmapped */
	{17, 44, 1},
	{18, -1, -1},	/* unmapped */
	{19, 48, 1},
	{20, -1, -1},	/* unmapped */
	{21, 64, 1},
	{22, -1, -1},	/* unmapped */
	{23, -1, -1},	/* unmapped */
	{24, -1, -1},	/* unmapped */
	{25, -1, -1},	/* unmapped */
	{26, -1, -1},	/* unmapped */
	{27, -1, -1},	/* unmapped */
	{28, -1, -1},	/* unmapped */
	{29, -1, -1},	/* unmapped */
	{30, -1, -1},	/* unmapped */
	{31, -1, -1},	/* unmapped */
	{32, -1, -1},	/* unmapped */
	{33, -1, -1},	/* unmapped */
	{34, -1, -1},	/* unmapped */
	{35, -1, -1},	/* unmapped */
	{36, 42, 4},
	{37, -1, -1},	/* unmapped */
	{38, 58, 4},
	{39, -1, -1},	/* unmapped */
	{40, -1, -1},	/* unmapped */
	{41, -1, -1},	/* unmapped */
	{42, -1, -1},	/* unmapped */
	{43, -1, -1},	/* unmapped */
	{44, -1, -1},	/* unmapped */
	{45, -1, -1},	/* unmapped */
	{46, -1, -1},	/* unmapped */
	{47, -1, -1},	/* unmapped */
	{48, -1, -1},	/* unmapped */
	{49, -1, -1},	/* unmapped */
	{50, -1, -1},	/* unmapped */
	{51, -1, -1},	/* unmapped */
	{52, -1, -1},	/* unmapped */
	{53, -1, -1},	/* unmapped */
	{54, -1, -1},	/* unmapped */
	{55, -1, -1},	/* unmapped */
	{56, -1, -1},	/* unmapped */
	{57, -1, -1},	/* unmapped */
	{58, -1, -1},	/* unmapped */
	{59, -1, -1},	/* unmapped */
	{60, -1, -1},	/* unmapped */
	{61, -1, -1},	/* unmapped */
	{62, -1, -1},	/* unmapped */
	{63, -1, -1},	/* unmapped */
	{64, -1, -1},	/* unmapped */
	{65, -1, -1},	/* unmapped */
	{66, -1, -1},	/* unmapped */
	{67, -1, -1},	/* unmapped */
	{68, -1, -1},	/* unmapped */
	{69, -1, -1},	/* unmapped */
	{70, -1, -1},	/* unmapped */
	{71, -1, -1},	/* unmapped */
	{72, -1, -1},	/* unmapped */
	{73, -1, -1},	/* unmapped */
	{74, -1, -1},	/* unmapped */
	{75, -1, -1},	/* unmapped */
	{76, -1, -1},	/* unmapped */
	{77, -1, -1},	/* unmapped */
	{78, -1, -1},	/* unmapped */
	{79, -1, -1},	/* unmapped */
	{80, -1, -1},	/* unmapped */
	{81, -1, -1},	/* unmapped */
	{82, -1, -1},	/* unmapped */
	{83, -1, -1},	/* unmapped */
	{84, -1, -1},	/* unmapped */
	{85, -1, -1},	/* unmapped */
	{86, -1, -1},	/* unmapped */
	{87, -1, -1},	/* unmapped */
	{88, -1, -1},	/* unmapped */
	{89, -1, -1},	/* unmapped */
	{90, -1, -1},	/* unmapped */
	{91, -1, -1},	/* unmapped */
	{92, -1, -1},	/* unmapped */
	{93, -1, -1},	/* unmapped */
	/* JP850 transition channels */
	{94, 149, 1},
	{95, 151, 2},
	{96, 153, 1},
	{97, -1, -1},	/* unmapped */
	{98, -1, -1},	/* unmapped */
	{99, -1, -1},	/* unmapped */
	{100, -1, -1},	/* unmapped */
	{101, -1, -1},	/* unmapped */
	{102, -1, -1},	/* unmapped */
	{103, -1, -1},	/* unmapped */
	{104, -1, -1},	/* unmapped */
	{105, -1, -1},	/* unmapped */
	{106, -1, -1},	/* unmapped */
	{107, -1, -1},	/* unmapped */
	{108, -1, -1},	/* unmapped */
	{109, -1, -1},	/* unmapped */
	{110, -1, -1},	/* unmapped */
	{111, -1, -1},	/* unmapped */
	{112, -1, -1},	/* unmapped */
	{113, -1, -1},	/* unmapped */
	{114, -1, -1},	/* unmapped */
	{115, -1, -1},	/* unmapped */
	{116, -1, -1},	/* unmapped */
	{117, -1, -1},	/* unmapped */
	{118, -1, -1},	/* unmapped */
	{119, -1, -1},	/* unmapped */
	{120, -1, -1},	/* unmapped */
	{121, -1, -1},	/* unmapped */
	{122, -1, -1},	/* unmapped */
	{123, -1, -1},	/* unmapped */
	{124, -1, -1},	/* unmapped */
	{125, -1, -1},	/* unmapped */
	{126, -1, -1},	/* unmapped */
	{127, -1, -1},	/* unmapped */
	{128, -1, -1},	/* unmapped */
	{129, -1, -1},	/* unmapped */
	{130, -1, -1},	/* unmapped */
	{131, -1, -1},	/* unmapped */
	{132, -1, -1},	/* unmapped */
	{133, -1, -1},	/* unmapped */
	{134, -1, -1},	/* unmapped */
	{135, -1, -1},	/* unmapped */
	{136, -1, -1},	/* unmapped */
	{137, -1, -1},	/* unmapped */
	{138, -1, -1},	/* unmapped */
	{139, -1, -1},	/* unmapped */
	{140, -1, -1},	/* unmapped */
	{141, -1, -1},	/* unmapped */
	{142, -1, -1},	/* unmapped */
	{143, -1, -1},	/* unmapped */
	{144, -1, -1},	/* unmapped */
	{145, -1, -1},	/* unmapped */
	{146, -1, -1},	/* unmapped */
	{147, -1, -1},	/* unmapped */
	{148, -1, -1},	/* unmapped */
	{149, -1, -1},	/* unmapped */
	{150, -1, -1},	/* unmapped */
	{151, -1, -1},	/* unmapped */
	{152, -1, -1},	/* unmapped */
	{153, -1, -1},	/* unmapped */
	{154, -1, -1},	/* unmapped */
	{155, -1, -1},	/* unmapped */
	{156, -1, -1},	/* unmapped */
	{157, -1, -1},	/* unmapped */
	{158, -1, -1},	/* unmapped */
	{159, -1, -1},	/* unmapped */
	{160, -1, -1},	/* unmapped */
	{161, -1, -1},	/* unmapped */
	{162, -1, -1},	/* unmapped */
	{163, -1, -1},	/* unmapped */
	{164, -1, -1},	/* unmapped */
	{165, -1, -1},	/* unmapped */
	{166, -1, -1},	/* unmapped */
	{167, -1, -1},	/* unmapped */
	{168, -1, -1},	/* unmapped */
};
S1G_CHAN_PAIRS_ASSERT_SIZE(s1g_ht_chan_pairs_jp);

/** Implements the KR specific channelisation scheme */
static const struct s1g_ht_chan_pair s1g_ht_chan_pairs_kr[] = {
	/* nulls for alignment */
	{-1, -1, -1},
	{1, 36, 1},
	{2, -1, -1},	/* unmapped */
	{3, 40, 1},
	{4, -1, -1},	/* unmapped */
	{5, 44, 1},
	{6, -1, -1},	/* unmapped */
	{7, 48, 1},
	{8, -1, -1},	/* unmapped */
	{9, 52, 1},
	{10, -1, -1},	/* unmapped */
	{11, 56, 1},
	{12, -1, -1},	/* unmapped */
	{13, -1, -1},	/* unmapped */
	{14, -1, -1},	/* unmapped */
	{15, -1, -1},	/* unmapped */
	{16, -1, -1},	/* unmapped */
	{17, -1, -1},	/* unmapped */
	{18, -1, -1},	/* unmapped */
	{19, -1, -1},	/* unmapped */
	{20, -1, -1},	/* unmapped */
	{21, -1, -1},	/* unmapped */
	{22, -1, -1},	/* unmapped */
	{23, -1, -1},	/* unmapped */
	{24, -1, -1},	/* unmapped */
	{25, -1, -1},	/* unmapped */
	{26, -1, -1},	/* unmapped */
	{27, -1, -1},	/* unmapped */
	{28, -1, -1},	/* unmapped */
	{29, -1, -1},	/* unmapped */
	{30, -1, -1},	/* unmapped */
	{31, -1, -1},	/* unmapped */
	{32, -1, -1},	/* unmapped */
	{33, -1, -1},	/* unmapped */
	{34, -1, -1},	/* unmapped */
	{35, -1, -1},	/* unmapped */
	{36, -1, -1},	/* unmapped */
	{37, -1, -1},	/* unmapped */
	{38, -1, -1},	/* unmapped */
	{39, -1, -1},	/* unmapped */
	{40, -1, -1},	/* unmapped */
	{41, -1, -1},	/* unmapped */
	{42, -1, -1},	/* unmapped */
	{43, -1, -1},	/* unmapped */
	{44, -1, -1},	/* unmapped */
	{45, -1, -1},	/* unmapped */
	{46, -1, -1},	/* unmapped */
	{47, -1, -1},	/* unmapped */
	{48, -1, -1},	/* unmapped */
	{49, -1, -1},	/* unmapped */
	{50, -1, -1},	/* unmapped */
	{51, -1, -1},	/* unmapped */
	{52, -1, -1},	/* unmapped */
	{53, -1, -1},	/* unmapped */
	{54, -1, -1},	/* unmapped */
	{55, -1, -1},	/* unmapped */
	{56, -1, -1},	/* unmapped */
	{57, -1, -1},	/* unmapped */
	{58, -1, -1},	/* unmapped */
	{59, -1, -1},	/* unmapped */
	{60, -1, -1},	/* unmapped */
	{61, -1, -1},	/* unmapped */
	{62, -1, -1},	/* unmapped */
	{63, -1, -1},	/* unmapped */
	{64, -1, -1},	/* unmapped */
	{65, -1, -1},	/* unmapped */
	{66, -1, -1},	/* unmapped */
	{67, -1, -1},	/* unmapped */
	{68, -1, -1},	/* unmapped */
	{69, -1, -1},	/* unmapped */
	{70, -1, -1},	/* unmapped */
	{71, -1, -1},	/* unmapped */
	{72, -1, -1},	/* unmapped */
	{73, -1, -1},	/* unmapped */
	{74, -1, -1},	/* unmapped */
	{75, -1, -1},	/* unmapped */
	{76, -1, -1},	/* unmapped */
	{77, -1, -1},	/* unmapped */
	{78, -1, -1},	/* unmapped */
	{79, -1, -1},	/* unmapped */
	{80, -1, -1},	/* unmapped */
	{81, -1, -1},	/* unmapped */
	{82, -1, -1},	/* unmapped */
	{83, -1, -1},	/* unmapped */
	{84, -1, -1},	/* unmapped */
	{85, -1, -1},	/* unmapped */
	{86, -1, -1},	/* unmapped */
	{87, -1, -1},	/* unmapped */
	{88, -1, -1},	/* unmapped */
	{89, -1, -1},	/* unmapped */
	{90, -1, -1},	/* unmapped */
	{91, -1, -1},	/* unmapped */
	{92, -1, -1},	/* unmapped */
	{93, -1, -1},	/* unmapped */
	{94, -1, -1},	/* unmapped */
	{95, -1, -1},	/* unmapped */
	{96, -1, -1},	/* unmapped */
	{97, -1, -1},	/* unmapped */
	{98, -1, -1},	/* unmapped */
	{99, -1, -1},	/* unmapped */
	{100, -1, -1},	/* unmapped */
	{101, -1, -1},	/* unmapped */
	{102, -1, -1},	/* unmapped */
	{103, -1, -1},	/* unmapped */
	{104, -1, -1},	/* unmapped */
	{105, -1, -1},	/* unmapped */
	{106, -1, -1},	/* unmapped */
	{107, -1, -1},	/* unmapped */
	{108, -1, -1},	/* unmapped */
	{109, -1, -1},	/* unmapped */
	{110, -1, -1},	/* unmapped */
	{111, -1, -1},	/* unmapped */
	{112, -1, -1},	/* unmapped */
	{113, -1, -1},	/* unmapped */
	{114, -1, -1},	/* unmapped */
	{115, -1, -1},	/* unmapped */
	{116, -1, -1},	/* unmapped */
	{117, -1, -1},	/* unmapped */
	{118, -1, -1},	/* unmapped */
	{119, -1, -1},	/* unmapped */
	{120, -1, -1},	/* unmapped */
	{121, -1, -1},	/* unmapped */
	{122, -1, -1},	/* unmapped */
	{123, -1, -1},	/* unmapped */
	{124, -1, -1},	/* unmapped */
	{125, -1, -1},	/* unmapped */
	{126, -1, -1},	/* unmapped */
	{127, -1, -1},	/* unmapped */
	{128, -1, -1},	/* unmapped */
	{129, -1, -1},	/* unmapped */
	{130, -1, -1},	/* unmapped */
	{131, -1, -1},	/* unmapped */
	{132, -1, -1},	/* unmapped */
	{133, -1, -1},	/* unmapped */
	{134, -1, -1},	/* unmapped */
	{135, -1, -1},	/* unmapped */
	{136, -1, -1},	/* unmapped */
	{137, -1, -1},	/* unmapped */
	{138, -1, -1},	/* unmapped */
	{139, -1, -1},	/* unmapped */
	{140, -1, -1},	/* unmapped */
	{141, -1, -1},	/* unmapped */
	{142, -1, -1},	/* unmapped */
	{143, -1, -1},	/* unmapped */
	{144, -1, -1},	/* unmapped */
	{145, -1, -1},	/* unmapped */
	{146, -1, -1},	/* unmapped */
	{147, -1, -1},	/* unmapped */
	{148, -1, -1},	/* unmapped */
	{149, -1, -1},	/* unmapped */
	{150, -1, -1},	/* unmapped */
	{151, -1, -1},	/* unmapped */
	{152, -1, -1},	/* unmapped */
	{153, -1, -1},	/* unmapped */
	{154, -1, -1},	/* unmapped */
	{155, -1, -1},	/* unmapped */
	{156, -1, -1},	/* unmapped */
	{157, -1, -1},	/* unmapped */
	{158, -1, -1},	/* unmapped */
	{159, -1, -1},	/* unmapped */
	{160, -1, -1},	/* unmapped */
	{161, -1, -1},	/* unmapped */
	{162, -1, -1},	/* unmapped */
	{163, -1, -1},	/* unmapped */
	{164, -1, -1},	/* unmapped */
	{165, -1, -1},	/* unmapped */
	{166, -1, -1},	/* unmapped */
	{167, -1, -1},	/* unmapped */
	{168, -1, -1},	/* unmapped */
};
S1G_CHAN_PAIRS_ASSERT_SIZE(s1g_ht_chan_pairs_kr);

static const struct s1g_ht_chan_pair s1g_ht_chan_pairs_sg[] = {
	/* nulls for alignment */
	{-1, -1, -1},	/* unmapped */
	{1, -1, -1},	/* unmapped */
	{2, -1, -1},	/* unmapped */
	{3, -1, -1},	/* unmapped */
	{4, -1, -1},	/* unmapped */
	{5, -1, -1},	/* unmapped */
	{6, -1, -1},	/* unmapped */
	{7, -1, -1},	/* unmapped */
	{8, -1, -1},	/* unmapped */
	{9, -1, -1},	/* unmapped */
	{10, -1, -1},	/* unmapped */
	{11, -1, -1},	/* unmapped */
	{12, -1, -1},	/* unmapped */
	{13, -1, -1},	/* unmapped */
	{14, -1, -1},	/* unmapped */
	{15, -1, -1},	/* unmapped */
	{16, -1, -1},	/* unmapped */
	{17, -1, -1},	/* unmapped */
	{18, -1, -1},	/* unmapped */
	{19, -1, -1},	/* unmapped */
	{20, -1, -1},	/* unmapped */
	{21, -1, -1},	/* unmapped */
	{22, -1, -1},	/* unmapped */
	{23, -1, -1},	/* unmapped */
	{24, -1, -1},	/* unmapped */
	{25, -1, -1},	/* unmapped */
	{26, -1, -1},	/* unmapped */
	{27, -1, -1},	/* unmapped */
	{28, -1, -1},	/* unmapped */
	{29, -1, -1},	/* unmapped */
	{30, -1, -1},	/* unmapped */
	{31, 100, 1},
	{32, 102, 2},
	{33, 104, 1},
	{34, 106, 4},
	{35, 108, 1},
	{36, 110, 2},
	{37, 112, 1},
	{38, 114, 8},
	{39, 116, 1},
	{40, 118, 2},
	{41, 120, 1},
	{42, 122, 4},
	{43, 124, 1},
	{44, 126, 2},
	{45, 128, 1},
	{46, -1, -1},	/* unmapped */
	{47, -1, -1},	/* unmapped */
	{48, -1, -1},	/* unmapped */
	{49, -1, -1},	/* unmapped */
	{50, -1, -1},	/* unmapped */
	{51, -1, -1},	/* unmapped */
	{52, -1, -1},	/* unmapped */
	{53, -1, -1},	/* unmapped */
	{54, -1, -1},	/* unmapped */
	{55, -1, -1},	/* unmapped */
	{56, -1, -1},	/* unmapped */
	{57, -1, -1},	/* unmapped */
	{58, -1, -1},	/* unmapped */
	{59, -1, -1},	/* unmapped */
	{60, -1, -1},	/* unmapped */
	{61, -1, -1},	/* unmapped */
	{62, -1, -1},	/* unmapped */
	{63, -1, -1},	/* unmapped */
	{64, -1, -1},	/* unmapped */
	{65, -1, -1},	/* unmapped */
	{66, -1, -1},	/* unmapped */
	{67, -1, -1},	/* unmapped */
	{68, -1, -1},	/* unmapped */
	{69, -1, -1},	/* unmapped */
	{70, -1, -1},	/* unmapped */
	{71, -1, -1},	/* unmapped */
	{72, -1, -1},	/* unmapped */
	{73, -1, -1},	/* unmapped */
	{74, -1, -1},	/* unmapped */
	{75, -1, -1},	/* unmapped */
	{76, -1, -1},	/* unmapped */
	{77, -1, -1},	/* unmapped */
	{78, -1, -1},	/* unmapped */
	{79, -1, -1},	/* unmapped */
	{80, -1, -1},	/* unmapped */
	{81, -1, -1},	/* unmapped */
	{82, -1, -1},	/* unmapped */
	{83, -1, -1},	/* unmapped */
	{84, -1, -1},	/* unmapped */
	{85, -1, -1},	/* unmapped */
	{86, -1, -1},	/* unmapped */
	{87, -1, -1},	/* unmapped */
	{88, -1, -1},	/* unmapped */
	{89, -1, -1},	/* unmapped */
	{90, -1, -1},	/* unmapped */
	{91, -1, -1},	/* unmapped */
	{92, -1, -1},	/* unmapped */
	{93, -1, -1},	/* unmapped */
	{94, -1, -1},	/* unmapped */
	{95, -1, -1},	/* unmapped */
	{96, -1, -1},	/* unmapped */
	{97, -1, -1},	/* unmapped */
	{98, -1, -1},	/* unmapped */
	{99, -1, -1},	/* unmapped */
	{100, -1, -1},	/* unmapped */
	{101, -1, -1},	/* unmapped */
	{102, -1, -1},	/* unmapped */
	{103, -1, -1},	/* unmapped */
	{104, -1, -1},	/* unmapped */
	{105, -1, -1},	/* unmapped */
	{106, -1, -1},	/* unmapped */
	{107, -1, -1},	/* unmapped */
	{108, -1, -1},	/* unmapped */
	{109, -1, -1},	/* unmapped */
	{110, -1, -1},	/* unmapped */
	{111, -1, -1},	/* unmapped */
	{112, -1, -1},	/* unmapped */
	{113, -1, -1},	/* unmapped */
	{114, -1, -1},	/* unmapped */
	{115, -1, -1},	/* unmapped */
	{116, -1, -1},	/* unmapped */
	{117, -1, -1},	/* unmapped */
	{118, -1, -1},	/* unmapped */
	{119, -1, -1},	/* unmapped */
	{120, -1, -1},	/* unmapped */
	{121, -1, -1},	/* unmapped */
	{122, -1, -1},	/* unmapped */
	{123, -1, -1},	/* unmapped */
	{124, -1, -1},	/* unmapped */
	{125, -1, -1},	/* unmapped */
	{126, -1, -1},	/* unmapped */
	{127, -1, -1},	/* unmapped */
	{128, -1, -1},	/* unmapped */
	{129, -1, -1},	/* unmapped */
	{130, -1, -1},	/* unmapped */
	{131, -1, -1},	/* unmapped */
	{132, -1, -1},	/* unmapped */
	{133, -1, -1},	/* unmapped */
	{134, -1, -1},	/* unmapped */
	{135, -1, -1},	/* unmapped */
	{136, -1, -1},	/* unmapped */
	{137, -1, -1},	/* unmapped */
	{138, -1, -1},	/* unmapped */
	{139, -1, -1},	/* unmapped */
	{140, -1, -1},	/* unmapped */
	{141, -1, -1},	/* unmapped */
	{142, -1, -1},	/* unmapped */
	{143, -1, -1},	/* unmapped */
	{144, -1, -1},	/* unmapped */
	{145, -1, -1},	/* unmapped */
	{146, -1, -1},	/* unmapped */
	{147, -1, -1},	/* unmapped */
	{148, -1, -1},	/* unmapped */
	{149, -1, -1},	/* unmapped */
	{150, -1, -1},	/* unmapped */
	{151, -1, -1},	/* unmapped */
	{152, -1, -1},	/* unmapped */
	{153, -1, -1},	/* unmapped */
	{154, -1, -1},	/* unmapped */
	{155, -1, -1},	/* unmapped */
	{156, -1, -1},	/* unmapped */
	{157, -1, -1},	/* unmapped */
	{158, -1, -1},	/* unmapped */
	{159, -1, -1},	/* unmapped */
	{160, -1, -1},	/* unmapped */
	{161, -1, -1},	/* unmapped */
	{162, -1, -1},	/* unmapped */
	{163, -1, -1},	/* unmapped */
	{164, -1, -1},	/* unmapped */
	{165, -1, -1},	/* unmapped */
	{166, -1, -1},	/* unmapped */
	{167, -1, -1},	/* unmapped */
	{168, -1, -1},	/* unmapped */
};
S1G_CHAN_PAIRS_ASSERT_SIZE(s1g_ht_chan_pairs_sg);

/** Implements the TW (Taiwan) S1G to 5 GHz mapping, channels 162-168 only */
static const struct s1g_ht_chan_pair s1g_ht_chan_pairs_tw[] = {
	/* nulls for alignment */
	{-1, -1, -1},
	{1, -1, -1},	/* unmapped */
	{2, -1, -1},	/* unmapped */
	{3, -1, -1},	/* unmapped */
	{4, -1, -1},	/* unmapped */
	{5, -1, -1},	/* unmapped */
	{6, -1, -1},	/* unmapped */
	{7, -1, -1},	/* unmapped */
	{8, -1, -1},	/* unmapped */
	{9, -1, -1},	/* unmapped */
	{10, -1, -1},	/* unmapped */
	{11, -1, -1},	/* unmapped */
	{12, -1, -1},	/* unmapped */
	{13, -1, -1},	/* unmapped */
	{14, -1, -1},	/* unmapped */
	{15, -1, -1},	/* unmapped */
	{16, -1, -1},	/* unmapped */
	{17, -1, -1},	/* unmapped */
	{18, -1, -1},	/* unmapped */
	{19, -1, -1},	/* unmapped */
	{20, -1, -1},	/* unmapped */
	{21, -1, -1},	/* unmapped */
	{22, -1, -1},	/* unmapped */
	{23, -1, -1},	/* unmapped */
	{24, -1, -1},	/* unmapped */
	{25, -1, -1},	/* unmapped */
	{26, -1, -1},	/* unmapped */
	{27, -1, -1},	/* unmapped */
	{28, -1, -1},	/* unmapped */
	{29, -1, -1},	/* unmapped */
	{30, -1, -1},	/* unmapped */
	{31, -1, -1},	/* unmapped */
	{32, -1, -1},	/* unmapped */
	{33, -1, -1},	/* unmapped */
	{34, -1, -1},	/* unmapped */
	{35, -1, -1},	/* unmapped */
	{36, -1, -1},	/* unmapped */
	{37, -1, -1},	/* unmapped */
	{38, -1, -1},	/* unmapped */
	{39, -1, -1},	/* unmapped */
	{40, -1, -1},	/* unmapped */
	{41, -1, -1},	/* unmapped */
	{42, -1, -1},	/* unmapped */
	{43, -1, -1},	/* unmapped */
	{44, -1, -1},	/* unmapped */
	{45, -1, -1},	/* unmapped */
	{46, -1, -1},	/* unmapped */
	{47, -1, -1},	/* unmapped */
	{48, -1, -1},	/* unmapped */
	{49, -1, -1},	/* unmapped */
	{50, -1, -1},	/* unmapped */
	{51, -1, -1},	/* unmapped */
	{52, -1, -1},	/* unmapped */
	{53, -1, -1},	/* unmapped */
	{54, -1, -1},	/* unmapped */
	{55, -1, -1},	/* unmapped */
	{56, -1, -1},	/* unmapped */
	{57, -1, -1},	/* unmapped */
	{58, -1, -1},	/* unmapped */
	{59, -1, -1},	/* unmapped */
	{60, -1, -1},	/* unmapped */
	{61, -1, -1},	/* unmapped */
	{62, -1, -1},	/* unmapped */
	{63, -1, -1},	/* unmapped */
	{64, -1, -1},	/* unmapped */
	{65, -1, -1},	/* unmapped */
	{66, -1, -1},	/* unmapped */
	{67, -1, -1},	/* unmapped */
	{68, -1, -1},	/* unmapped */
	{69, -1, -1},	/* unmapped */
	{70, -1, -1},	/* unmapped */
	{71, -1, -1},	/* unmapped */
	{72, -1, -1},	/* unmapped */
	{73, -1, -1},	/* unmapped */
	{74, -1, -1},	/* unmapped */
	{75, -1, -1},	/* unmapped */
	{76, -1, -1},	/* unmapped */
	{77, -1, -1},	/* unmapped */
	{78, -1, -1},	/* unmapped */
	{79, -1, -1},	/* unmapped */
	{80, -1, -1},	/* unmapped */
	{81, -1, -1},	/* unmapped */
	{82, -1, -1},	/* unmapped */
	{83, -1, -1},	/* unmapped */
	{84, -1, -1},	/* unmapped */
	{85, -1, -1},	/* unmapped */
	{86, -1, -1},	/* unmapped */
	{87, -1, -1},	/* unmapped */
	{88, -1, -1},	/* unmapped */
	{89, -1, -1},	/* unmapped */
	{90, -1, -1},	/* unmapped */
	{91, -1, -1},	/* unmapped */
	{92, -1, -1},	/* unmapped */
	{93, -1, -1},	/* unmapped */
	{94, -1, -1},	/* unmapped */
	{95, -1, -1},	/* unmapped */
	{96, -1, -1},	/* unmapped */
	{97, -1, -1},	/* unmapped */
	{98, -1, -1},	/* unmapped */
	{99, -1, -1},	/* unmapped */
	{100, -1, -1},	/* unmapped */
	{101, -1, -1},	/* unmapped */
	{102, -1, -1},	/* unmapped */
	{103, -1, -1},	/* unmapped */
	{104, -1, -1},	/* unmapped */
	{105, -1, -1},	/* unmapped */
	{106, -1, -1},	/* unmapped */
	{107, -1, -1},	/* unmapped */
	{108, -1, -1},	/* unmapped */
	{109, -1, -1},	/* unmapped */
	{110, -1, -1},	/* unmapped */
	{111, -1, -1},	/* unmapped */
	{112, -1, -1},	/* unmapped */
	{113, -1, -1},	/* unmapped */
	{114, -1, -1},	/* unmapped */
	{115, -1, -1},	/* unmapped */
	{116, -1, -1},	/* unmapped */
	{117, -1, -1},	/* unmapped */
	{118, -1, -1},	/* unmapped */
	{119, -1, -1},	/* unmapped */
	{120, -1, -1},	/* unmapped */
	{121, -1, -1},	/* unmapped */
	{122, -1, -1},	/* unmapped */
	{123, -1, -1},	/* unmapped */
	{124, -1, -1},	/* unmapped */
	{125, -1, -1},	/* unmapped */
	{126, -1, -1},	/* unmapped */
	{127, -1, -1},	/* unmapped */
	{128, -1, -1},	/* unmapped */
	{129, -1, -1},	/* unmapped */
	{130, -1, -1},	/* unmapped */
	{131, -1, -1},	/* unmapped */
	{132, -1, -1},	/* unmapped */
	{133, -1, -1},	/* unmapped */
	{134, -1, -1},	/* unmapped */
	{135, -1, -1},	/* unmapped */
	{136, -1, -1},	/* unmapped */
	{137, -1, -1},	/* unmapped */
	{138, -1, -1},	/* unmapped */
	{139, -1, -1},	/* unmapped */
	{140, -1, -1},	/* unmapped */
	{141, -1, -1},	/* unmapped */
	{142, -1, -1},	/* unmapped */
	{143, -1, -1},	/* unmapped */
	{144, -1, -1},	/* unmapped */
	{145, -1, -1},	/* unmapped */
	{146, -1, -1},	/* unmapped */
	{147, -1, -1},	/* unmapped */
	{148, -1, -1},	/* unmapped */
	{149, -1, -1},	/* unmapped */
	{150, -1, -1},	/* unmapped */
	{151, -1, -1},	/* unmapped */
	{152, -1, -1},	/* unmapped */
	{153, -1, -1},	/* unmapped */
	{154, -1, -1},	/* unmapped */
	{155, -1, -1},	/* unmapped */
	{156, -1, -1},	/* unmapped */
	{157, -1, -1},	/* unmapped */
	{158, -1, -1},	/* unmapped */
	{159, -1, -1},	/* unmapped */
	{160, -1, -1},	/* unmapped */
	{161, -1, -1},	/* unmapped */
	{162, 36, 1},
	{163, 38, 2},
	{164, 40, 1},
	{165, 42, 4},
	{166, 44, 1},
	{167, 46, 2},
	{168, 48, 1},
};
S1G_CHAN_PAIRS_ASSERT_SIZE(s1g_ht_chan_pairs_tw);

/** Pointer to the configured channelisation pair map */
static const struct s1g_ht_chan_pair *s1g_ht_chan_pairs = s1g_ht_chan_pairs_default;
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

static u32 channelization_scheme_in_use;

bool morse_dot11_2020_channelization_is_in_use(void)
{
	return (channelization_scheme_in_use == CHANNELIZATION_SCHEME_IEEE80211_2020);
}

u32 morse_get_channelization_scheme_in_use(void)
{
	return channelization_scheme_in_use;
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
void morse_set_s1g_ht_chan_pairs(const char *cc)
{
	if (cc && strncmp("JP", cc, COUNTRY_CODE_LEN) == 0)
		s1g_ht_chan_pairs = s1g_ht_chan_pairs_jp;
	else if (cc && strncmp("KR", cc, COUNTRY_CODE_LEN) == 0)
		s1g_ht_chan_pairs = s1g_ht_chan_pairs_kr;
	else if (cc && strncmp("AU", cc, COUNTRY_CODE_LEN) == 0 &&
		!morse_dot11_2020_channelization_is_in_use())
		s1g_ht_chan_pairs = channelization_scheme_in_use ==
			CHANNELIZATION_SCHEME_IEEE80211_REVMF ? s1g_ht_chan_pairs_au :
			s1g_ht_chan_pairs_au_2024;
	else if (cc && strncmp("SG", cc, COUNTRY_CODE_LEN) == 0)
		s1g_ht_chan_pairs = s1g_ht_chan_pairs_sg;
	else if (cc && strncmp("TW", cc, COUNTRY_CODE_LEN) == 0)
		s1g_ht_chan_pairs = s1g_ht_chan_pairs_tw;
	else if (morse_is_revmf_channelization_country(cc) && morse_cc_uses_au_channelization(cc))
		/* Countries that follow AUs revmf channelization s1g->ht mapping */
		s1g_ht_chan_pairs = s1g_ht_chan_pairs_au;
	else
		s1g_ht_chan_pairs = s1g_ht_chan_pairs_default;
}

int morse_s1g_verify_ht_chan_pairs(void)
{
	int c;

	for (c = S1G_CHAN_MIN; c < S1G_CHAN_COUNT; c++) {
		if (s1g_ht_chan_pairs == NULL ||
			s1g_ht_chan_pairs[c].s1g_channel != c) {
			return -1;
		}
	}

	return 0;
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

/* Country code of supported countries, extendable in future
 * mapping to countries in struct ah_class.
 */
static const char *ah_country[] = {
	[MORSE_AR] = "AR",
	[MORSE_AU] = "AU",
	[MORSE_BR] = "BR",
	[MORSE_CA] = "CA",
	[MORSE_CL] = "CL",
	[MORSE_CO] = "CO",
	[MORSE_EU] = "EU",
	[MORSE_GB] = "GB",
	[MORSE_IN] = "IN",
	[MORSE_JP] = "JP",
	[MORSE_KR] = "KR",
	[MORSE_MX] = "MX",
	[MORSE_NZ] = "NZ",
	[MORSE_SG] = "SG",
	[MORSE_US] = "US",
	[MORSE_AL] = "AL",
	[MORSE_AT] = "AT",
	[MORSE_BE] = "BE",
	[MORSE_BA] = "BA",
	[MORSE_BG] = "BG",
	[MORSE_HR] = "HR",
	[MORSE_CY] = "CY",
	[MORSE_CZ] = "CZ",
	[MORSE_DK] = "DK",
	[MORSE_EE] = "EE",
	[MORSE_FI] = "FI",
	[MORSE_FR] = "FR",
	[MORSE_DE] = "DE",
	[MORSE_GR] = "GR",
	[MORSE_HU] = "HU",
	[MORSE_IS] = "IS",
	[MORSE_IE] = "IE",
	[MORSE_IT] = "IT",
	[MORSE_LV] = "LV",
	[MORSE_LI] = "LI",
	[MORSE_LT] = "LT",
	[MORSE_LU] = "LU",
	[MORSE_MT] = "MT",
	[MORSE_MD] = "MD",
	[MORSE_NL] = "NL",
	[MORSE_MK] = "MK",
	[MORSE_NO] = "NO",
	[MORSE_PL] = "PL",
	[MORSE_PT] = "PT",
	[MORSE_RO] = "RO",
	[MORSE_SK] = "SK",
	[MORSE_SI] = "SI",
	[MORSE_ES] = "ES",
	[MORSE_SE] = "SE",
	[MORSE_CH] = "CH",
	[MORSE_TR] = "TR",
	[MORSE_AD] = "AD",
	[MORSE_GF] = "GF",
	[MORSE_GE] = "GE",
	[MORSE_KE] = "KE",
	[MORSE_MC] = "MC",
	[MORSE_ME] = "ME",
	[MORSE_SM] = "SM",
	[MORSE_RS] = "RS",
	[MORSE_UG] = "UG",
	[MORSE_UA] = "UA",
	[MORSE_VA] = "VA",
	[MORSE_BS] = "BS",
	[MORSE_BB] = "BB",
	[MORSE_BZ] = "BZ",
	[MORSE_CR] = "CR",
	[MORSE_GY] = "GY",
	[MORSE_HN] = "HN",
	[MORSE_JM] = "JM",
	[MORSE_NI] = "NI",
	[MORSE_PA] = "PA",
	[MORSE_EC] = "EC",
	[MORSE_SV] = "SV",
	[MORSE_HT] = "HT",
	[MORSE_UY] = "UY",
	[MORSE_TW] = "TW",
#ifdef CONFIG_MORSE_WORLD_SCAN
	[MORSE_WORLD] = "00",
#endif /* CONFIG_MORSE_WORLD_SCAN */
};

static const struct ah_class us1 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 1,
	.global_op_class = 68,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"US", "CA", "BR", "MX", "BS", "BB", "BZ", "CR", "GY", "HN", "JM", "NI", "PA"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(1) |
		S1G_CHAN_ENABLED_FLAG(3) |
		S1G_CHAN_ENABLED_FLAG(5) |
		S1G_CHAN_ENABLED_FLAG(7) |
		S1G_CHAN_ENABLED_FLAG(9) |
		S1G_CHAN_ENABLED_FLAG(11) |
		S1G_CHAN_ENABLED_FLAG(13) |
		S1G_CHAN_ENABLED_FLAG(15) |
		S1G_CHAN_ENABLED_FLAG(17) |
		S1G_CHAN_ENABLED_FLAG(19) |
		S1G_CHAN_ENABLED_FLAG(21) |
		S1G_CHAN_ENABLED_FLAG(23) |
		S1G_CHAN_ENABLED_FLAG(25) |
		S1G_CHAN_ENABLED_FLAG(27) |
		S1G_CHAN_ENABLED_FLAG(29) |
		S1G_CHAN_ENABLED_FLAG(31) |
		S1G_CHAN_ENABLED_FLAG(33) |
		S1G_CHAN_ENABLED_FLAG(35) |
		S1G_CHAN_ENABLED_FLAG(37) |
		S1G_CHAN_ENABLED_FLAG(39) |
		S1G_CHAN_ENABLED_FLAG(41) |
		S1G_CHAN_ENABLED_FLAG(43) |
		S1G_CHAN_ENABLED_FLAG(45) |
		S1G_CHAN_ENABLED_FLAG(47) |
		S1G_CHAN_ENABLED_FLAG(49) |
		S1G_CHAN_ENABLED_FLAG(51)
	),
};

static const struct ah_class us2 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 2,
	.global_op_class = 69,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"US", "CA", "BR", "MX", "BS", "BB", "BZ", "CR", "GY", "HN", "JM", "NI", "PA"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(2) |
		S1G_CHAN_ENABLED_FLAG(6) |
		S1G_CHAN_ENABLED_FLAG(10) |
		S1G_CHAN_ENABLED_FLAG(14) |
		S1G_CHAN_ENABLED_FLAG(18) |
		S1G_CHAN_ENABLED_FLAG(22) |
		S1G_CHAN_ENABLED_FLAG(26) |
		S1G_CHAN_ENABLED_FLAG(30) |
		S1G_CHAN_ENABLED_FLAG(34) |
		S1G_CHAN_ENABLED_FLAG(38) |
		S1G_CHAN_ENABLED_FLAG(42) |
		S1G_CHAN_ENABLED_FLAG(46) |
		S1G_CHAN_ENABLED_FLAG(50)
	),
};

static const struct ah_class us3 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 3,
	.global_op_class = 70,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"US", "CA", "BR", "MX", "BS", "BB", "BZ", "CR", "GY", "HN", "JM", "NI", "PA"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(8) |
		S1G_CHAN_ENABLED_FLAG(16) |
		S1G_CHAN_ENABLED_FLAG(24) |
		S1G_CHAN_ENABLED_FLAG(32) |
		S1G_CHAN_ENABLED_FLAG(40) |
		S1G_CHAN_ENABLED_FLAG(48)
	),
};

static const struct ah_class us4 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 4,
	.global_op_class = 71,
	.s1g_width = IEEE80211_CHAN_8MHZ,
	.cc_list = {"US", "CA", "BR", "MX", "BS", "BB", "BZ", "CR", "GY", "HN", "JM", "NI", "PA"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(12) |
		S1G_CHAN_ENABLED_FLAG(28) |
		S1G_CHAN_ENABLED_FLAG(44)
	),
};

static const struct ah_class eu6 = {
	.s1g_freq_start = 863000,
	.s1g_op_class = 6,
	.global_op_class = 66,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"EU", "GB", "IN",
		    "AL", "AT", "BE", "BA", "BG", "HR", "CY", "CZ", "DK", "EE",
		    "FI", "FR", "DE", "GR", "HU", "IS", "IE", "IT", "LV", "LI",
		    "LT", "LU", "MT", "MD", "NL", "MK", "NO", "PL", "PT", "RO",
		    "SK", "SI", "ES", "SE", "CH", "TR", "AD", "GF", "GE", "KE",
		    "MC", "ME", "SM", "RS", "UG", "UA", "VA"},
	/* Default (EU/GB) channels */
	.chans = (
		S1G_CHAN_ENABLED_FLAG(1) |
		S1G_CHAN_ENABLED_FLAG(3) |
		S1G_CHAN_ENABLED_FLAG(5) |
		S1G_CHAN_ENABLED_FLAG(7) |
		S1G_CHAN_ENABLED_FLAG(9)
	),
	/* IN permits only the upper three channels of class 6 */
	.cc_chan_subset = {
		.cc_list = {"IN"},
		.chans = (
			S1G_CHAN_ENABLED_FLAG(5) |
			S1G_CHAN_ENABLED_FLAG(7) |
			S1G_CHAN_ENABLED_FLAG(9)
		),
	},
};

static const struct ah_class jp8 = {
	.s1g_freq_start = 916500,
	.s1g_op_class = 8,
	.global_op_class = 73,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"JP"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(9) |
		S1G_CHAN_ENABLED_FLAG(13) |
		S1G_CHAN_ENABLED_FLAG(15) |
		S1G_CHAN_ENABLED_FLAG(17) |
		S1G_CHAN_ENABLED_FLAG(19) |
		S1G_CHAN_ENABLED_FLAG(21)
	),
};

static const struct ah_class jp9 = {
	.s1g_freq_start = 922500,
	.s1g_op_class = 9,
	.global_op_class = 64,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"JP"},
	.chans = (
			S1G_CHAN_ENABLED_FLAG(2) |
			S1G_CHAN_ENABLED_FLAG(6)
	),
};

static const struct ah_class jp10 = {
	.s1g_freq_start = 922500,
	.s1g_op_class = 10,
	.global_op_class = 64,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"JP"},
	.chans = (
			S1G_CHAN_ENABLED_FLAG(4) |
			S1G_CHAN_ENABLED_FLAG(8)
	),
};

static const struct ah_class jp11 = {
	.s1g_freq_start = 906500,
	.s1g_op_class = 11,
	.global_op_class = 65,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"JP"},
	.chans = S1G_CHAN_ENABLED_FLAG(36),
};

static const struct ah_class jp12 = {
	.s1g_freq_start = 906500,
	.s1g_op_class = 12,
	.global_op_class = 65,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"JP"},
	.chans = S1G_CHAN_ENABLED_FLAG(38),
};

/*
 * JP850 transition channels, approved by the Japan regulator.
 * Proprietary op classes (S1G == global); may need renumbering if formally standardized.
 * The channels don't fit in the chans bitmap, so stored in extra_chans.
 */
static const u8 jp195_chans[] = {94, 96};

static const struct ah_class jp195 = {
	.s1g_freq_start = 800000,
	.s1g_op_class = 195,
	.global_op_class = 195,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"JP"},
	.extra_chans = jp195_chans,
	.extra_chans_len = ARRAY_SIZE(jp195_chans),
};

static const u8 jp196_chans[] = {95};

static const struct ah_class jp196 = {
	.s1g_freq_start = 800000,
	.s1g_op_class = 196,
	.global_op_class = 196,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"JP"},
	.extra_chans = jp196_chans,
	.extra_chans_len = ARRAY_SIZE(jp196_chans),
};

/* TW (Taiwan) 920-925 MHz, channels 162-168 don't fit in the chans bitmap */
static const u8 tw32_chans[] = {162, 164, 166, 168};

static const struct ah_class tw32 = {
	.s1g_freq_start = 840000,
	.s1g_op_class = 32,
	.global_op_class = 54,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"TW"},
	.extra_chans = tw32_chans,
	.extra_chans_len = ARRAY_SIZE(tw32_chans),
};

static const u8 tw33_chans[] = {163, 167};

static const struct ah_class tw33 = {
	.s1g_freq_start = 840000,
	.s1g_op_class = 33,
	.global_op_class = 55,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"TW"},
	.extra_chans = tw33_chans,
	.extra_chans_len = ARRAY_SIZE(tw33_chans),
};

static const u8 tw34_chans[] = {165};

static const struct ah_class tw34 = {
	.s1g_freq_start = 840000,
	.s1g_op_class = 34,
	.global_op_class = 56,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"TW"},
	.extra_chans = tw34_chans,
	.extra_chans_len = ARRAY_SIZE(tw34_chans),
};

static const struct ah_class kr14 = {
	.s1g_freq_start = 917000,
	.s1g_op_class = 14,
	.global_op_class = 74,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"KR"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(1) |
		S1G_CHAN_ENABLED_FLAG(3) |
		S1G_CHAN_ENABLED_FLAG(5) |
		S1G_CHAN_ENABLED_FLAG(7) |
		S1G_CHAN_ENABLED_FLAG(9) |
		S1G_CHAN_ENABLED_FLAG(11)
	),
};

static const struct ah_class sg18 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 18,
	.global_op_class = 68,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"SG"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(31) |
		S1G_CHAN_ENABLED_FLAG(33) |
		S1G_CHAN_ENABLED_FLAG(35) |
		S1G_CHAN_ENABLED_FLAG(37) |
		S1G_CHAN_ENABLED_FLAG(39) |
		S1G_CHAN_ENABLED_FLAG(41) |
		S1G_CHAN_ENABLED_FLAG(43) |
		S1G_CHAN_ENABLED_FLAG(45)
	),
};

static const struct ah_class sg20 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 20,
	.global_op_class = 61,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"SG"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(32) |
		S1G_CHAN_ENABLED_FLAG(36) |
		S1G_CHAN_ENABLED_FLAG(40) |
		S1G_CHAN_ENABLED_FLAG(44)
	),
};

static const struct ah_class sg21 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 21,
	.global_op_class = 62,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"SG"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(34) |
		S1G_CHAN_ENABLED_FLAG(42)
	),
};

static const struct ah_class au22_2020 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 22,
	.global_op_class = 68,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"AU"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(27) |
		S1G_CHAN_ENABLED_FLAG(29) |
		S1G_CHAN_ENABLED_FLAG(31) |
		S1G_CHAN_ENABLED_FLAG(33) |
		S1G_CHAN_ENABLED_FLAG(35) |
		S1G_CHAN_ENABLED_FLAG(37) |
		S1G_CHAN_ENABLED_FLAG(39) |
		S1G_CHAN_ENABLED_FLAG(41) |
		S1G_CHAN_ENABLED_FLAG(43) |
		S1G_CHAN_ENABLED_FLAG(45) |
		S1G_CHAN_ENABLED_FLAG(47) |
		S1G_CHAN_ENABLED_FLAG(49) |
		S1G_CHAN_ENABLED_FLAG(51)
	),
};

static const struct ah_class au23_2020 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 23,
	.global_op_class = 69,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"AU"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(30) |
		S1G_CHAN_ENABLED_FLAG(34) |
		S1G_CHAN_ENABLED_FLAG(38) |
		S1G_CHAN_ENABLED_FLAG(42) |
		S1G_CHAN_ENABLED_FLAG(46) |
		S1G_CHAN_ENABLED_FLAG(50)
	),
};

static const struct ah_class au24_2020 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 24,
	.global_op_class = 70,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"AU"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(32) |
		S1G_CHAN_ENABLED_FLAG(40) |
		S1G_CHAN_ENABLED_FLAG(48)
	),
};

static const struct ah_class au25_2020 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 25,
	.global_op_class = 71,
	.s1g_width = IEEE80211_CHAN_8MHZ,
	.cc_list = {"AU"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(44)
	),
};

static const struct ah_class au22 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 22,
	.global_op_class = 50,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"AU", "AR", "CL", "CO", "EC", "SV", "HT", "UY"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(28) |
		S1G_CHAN_ENABLED_FLAG(30) |
		S1G_CHAN_ENABLED_FLAG(32) |
		S1G_CHAN_ENABLED_FLAG(34) |
		S1G_CHAN_ENABLED_FLAG(36) |
		S1G_CHAN_ENABLED_FLAG(38) |
		S1G_CHAN_ENABLED_FLAG(40) |
		S1G_CHAN_ENABLED_FLAG(42) |
		S1G_CHAN_ENABLED_FLAG(44) |
		S1G_CHAN_ENABLED_FLAG(46) |
		S1G_CHAN_ENABLED_FLAG(48) |
		S1G_CHAN_ENABLED_FLAG(50)
	),
};

static const struct ah_class au23 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 23,
	.global_op_class = 51,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"AU", "AR", "CL", "CO", "EC", "SV", "HT", "UY"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(29) |
		S1G_CHAN_ENABLED_FLAG(33) |
		S1G_CHAN_ENABLED_FLAG(37) |
		S1G_CHAN_ENABLED_FLAG(41) |
		S1G_CHAN_ENABLED_FLAG(45) |
		S1G_CHAN_ENABLED_FLAG(49)
	),
};

/* AU 2024, including proposed channels 51 and 59 */
static const struct ah_class au24 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 24,
	.global_op_class = 52,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"AU", "AR", "CL", "CO", "EC", "SV", "HT", "UY"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(31) |
		S1G_CHAN_ENABLED_FLAG(39) |
		S1G_CHAN_ENABLED_FLAG(47)
	),
};

/* AU 2024, including proposed channel 55 */
static const struct ah_class au25 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 25,
	.global_op_class = 53,
	.s1g_width = IEEE80211_CHAN_8MHZ,
	.cc_list = {"AU", "AR", "CL", "CO", "EC", "SV", "HT", "UY"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(35) |
		S1G_CHAN_ENABLED_FLAG(43)
	),
};

/* AU Proposed */
static const struct ah_class au39 = {
	.s1g_freq_start = 894000,
	.s1g_op_class = 39,
	.global_op_class = 48,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"AU", "AR", "CL", "CO", "EC", "SV", "HT", "UY"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(51) |
		S1G_CHAN_ENABLED_FLAG(59)
	),
};

/* AU Proposed */
static const struct ah_class au40 = {
	.s1g_freq_start = 894000,
	.s1g_op_class = 40,
	.global_op_class = 49,
	.s1g_width = IEEE80211_CHAN_8MHZ,
	.cc_list = {"AU", "AR", "CL", "CO", "EC", "SV", "HT", "UY"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(55)
	),
};

static const struct ah_class nz26 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 26,
	.global_op_class = 68,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"NZ"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(27) |
		S1G_CHAN_ENABLED_FLAG(29) |
		S1G_CHAN_ENABLED_FLAG(31) |
		S1G_CHAN_ENABLED_FLAG(33) |
		S1G_CHAN_ENABLED_FLAG(35) |
		S1G_CHAN_ENABLED_FLAG(37) |
		S1G_CHAN_ENABLED_FLAG(39) |
		S1G_CHAN_ENABLED_FLAG(41) |
		S1G_CHAN_ENABLED_FLAG(43) |
		S1G_CHAN_ENABLED_FLAG(45) |
		S1G_CHAN_ENABLED_FLAG(47) |
		S1G_CHAN_ENABLED_FLAG(49) |
		S1G_CHAN_ENABLED_FLAG(51)
	),
};


static const struct ah_class nz27 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 27,
	.global_op_class = 69,
	.s1g_width = IEEE80211_CHAN_2MHZ,
	.cc_list = {"NZ"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(30) |
		S1G_CHAN_ENABLED_FLAG(34) |
		S1G_CHAN_ENABLED_FLAG(38) |
		S1G_CHAN_ENABLED_FLAG(42) |
		S1G_CHAN_ENABLED_FLAG(46) |
		S1G_CHAN_ENABLED_FLAG(50)
	),
};

static const struct ah_class nz28 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 28,
	.global_op_class = 70,
	.s1g_width = IEEE80211_CHAN_4MHZ,
	.cc_list = {"NZ"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(32) |
		S1G_CHAN_ENABLED_FLAG(40) |
		S1G_CHAN_ENABLED_FLAG(48)
	),
};

static const struct ah_class nz29 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 29,
	.global_op_class = 71,
	.s1g_width = IEEE80211_CHAN_8MHZ,
	.cc_list = {"NZ"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(44)
	),
};

static const struct ah_class eu30 = {
	.s1g_freq_start = 901400,
	.s1g_op_class = 30,
	.global_op_class = 77,
	.s1g_width = IEEE80211_CHAN_1MHZ,
	.cc_list = {"AT", "BE", "BG", "FI", "FR", "GB", "IS", "IE", "IT", "LT",
		    "MD", "MK", "PT", "SK", "SI", "SE", "TR", "UG", "CY", "DK",
		    "HU", "LV", "PL", "ES", "LU"},
	/* Default: full class 77 channel set (channels 31, 33, 35) */
	.chans = (
		S1G_CHAN_ENABLED_FLAG(31)|
		S1G_CHAN_ENABLED_FLAG(33)|
		S1G_CHAN_ENABLED_FLAG(35)
	),
	/* These countries permit only the upper two channels of class 77 */
	.cc_chan_subset = {
		.cc_list = {"BG", "FI", "FR", "GB", "IT", "TR", "LU"},
		.chans = (
			S1G_CHAN_ENABLED_FLAG(33)|
			S1G_CHAN_ENABLED_FLAG(35)
		),
	},
};

static const struct ah_class sg31 = {
	.s1g_freq_start = 902000,
	.s1g_op_class = 31,
	.global_op_class = 63,
	.s1g_width = IEEE80211_CHAN_8MHZ,
	.cc_list = {"SG"},
	.chans = (
		S1G_CHAN_ENABLED_FLAG(38)
	),
};

/* Operating classes per IEEE Std 802.11-2020 */
static const struct ah_class
		*s1g_op_classes_2020[S1G_OP_CLASS_TABLE_LEN] = {
	[1] = &us1,
	[2] = &us2,
	[3] = &us3,
	[4] = &us4,
	[6] = &eu6,
	[8] = &jp8,
	[9] = &jp9,
	[10] = &jp10,
	[11] = &jp11,
	[12] = &jp12,
	[14] = &kr14,
	[18] = &sg18,
	[20] = &sg20,
	[21] = &sg21,
	[22] = &au22_2020,
	[23] = &au23_2020,
	[24] = &au24_2020,
	[25] = &au25_2020,
	[26] = &nz26,
	[27] = &nz27,
	[28] = &nz28,
	[29] = &nz29,
	[30] = &eu30,
	[31] = &sg31,
	[32] = &tw32,
	[33] = &tw33,
	[34] = &tw34,
	/* JP850MHz Proprietary Operating classes */
	[MORSE_JP850_1MHZ_OP_CLASS] = &jp195,
	[MORSE_JP850_2MHZ_OP_CLASS] = &jp196,
};

/* Operating classes per IEEE Std 802.11-REVmf */
static const struct ah_class
		*s1g_op_classes_revmf[S1G_OP_CLASS_TABLE_LEN] = {
	[1] = &us1,
	[2] = &us2,
	[3] = &us3,
	[4] = &us4,
	[6] = &eu6,
	[8] = &jp8,
	[9] = &jp9,
	[10] = &jp10,
	[11] = &jp11,
	[12] = &jp12,
	[14] = &kr14,
	[18] = &sg18,
	[20] = &sg20,
	[21] = &sg21,
	[22] = &au22,
	[23] = &au23,
	[24] = &au24,
	[25] = &au25,
	[26] = &nz26,
	[27] = &nz27,
	[28] = &nz28,
	[29] = &nz29,
	[30] = &eu30,
	[31] = &sg31,
	[32] = &tw32,
	[33] = &tw33,
	[34] = &tw34,
	[39] = &au39,
	[40] = &au40,
	/* JP850MHz Proprietary Operating classes */
	[MORSE_JP850_1MHZ_OP_CLASS] = &jp195,
	[MORSE_JP850_2MHZ_OP_CLASS] = &jp196,
};

/* Operating classes per IEEE Std 802.11-2024 */
static const struct ah_class
		*s1g_op_classes_2024[S1G_OP_CLASS_TABLE_LEN] = {
	[1] = &us1,
	[2] = &us2,
	[3] = &us3,
	[4] = &us4,
	[6] = &eu6,
	[8] = &jp8,
	[9] = &jp9,
	[10] = &jp10,
	[11] = &jp11,
	[12] = &jp12,
	[14] = &kr14,
	[18] = &sg18,
	[20] = &sg20,
	[21] = &sg21,
	[22] = &au22,
	[23] = &au23,
	[24] = &au24,
	[25] = &au25,
	[26] = &nz26,
	[27] = &nz27,
	[28] = &nz28,
	[29] = &nz29,
	[30] = &eu30,
	[31] = &sg31,
	[32] = &tw32,
	[33] = &tw33,
	[34] = &tw34,
	/* JP850MHz Proprietary Operating classes */
	[MORSE_JP850_1MHZ_OP_CLASS] = &jp195,
	[MORSE_JP850_2MHZ_OP_CLASS] = &jp196,
};

static const struct ah_class **s1g_op_classes = s1g_op_classes_revmf;
unsigned int S1G_OP_CLASSES_LEN = ARRAY_SIZE(s1g_op_classes_revmf);

/* countries with multiple channelization */
static const char * const mors_multi_channelization_countries[] = {
	"AU",
};

static const char * const mors_revmf_only_channelization_countries[] = {
	"CO",
	"CL",
	"AR",
	"EC",
	"SV",
	"HT",
	"UY",
};

static const char * const mors_au_channelization_countries[] = {
	"AU",
	"CO",
	"CL",
	"AR",
	"EC",
	"SV",
	"HT",
	"UY",
};

static bool morse_cc_in_list(const char *alpha, const char * const list[], size_t len)
{
	size_t i;

	if (!alpha)
		return false;

	for (i = 0; i < len; i++) {
		if (strncmp(alpha, list[i], COUNTRY_CODE_LEN) == 0)
			return true;
	}
	return false;
}

bool morse_is_multi_channelization_country(const char *alpha)
{
	return morse_cc_in_list(alpha, mors_multi_channelization_countries,
				 ARRAY_SIZE(mors_multi_channelization_countries));
}

bool morse_is_revmf_channelization_country(const char *alpha)
{
	return morse_cc_in_list(alpha, mors_revmf_only_channelization_countries,
				 ARRAY_SIZE(mors_revmf_only_channelization_countries));
}

/* Returns true if the country is one of those sharing the AU-style HT channelization. */
bool morse_cc_uses_au_channelization(const char *alpha)
{
	return morse_cc_in_list(alpha, mors_au_channelization_countries,
				 ARRAY_SIZE(mors_au_channelization_countries));
}


void morse_set_channelization_scheme(char *country, u32 channelization_scheme)
{
	wpa_printf(MSG_INFO, "%s: scheme=%u\n", __func__, channelization_scheme);
	channelization_scheme_in_use = channelization_scheme;
	if (channelization_scheme == CHANNELIZATION_SCHEME_IEEE80211_2020) {
		s1g_op_classes = s1g_op_classes_2020;
		S1G_OP_CLASSES_LEN = ARRAY_SIZE(s1g_op_classes_2020);
	} else if (channelization_scheme == CHANNELIZATION_SCHEME_IEEE80211_2024) {
		s1g_op_classes = s1g_op_classes_2024;
		S1G_OP_CLASSES_LEN = ARRAY_SIZE(s1g_op_classes_2024);
	} else {
		s1g_op_classes = s1g_op_classes_revmf;
		S1G_OP_CLASSES_LEN = ARRAY_SIZE(s1g_op_classes_revmf);
	}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
	morse_set_s1g_ht_chan_pairs(country);
#endif
}

int morse_ap_configure_channelization(char *country, u8 op_class)
{
	u32 channelization_scheme = CHANNELIZATION_SCHEME_DEFAULT;

	if (morse_is_multi_channelization_country(country)) {
		if (strncmp(country, "AU", COUNTRY_CODE_LEN) == 0) {
			if (op_class >= 68 && op_class <= 71) {
				channelization_scheme = CHANNELIZATION_SCHEME_IEEE80211_2020;
			} else if (op_class >= 48 && op_class <= 53) {
				channelization_scheme = CHANNELIZATION_SCHEME_IEEE80211_REVMF;
			} else {
				wpa_printf(MSG_ERROR, "%s: invalid op_class=%u for country %c%c\n",
					__func__, op_class, country[0], country[1]);
				return -1;
			}
		}
	} else if (morse_is_revmf_channelization_country(country)) {
		channelization_scheme = CHANNELIZATION_SCHEME_IEEE80211_REVMF;
	}

	wpa_printf(MSG_INFO, "%s: channelization scheme %u country %c%c\n", __func__,
			   channelization_scheme, country[0], country[1]);

	morse_set_channelization_scheme(country, channelization_scheme);
	return 0;
}

#ifdef CONFIG_IEEE80211AH
int morse_sta_configure_channelization(struct wpa_supplicant *wpa_s, char *country)
{
	u32 driver_channelization_scheme = CHANNELIZATION_SCHEME_DEFAULT;

#ifdef CONFIG_DRIVER_NL80211_MORSE
	if (!wpa_s->driver->param_get_set) {
		wpa_printf(MSG_ERROR,
			     "Driver interface not defined for param_get_set");
		return -1;
	}

	if (wpa_s->driver->param_get_set(wpa_s->drv_priv,
					MORSE_CMD_PARAM_ID_CHANNELIZATION,
					MORSE_CMD_PARAM_ACTION_GET, 0,
					&driver_channelization_scheme) &&
	    morse_is_multi_channelization_country(country)) {
		wpa_printf(MSG_ERROR, "Failed to get channelization scheme for %c%c",
				country[0], country[1]);
		return -1;
	}
#endif /* CONFIG_DRIVER_NL80211_MORSE */

	if (morse_is_revmf_channelization_country(country) &&
	    driver_channelization_scheme != CHANNELIZATION_SCHEME_IEEE80211_REVMF) {
		wpa_printf(MSG_ERROR, "%s: %c%c is only supported with REVmf channelization\n",
					__func__, country[0], country[1]);
		return -1;
	}

	wpa_printf(MSG_INFO, "%s: channelization scheme %u country %c%c\n", __func__,
			driver_channelization_scheme, country[0], country[1]);

	morse_set_channelization_scheme(country, driver_channelization_scheme);
	return 0;
}
#endif /* CONFIG_IEEE80211AH */

/*
 * Classify an operating class number as S1G local, global or invalid.
 * Also returns a mapping for local operating classes (if ch_map NOT NULL).
 */
enum s1g_op_class_type morse_s1g_op_class_valid(u8 s1g_op_class, const struct ah_class **class)
{
	if (class)
		*class = NULL;

	/* local index */
	if (s1g_op_class < S1G_OP_CLASSES_LEN) {
		const struct ah_class *ah_class = s1g_op_classes[s1g_op_class];

		if (ah_class && ah_class->s1g_op_class == s1g_op_class) {
			if (class)
				*class = ah_class;
			return OP_CLASS_S1G_LOCAL;
		}
	}

	if (((s1g_op_class >= 48) && (s1g_op_class <= 77)) ||
	    ((s1g_op_class >= MORSE_JP850_1MHZ_OP_CLASS) &&
	     (s1g_op_class <= MORSE_JP850_2MHZ_OP_CLASS)))
		return OP_CLASS_S1G_GLOBAL;

	return OP_CLASS_INVALID;
}

/**
 * morse_s1g_op_class_has_cc - Check if an S1G class is allowed for a country code
 *
 * @class: S1G class structure
 * @cc:    country code
 *
 * Returns: true if the country code is supported
 */
static bool morse_s1g_op_class_has_cc(const struct ah_class *class, const char *cc)
{
	unsigned int i = 0;

	while (i < ARRAY_SIZE(class->cc_list) && class->cc_list[i][0]) {
		if (cc[0] == class->cc_list[i][0] && cc[1] == class->cc_list[i][1])
			return true;
		i++;
	}

	return false;
}

u64 morse_s1g_op_class_chans_for_cc(const struct ah_class *class, const char *cc)
{
	const struct ah_class_cc_chan_subset *subset;
	unsigned int i;

	if (!class)
		return 0;

	subset = &class->cc_chan_subset;
	if (cc) {
		for (i = 0; i < ARRAY_SIZE(subset->cc_list) && subset->cc_list[i][0]; i++) {
			if (cc[0] == subset->cc_list[i][0] && cc[1] == subset->cc_list[i][1])
				return subset->chans;
		}
	}

	return class->chans;
}

bool morse_s1g_op_class_requires_morse_vendor_ie(u8 op_class)
{
	return op_class == MORSE_JP850_1MHZ_OP_CLASS || op_class == MORSE_JP850_2MHZ_OP_CLASS;
}

bool morse_s1g_op_class_has_channel(const struct ah_class *class, const char *cc, int s1g_chan)
{
	unsigned int i;

	if (!class || s1g_chan < S1G_CHAN_MIN || s1g_chan > S1G_CHAN_MAX)
		return false;

	if (s1g_chan < (int)NUMBER_OF_BITS(class->chans))
		return !!(morse_s1g_op_class_chans_for_cc(class, cc) &
			  S1G_CHAN_ENABLED_FLAG(s1g_chan));

	for (i = 0; i < class->extra_chans_len; i++) {
		if (class->extra_chans[i] == s1g_chan)
			return true;
	}

	return false;
}

static const struct ah_class *morse_s1g_op_class_global_search(u8 op_class, char *cc)
{
	unsigned int i;

	for (i = 0; i < S1G_OP_CLASSES_LEN; i++) {
		const struct ah_class *class = s1g_op_classes[i];

		if (class) {
			if (class->global_op_class == op_class) {
				if (cc) {
					if (morse_s1g_op_class_has_cc(class, cc))
						return class;
				} else {
					return class;
				}
			}
		}
	}
	return NULL;
}

/**
 * @brief Get the s1g class corresponding to a global op class, country code and s1g channel.

 * @note Some regions have multiple s1g classes per global class which causes
 *	ambiguity - this function can be used to get around that.
 *
 * @global_op_class: global operating class
 * @cc:              country code
 * @s1g_chan:        S1G channel index
 *
 * Returns: an S1G class structure, or NULL if not found
 */
static const struct ah_class *morse_s1g_op_class_global_search_validate_chan(int global_op_class,
									     char *cc,
									     int s1g_chan)
{
	unsigned int i;

	if (cc == NULL)
		return NULL;

	for (i = 0; i < S1G_OP_CLASSES_LEN; i++) {
		const struct ah_class *class = s1g_op_classes[i];

		if (class) {
			if (class->global_op_class == global_op_class) {
				if (morse_s1g_op_class_has_cc(class, cc) &&
				    morse_s1g_op_class_has_channel(class, cc, s1g_chan))
					return class;
			}
		}
	}
	return NULL;
}

static const struct ah_class *morse_s1g_op_class_global_search_cc(u8 op_class, char *cc)
{
	if (cc == NULL)
		return NULL;

	return morse_s1g_op_class_global_search(op_class, cc);
}

/* Check if a channel is valid for a class.
 * Returns the channel if valid, 0 if not.
 */
static int morse_s1g_op_class_channel_valid(
		const struct ah_class *class, int s1g_chan, bool report_error)
{
	int ret;

	if (!class) {
		wpa_printf(MSG_ERROR, "No S1G class found");
		return MORSE_INVALID_CHANNEL;
	}

	if (s1g_chan < S1G_CHAN_MIN || s1g_chan > S1G_CHAN_MAX) {
		wpa_printf(MSG_ERROR,
				"S1G channel %d not in valid range (min:%ld, max:%ld)",
				s1g_chan, S1G_CHAN_MIN, S1G_CHAN_MAX);
		return MORSE_INVALID_CHANNEL;
	}

	ret = morse_s1g_op_class_has_channel(class, NULL, s1g_chan) ?
		s1g_chan : MORSE_INVALID_CHANNEL;
	if (ret == MORSE_INVALID_CHANNEL && report_error)
		wpa_printf(MSG_ERROR,
			"Channel %d not found for s1g/global operating class %d/%d",
			s1g_chan, class->s1g_op_class, class->global_op_class);

	return ret;
}

int morse_cc_get_sec_channel_offset(int sec_chan_offset, char *cc, int s1g_chan)
{
	const int *offsets;

	offsets = s1g_pri_1mhz_offset_default;

	/* Only the 920MHz channels need the JP offsets */
	if (cc && strncmp(cc, "JP", COUNTRY_CODE_LEN) == 0 &&
	    s1g_chan >= S1G_CHAN_MIN && s1g_chan < MORSE_JP850_CHAN_MIN)
		offsets = s1g_pri_1mhz_offset_jp;

	if (sec_chan_offset == HT_INFO_HT_PARAM_SECONDARY_CHNL_BELOW)
		return offsets[0];

	if (sec_chan_offset == HT_INFO_HT_PARAM_SECONDARY_CHNL_ABOVE)
		return offsets[1];

	return 0;
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
/* Convert ht channel to s1g channel */
int morse_ht_chan_to_s1g_chan(int ht_chan)
{
	unsigned i;

	if (s1g_ht_chan_pairs == NULL ||
		ht_chan < 0)
		return MORSE_S1G_RETURN_ERROR;

	for (i = S1G_CHAN_MIN; i < S1G_CHAN_COUNT; i++)
		if (s1g_ht_chan_pairs[i].ht_channel == ht_chan)
			return s1g_ht_chan_pairs[i].s1g_channel;

	return MORSE_S1G_RETURN_ERROR;
}

int morse_ht_freq_to_s1g_chan(int ht_freq, char *country)
{
	int ht_chan;
	int offset;

	if (ht_freq < START_FREQ_5GHZ || ht_freq > END_FREQ_5GHZ)
		return MORSE_S1G_RETURN_ERROR;

	ht_chan = HT_FREQ_TO_HT_CHAN(ht_freq);

	if (country && strncmp(country, "JP", COUNTRY_CODE_LEN) == 0)
		offset = morse_ht_chan_offset_jp(ht_chan, 0, true);
	else if (morse_cc_uses_au_channelization(country) &&
		 !morse_dot11_2020_channelization_is_in_use())
		offset = morse_ht_chan_offset_au(ht_chan, 0, true);
	else
		offset = 0;

	ht_chan -= offset;

	return morse_ht_chan_to_s1g_chan(ht_chan);
}

int morse_s1g_chan_to_ht20_prim_chan(int s1g_op_channel, int s1g_prim_channel, char *cc)
{
	int ht_chan;
	int offset;

	ht_chan = morse_s1g_chan_to_ht_chan(s1g_prim_channel);
	if (ht_chan < 0)
		return MORSE_S1G_RETURN_ERROR;

	/* A primary that spans the operating channel's full width has no narrower
	 * position within it left to disambiguate, so no offset is needed.
	 */
	if (s1g_op_channel == s1g_prim_channel)
		return ht_chan;

	if (strncmp(cc, "JP", COUNTRY_CODE_LEN) == 0)
		offset = morse_ht_chan_offset_jp(s1g_op_channel, s1g_prim_channel, 0);
	else if (morse_cc_uses_au_channelization(cc) &&
		 !morse_dot11_2020_channelization_is_in_use())
		offset = morse_ht_chan_offset_au(s1g_op_channel, s1g_prim_channel, false);
	else
		offset = 0;

	if (offset < 0)
		return MORSE_S1G_RETURN_ERROR;

	return ht_chan + offset;
}

int morse_ht_chan_offset_au(int chan, int primary_chan, bool ht)
{
	int ht20mhz_offset = 0;

	if (morse_dot11_2020_channelization_is_in_use())
		return ht20mhz_offset;

	/* Get ht20 channel offset value from ht channel */
	if (ht) {
		if (chan >= 100 && chan <= 112)
			ht20mhz_offset = 48;
		else if (chan >= 149 && chan <= 169 && chan != 155 && chan != 163)
			ht20mhz_offset = 105;
		else if (chan >= 173 && chan <= 177)
			ht20mhz_offset = 57;

		return ht20mhz_offset;
	}

	/* Get ht20 channel offset value from S1G channel, which this map has to have */
	if (s1g_ht_chan_pairs == NULL ||
	    (chan < S1G_CHAN_MIN || chan > S1G_CHAN_MAX) ||
	    s1g_ht_chan_pairs[chan].ht_channel < 0)
		return MORSE_INVALID_CHANNEL;

	/* In the AU regulatory, some channels have duplicate entries
	 * so to get the correct 5g value, the op chan must be considered.
	 */
	if (chan == 43 && primary_chan < 43)
		ht20mhz_offset = 48;

	if (chan == 51)
		ht20mhz_offset = 105;

	if (chan == 55 || chan == 59) {
		if (primary_chan <= 42)
			ht20mhz_offset = 105;
		else
			ht20mhz_offset = 57;
	}

	return ht20mhz_offset;
}

/* Get ht channel offset value for Japan from s1g/ht channel */
int morse_ht_chan_offset_jp(int chan, int primary_chan, int ht)
{
	unsigned int i;
	int ht20mhz_offset = 0;

	/* Get ht20 channel offset value from ht channel */
	if (ht) {
		if (chan == 52 || chan == 56 || chan == 60)
			return MORSE_JP_HT20_NON_OVERLAP_CHAN_OFFSET;
		else
			return ht20mhz_offset;
	}

	/* Get ht20 channel offset value from S1G channel, which this map has to have */
	if (s1g_ht_chan_pairs == NULL ||
	   (chan < S1G_CHAN_MIN ||
	    chan > S1G_CHAN_MAX) ||
	    s1g_ht_chan_pairs[chan].ht_channel < 0)
		return MORSE_INVALID_CHANNEL;

	/* In the JP regulatory, some primary channels have duplicate
	 * entries so to get the correct 5g value, the op chan
	 * must be considered.
	 */
	for (i = 0; i < (int)ARRAY_SIZE(s1g_overlap_chan_jp); i++) {
		if (chan == s1g_overlap_chan_jp[i] &&
		    primary_chan != MORSE_JP_S1G_NON_OVERLAP_CHAN &&
		    morse_s1g_chan_to_bw(primary_chan) == IEEE80211_CHAN_1MHZ) {
			ht20mhz_offset = MORSE_JP_HT20_NON_OVERLAP_CHAN_OFFSET;
			break;
		} else {
			ht20mhz_offset = 0;
		}
	}

	return ht20mhz_offset;
}

/* Convert s1g channel to ht channel */
int morse_s1g_chan_to_ht_chan(int s1g_chan)
{
	if (s1g_ht_chan_pairs == NULL ||
		(s1g_chan < S1G_CHAN_MIN || s1g_chan > S1G_CHAN_MAX))
		return MORSE_S1G_RETURN_ERROR;

	return s1g_ht_chan_pairs[s1g_chan].ht_channel;
}

/* Convert s1g channel to bandwidth */
int morse_s1g_chan_to_bw(int s1g_chan)
{
	if (s1g_ht_chan_pairs == NULL ||
		(s1g_chan < S1G_CHAN_MIN || s1g_chan > S1G_CHAN_MAX))
		return MORSE_S1G_RETURN_ERROR;

	return s1g_ht_chan_pairs[s1g_chan].bw;
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

/*
 * Convert an operating class to a country code.
 * This function is used only for testing.
 * If the operating class has multiple country codes, the first configured country code is returned.
 */
int morse_s1g_op_class_to_country(u8 s1g_op_class, char *cc)
{
	const struct ah_class *class;

	if (!cc)
		return MORSE_S1G_RETURN_ERROR;

	if (morse_s1g_op_class_valid(s1g_op_class, &class) != OP_CLASS_S1G_LOCAL)
		return MORSE_S1G_RETURN_ERROR;

	if (!class)
		return MORSE_S1G_RETURN_ERROR;

	cc[0] = class->cc_list[0][0];
	cc[1] = class->cc_list[0][1];

	return MORSE_SUCCESS;
}

int morse_s1g_country_to_global_op_class(char *cc)
{
	unsigned int i;

	if (!cc)
		return MORSE_S1G_RETURN_ERROR;

	for (i = 0; i < S1G_OP_CLASSES_LEN; i++) {
		const struct ah_class *class = s1g_op_classes[i];

		if (!class)
			continue;

		if (morse_s1g_op_class_has_cc(class, cc))
			return class->global_op_class;
	}

	return MORSE_S1G_RETURN_ERROR;
}

/* Convert an operating class to channel width */
int morse_s1g_op_class_to_ch_width(u8 s1g_op_class)
{
	const struct ah_class *class;

	switch (morse_s1g_op_class_valid(s1g_op_class, &class)) {
		case OP_CLASS_S1G_LOCAL:
			return class->s1g_width;
		case OP_CLASS_S1G_GLOBAL:
			class = morse_s1g_op_class_global_search(s1g_op_class, NULL);
			if (class)
				return class->s1g_width;
			break;
		default:
			break;
	}

	return MORSE_S1G_RETURN_ERROR;
}

/* Convert an operating class and s1g channel to frequency (kHz) */
int morse_s1g_op_class_chan_to_freq(u8 s1g_op_class, int s1g_chan)
{
	const struct ah_class *class;

	if (morse_s1g_op_class_valid(s1g_op_class, &class) != OP_CLASS_S1G_LOCAL)
		return MORSE_S1G_RETURN_ERROR;
	if (!class)
		return MORSE_S1G_RETURN_ERROR;
	if (morse_s1g_op_class_channel_valid(class, s1g_chan, true) == MORSE_INVALID_CHANNEL)
		return MORSE_S1G_RETURN_ERROR;

	return class->s1g_freq_start + (s1g_chan * S1G_CHAN_SEP_KHZ);
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
/* Convert ht channel and s1g operating class to s1g frequency (kHz) */
int morse_s1g_op_class_ht_chan_to_s1g_freq(u8 s1g_op_class, int ht_chan)
{
	int s1g_chan = morse_ht_chan_to_s1g_chan(ht_chan);

	if (s1g_chan == MORSE_S1G_RETURN_ERROR)
		return MORSE_S1G_RETURN_ERROR;

	return morse_s1g_op_class_chan_to_freq(s1g_op_class, s1g_chan);
}

int morse_s1g_op_class_ht_freq_to_s1g_freq(u8 s1g_op_class, int ht_freq)
{
	unsigned int s1g_chan;
	int s1g_freq;
	int ht_chan;

	if (s1g_ht_chan_pairs == NULL ||
			ht_freq < 0)
		return MORSE_S1G_RETURN_ERROR;

	/* for all S1G channels */
	for (s1g_chan = S1G_CHAN_MIN; s1g_chan < S1G_CHAN_COUNT; s1g_chan++) {
		ht_chan = morse_s1g_chan_to_ht_chan(s1g_chan);

		if (ht_chan < 0)
			continue;

		/* check if the frequency for the mapped HT chan matches */
		if (ieee80211_channel_to_frequency(ht_chan, NL80211_BAND_5GHZ) == ht_freq) {
			/* Found a matching S1G channel. Keep searching until it
			 * also resolves for the requested operating class, since
			 * more than one S1G channel can map to the same HT frequency.
			 */
			s1g_freq = morse_s1g_op_class_chan_to_freq(s1g_op_class, s1g_chan);
			if (s1g_freq != MORSE_S1G_RETURN_ERROR)
				return s1g_freq;
		}
	}

	return MORSE_S1G_RETURN_ERROR;
}

/* Convert a country and ht frequency into a s1g frequency (kHz) */
int morse_cc_ht_freq_to_s1g_freq(char *cc, int ht_freq)
{
	unsigned int s1g_chan;
	unsigned int i;
	u8 op_class = 0;
	const struct ah_class *class;
	int ht_chan;

	if (s1g_ht_chan_pairs == NULL)
		return MORSE_S1G_RETURN_ERROR;


	/* for all S1G channels */
	for (s1g_chan = S1G_CHAN_MIN; s1g_chan < S1G_CHAN_COUNT; s1g_chan++) {
		ht_chan = morse_s1g_chan_to_ht_chan(s1g_chan);

		if (ht_chan < 0)
			continue;

		/* check if the frequency for the mapped HT chan matches */
		if (ieee80211_channel_to_frequency(ht_chan, NL80211_BAND_5GHZ) == ht_freq) {
			/* found matching s1g chan */
			break;
		}
	}
	/* no matching s1g chan */
	if (s1g_chan >= S1G_CHAN_COUNT)
		return MORSE_S1G_RETURN_ERROR;

	/* find matching class */
	for (i = 0; i < S1G_OP_CLASSES_LEN; i++) {
		class = s1g_op_classes[i];
		if (!class)
			continue;

		/* check channel valid for class, matching BW, matching country */
		if (morse_s1g_op_class_has_channel(class, cc, s1g_chan) &&
				class->s1g_width == morse_s1g_chan_to_bw(s1g_chan) &&
				morse_s1g_op_class_has_cc(class, cc)) {
			op_class = class->s1g_op_class;
			break;
		}
	}
	if (!op_class)
		return MORSE_S1G_RETURN_ERROR;

	return morse_s1g_op_class_chan_to_freq(op_class, s1g_chan);
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

/* Return the first valid channel from an s1g operating class */
int morse_s1g_op_class_first_chan(u8 s1g_op_class)
{
	int i;
	const struct ah_class *class;

	if (morse_s1g_op_class_valid(s1g_op_class, &class) != OP_CLASS_S1G_LOCAL)
		return MORSE_S1G_RETURN_ERROR;

	if (!class)
		return MORSE_S1G_RETURN_ERROR;

	for (i = S1G_CHAN_MIN; i < S1G_CHAN_COUNT; i++) {
		if (morse_s1g_op_class_has_channel(class, NULL, i))
			return i;
	}

	return MORSE_S1G_RETURN_ERROR;
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
static int morse_ht_chan_ht40(int ht_chan)
{
	if (((ht_chan + 2) % 8 == 0)
			&& (IN_LOWER_HT40_RANGE(ht_chan)
				|| IN_MIDDLE_HT40_RANGE(ht_chan))) {
		return ht_chan;
	}
	if (((ht_chan + 1) % 8 == 0)
			&& IN_HIGHER_HT40_RANGE(ht_chan)) {
		return ht_chan;
	}
	return MORSE_SUCCESS;
}

static int morse_ht_chan_vht80(int ht_chan)
{
	unsigned i;

	for (i = 0; i < num_vht80_chans; i++) {
		if (ht_chan == vht80_chans[i])
			return ht_chan;
	}
	return MORSE_SUCCESS;
}

static int morse_ht_chan_vht160(int ht_chan)
{
	unsigned i;

	for (i = 0; i < num_vht160_chans; i++) {
		if (ht_chan == vht160_chans[i])
			return ht_chan;
	}
	return MORSE_SUCCESS;
}

/* Returns the center channel, taking into account VHT channel offsets */
int morse_ht_chan_to_ht_chan_center(struct hostapd_config *conf, int ht_chan)
{
	int ht_center_chan = 0;

	if (conf->ieee80211ac) {
		switch (conf->vht_oper_chwidth) {
		case CHANWIDTH_USE_HT:
			break;
		case CHANWIDTH_80MHZ:
			if (morse_ht_chan_vht80(ht_chan))
				return ht_chan;
			ht_center_chan = ht_chan -
					vht_80_pri_1mhz_offset[conf->s1g_prim_1mhz_chan_index];
			if (morse_ht_chan_vht80(ht_center_chan))
				return ht_center_chan;
			return MORSE_S1G_RETURN_ERROR;
		case CHANWIDTH_160MHZ:
			if (morse_ht_chan_vht160(ht_chan))
				return ht_chan;
			ht_center_chan = ht_chan -
					vht_160_pri_1mhz_offset[conf->s1g_prim_1mhz_chan_index];
			if (morse_ht_chan_vht160(ht_center_chan))
				return ht_center_chan;
			return MORSE_S1G_RETURN_ERROR;
		default:
			break;
		}
	}

	/* HT40 */
	if (conf->secondary_channel) {
		ht_center_chan = ht_chan - ht_40_pri_1mhz_offset[conf->s1g_prim_1mhz_chan_index];
		if (morse_ht_chan_ht40(ht_center_chan))
			return ht_center_chan;
	}

	return ht_chan;
}

/* Returns the ht channel, taking into account VHT channel offsets */
int morse_ht_center_chan_to_ht_chan(struct hostapd_config *conf, int ht_chan)
{
	if (conf->ieee80211ac) {
		switch (conf->vht_oper_chwidth) {
		case CHANWIDTH_USE_HT:
			break;
		case CHANWIDTH_80MHZ:
			if (morse_ht_chan_vht80(ht_chan))
				return ht_chan +
					vht_80_pri_1mhz_offset[conf->s1g_prim_1mhz_chan_index];
			break;
		case CHANWIDTH_160MHZ:
			if (morse_ht_chan_vht160(ht_chan))
				return ht_chan +
					vht_160_pri_1mhz_offset[conf->s1g_prim_1mhz_chan_index];
			break;
		default:
			break;
		}
	}

	/* HT40 */
	if (conf->secondary_channel) {
		if (morse_ht_chan_ht40(ht_chan))
			return ht_chan + ht_40_pri_1mhz_offset[conf->s1g_prim_1mhz_chan_index];
	}

	return ht_chan;
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

int morse_cc_get_primary_s1g_channel(int op_bw_mhz, int pr_bw_mhz,
					int s1g_op_chan, int pr_1mhz_chan_idx, char *cc)
{
	if (strncmp(cc, "JP", COUNTRY_CODE_LEN) == 0)
		return morse_calculate_primary_s1g_channel_jp(op_bw_mhz, pr_bw_mhz,
							s1g_op_chan, pr_1mhz_chan_idx);
	else if (morse_cc_uses_au_channelization(cc) &&
		 !morse_dot11_2020_channelization_is_in_use())
		return morse_calculate_primary_s1g_channel_au(op_bw_mhz, pr_bw_mhz,
							s1g_op_chan, pr_1mhz_chan_idx);
	else
		return morse_calculate_primary_s1g_channel(op_bw_mhz, pr_bw_mhz,
							s1g_op_chan, pr_1mhz_chan_idx);
}

int morse_calculate_primary_s1g_channel_jp(int op_bw_mhz, int pr_bw_mhz, int s1g_op_chan,
						int pr_1mhz_chan_idx)
{
	int offset;

	switch (op_bw_mhz) {
	case 1:
		return s1g_op_chan;
	case 2:
		/* JP850 is contiguous, unlike the 920MHz channels */
		if (s1g_op_chan == MORSE_JP850_2MHZ_CHAN) {
			if (pr_bw_mhz == 1)
				return s1g_op_chan + (pr_1mhz_chan_idx ? 1 : -1);
			if (pr_bw_mhz == 2)
				return s1g_op_chan;
			return -EINVAL;
		}
		if (pr_bw_mhz == 1) {
			offset = pr_1mhz_chan_idx ? 13 : 11;
			return (s1g_op_chan + offset);
		} else {
			return s1g_op_chan;
		}
	case 4:
		if (pr_bw_mhz == 1) {
			offset = pr_1mhz_chan_idx == 0 ? 23 :
				pr_1mhz_chan_idx == 1 ? 21 :
				pr_1mhz_chan_idx == 2 ? 19 :
				pr_1mhz_chan_idx == 3 ? 17 : -1;
		} else {
			offset = ((pr_1mhz_chan_idx == 0) || (pr_1mhz_chan_idx == 1)) ? 34 :
				((pr_1mhz_chan_idx == 2) || (pr_1mhz_chan_idx == 3)) ? 30 : -1;
		}
		return (offset > 0) ? (s1g_op_chan - offset) : -EINVAL;
	default:
		return -ENOENT;
	}
}

/* Get primary s1g channel */
int morse_calculate_primary_s1g_channel(int op_bw_mhz, int pr_bw_mhz, int s1g_op_chan,
					int pr_1mhz_chan_idx)
{
	int chan_loc = (pr_1mhz_chan_idx % 2);

	switch (op_bw_mhz) {
	case 1:
		return s1g_op_chan;
	case 2:
		if (pr_bw_mhz == 1)
			return s1g_op_chan + ((chan_loc == 0) ? -1 : 1);
		else
			return s1g_op_chan;
	case 4:
		if (pr_bw_mhz == 1)
			return ((2 * pr_1mhz_chan_idx) - 3) + s1g_op_chan;
		else
			return ((pr_1mhz_chan_idx / 2) * 4) - 2 + s1g_op_chan;
	case 8:
		if (pr_bw_mhz == 1)
			return ((2 * pr_1mhz_chan_idx) - 7) + s1g_op_chan;
		else
			return ((pr_1mhz_chan_idx / 2) * 4) - 6 + s1g_op_chan;
	}

	return MORSE_S1G_RETURN_ERROR;
}

int morse_calculate_primary_s1g_channel_au(int op_bw_mhz, int pr_bw_mhz, int s1g_op_chan,
					int pr_1mhz_chan_idx)
{
	/* Proposed AU channels 51, 55 and 59 require a different calculation */
	if (s1g_op_chan <= 50 || morse_dot11_2020_channelization_is_in_use()) {
		return morse_calculate_primary_s1g_channel(op_bw_mhz, pr_bw_mhz, s1g_op_chan,
				pr_1mhz_chan_idx);
	} else {
		switch (op_bw_mhz) {
		case 4:
			if (pr_bw_mhz == 1)
				return ((2 * pr_1mhz_chan_idx) - 19) + s1g_op_chan;
			else
				return ((pr_1mhz_chan_idx / 2) * 4) - 18 + s1g_op_chan;
		case 8:
			if (pr_bw_mhz == 1)
				return ((2 * pr_1mhz_chan_idx) - 23) + s1g_op_chan;
			else
				return ((pr_1mhz_chan_idx / 2) * 4) - 22 + s1g_op_chan;
		}
	}
	return MORSE_S1G_RETURN_ERROR;
}

/* Derive operating class struct for the country based on bandwidth and channel */
const struct ah_class *morse_s1g_ch_to_op_class(u8 s1g_bw, char *cc, int s1g_chan,
				bool report_error)
{
	unsigned int i;

	for (i = 0; i < S1G_OP_CLASSES_LEN; i++) {
		const struct ah_class *class = s1g_op_classes[i];

		if (class && class->s1g_width == s1g_bw) {
			if (!cc)
				return class;
			if (morse_s1g_op_class_has_cc(class, cc)) {
				if (morse_s1g_op_class_channel_valid(class,
							s1g_chan, report_error) == s1g_chan &&
				    morse_s1g_op_class_has_channel(class, cc, s1g_chan))
					return class;
			}
		}
	}

	return NULL;
}

/**
 * Check if the primary 1MHz channel index is in correct range for a particular frequency.
 *
 * @param s1g_bw		The S1G bandwidth
 * @param s1g_1mhz_prim_index	Primary 1MHz channel index (0-7 for 8MHz BW, 0-3 for 4MHz,
 *				0-1 for 2MHz, and 0 for 1MHz)
 *
 * @returns true if the s1g_1mhz_prim_index value provided is correct else false
 */
static bool morse_check_valid_s1g_prim_1Mhz_chan_index(u8 s1g_bw, u8 s1g_1mhz_prim_index)
{
	bool valid_s1g_prim_index = (s1g_1mhz_prim_index <= (s1g_bw -1));

	if (!valid_s1g_prim_index) {
		wpa_printf(MSG_ERROR, "S1G Primary 1MHz index %d invalid for operating BW %d",
			   s1g_1mhz_prim_index, s1g_bw);
	}
	return valid_s1g_prim_index;
}

static const char *cc_mismatch_msg = "country code %c%c mismatch against S1G operating class %d";

/*
 * Verify operating class and country code (no channel).
 * Returns S1G local operating class if valid combination, negative if invalid.
 */
int morse_s1g_verify_op_class_country(u8 s1g_op_class, char *cc, u8 s1g_1mhz_prim_index)
{
	const struct ah_class *class;

	/* check if operating class is global or local */
	switch (morse_s1g_op_class_valid(s1g_op_class, &class)) {
		/* global */
		case OP_CLASS_S1G_GLOBAL:
			/* search for matching op class matching global and country code */
			class = morse_s1g_op_class_global_search_cc(s1g_op_class, cc);

			if (class &&
				(morse_check_valid_s1g_prim_1Mhz_chan_index(
						class->s1g_width, s1g_1mhz_prim_index))) {
				/* valid */
				return class->s1g_op_class;
			}
			break;
		case OP_CLASS_S1G_LOCAL:
			/* check country code matches */
			if (cc && class) {
				/* if country code doesn't match */
				if (!morse_s1g_op_class_has_cc(class, cc)) {
					/* and there is some value set */
					if (cc[0] != 0) {
						wpa_printf(MSG_ERROR, cc_mismatch_msg,
							cc[0], cc[1], s1g_op_class);
						return MORSE_S1G_RETURN_ERROR;
					}
				}
			}

			if (class && morse_check_valid_s1g_prim_1Mhz_chan_index(class->s1g_width,
									s1g_1mhz_prim_index))
				return class->s1g_op_class;
			break;
		/* invalid */
		default:
			break;
	}
	return MORSE_S1G_RETURN_ERROR;
}

/*
 * Verify operating class, country code and channel.
 * Returns S1G local operating class if valid combination, negative if invalid.
 */
int morse_s1g_verify_op_class_country_channel(u8 s1g_op_class, char *cc, int s1g_chan,
						u8 s1g_1mhz_prim_index)
{
	const struct ah_class *class;

	/* check if operating class is global or local */
	switch (morse_s1g_op_class_valid(s1g_op_class, &class)) {
	/* global */
	case OP_CLASS_S1G_GLOBAL:
		/* search for matching op class - some channels share a global
		 * op class but have different s1g operating classes
		 */
		class = morse_s1g_op_class_global_search_validate_chan(s1g_op_class, cc, s1g_chan);

		if (class) {
			/* lookup channel */
			if (morse_s1g_op_class_channel_valid(class, s1g_chan, true) !=
								MORSE_INVALID_CHANNEL &&
					morse_check_valid_s1g_prim_1Mhz_chan_index(class->s1g_width,
									s1g_1mhz_prim_index))
				return class->s1g_op_class;
		}
		break;
	case OP_CLASS_S1G_LOCAL:
		/* check country code matches */
		if (cc && class) {
			/* if country code doesn't match */
			if (!morse_s1g_op_class_has_cc(class, cc)) {
				/* and there is some value set */
				if (cc[0] != 0) {
					wpa_printf(MSG_ERROR, cc_mismatch_msg,
							cc[0], cc[1], s1g_op_class);
					return MORSE_S1G_RETURN_ERROR;
				}
			}
		}

		/* look up channel (honouring any per-country channel restriction) */
		if (morse_s1g_op_class_channel_valid(class, s1g_chan, true) !=
							MORSE_INVALID_CHANNEL &&
			(!cc || morse_s1g_op_class_has_channel(class, cc, s1g_chan)) &&
			morse_check_valid_s1g_prim_1Mhz_chan_index(class->s1g_width,
							s1g_1mhz_prim_index))
			return class->s1g_op_class;
		break;
	/* invalid */
	default:
		wpa_printf(MSG_ERROR,
				"Unknown S1G operating class %d", s1g_op_class);
		break;
	}

	return MORSE_S1G_RETURN_ERROR;
}

int morse_s1g_get_start_freq_for_country(char *cc, int freq, int bw)
{
	int start_freq = 0;
	unsigned int region;

	for (region = 0; region < sizeof(ah_country) / sizeof(char *); region++) {
		if (strncmp(ah_country[region], cc, COUNTRY_CODE_LEN) == 0) {
			switch (region) {
			case MORSE_AU:
			case MORSE_AR:
			case MORSE_CL:
			case MORSE_CO:
			case MORSE_EC:
			case MORSE_SV:
			case MORSE_HT:
			case MORSE_UY:
				/* Handle proposed AU channels */
				if (!morse_dot11_2020_channelization_is_in_use() &&
					((bw == IEEE80211_CHAN_8MHZ && freq == 921500) ||
					 (bw == IEEE80211_CHAN_4MHZ &&
					  (freq == 919500 || freq == 923500))))
					start_freq = 894000;
				else
					start_freq = 902000;
				break;
			case MORSE_BR:
			case MORSE_CA:
			case MORSE_NZ:
			case MORSE_US:
			case MORSE_MX:
			case MORSE_BS:
			case MORSE_BB:
			case MORSE_BZ:
			case MORSE_CR:
			case MORSE_GY:
			case MORSE_HN:
			case MORSE_JM:
			case MORSE_NI:
			case MORSE_PA:
				start_freq = 902000;
				break;
			case MORSE_EU:
			case MORSE_GB:
			case MORSE_AL:
			case MORSE_AT:
			case MORSE_BE:
			case MORSE_BA:
			case MORSE_BG:
			case MORSE_HR:
			case MORSE_CY:
			case MORSE_CZ:
			case MORSE_DK:
			case MORSE_EE:
			case MORSE_FI:
			case MORSE_FR:
			case MORSE_DE:
			case MORSE_GR:
			case MORSE_HU:
			case MORSE_IS:
			case MORSE_IE:
			case MORSE_IT:
			case MORSE_LV:
			case MORSE_LI:
			case MORSE_LT:
			case MORSE_LU:
			case MORSE_MT:
			case MORSE_MD:
			case MORSE_NL:
			case MORSE_MK:
			case MORSE_NO:
			case MORSE_PL:
			case MORSE_PT:
			case MORSE_RO:
			case MORSE_SK:
			case MORSE_SI:
			case MORSE_ES:
			case MORSE_SE:
			case MORSE_CH:
			case MORSE_TR:
			case MORSE_AD:
			case MORSE_GF:
			case MORSE_GE:
			case MORSE_KE:
			case MORSE_MC:
			case MORSE_ME:
			case MORSE_SM:
			case MORSE_RS:
			case MORSE_UG:
			case MORSE_UA:
			case MORSE_VA:
				if (freq > 901400)
					start_freq = 901400;
				else
					start_freq = 863000;
				break;
			case MORSE_IN:
				start_freq = 863000;
				break;
			case MORSE_JP:
				if (freq >= MORSE_JP850_CHAN_FREQ_MIN_KHZ &&
				    freq <= MORSE_JP850_CHAN_FREQ_MAX_KHZ) {
					if ((freq == MORSE_JP850_2MHZ_CHAN_FREQ_KHZ &&
					     bw == IEEE80211_CHAN_2MHZ) ||
					    (freq != MORSE_JP850_2MHZ_CHAN_FREQ_KHZ &&
					     bw == IEEE80211_CHAN_1MHZ))
						start_freq = MORSE_JP850_START_FREQ_KHZ;
				} else if ((freq % 1000) == 500) {
					/* We are on a 500kHz centre */
					if (bw < 4)
						start_freq = 922500;
					else
						start_freq = 906500;
				} else {
					start_freq = 916500;
				}
				break;
			case MORSE_KR:
				start_freq = 917000;
				break;
			case MORSE_SG:
				start_freq = 902000;
				break;
			case MORSE_TW:
				start_freq = 840000;
				break;
			case REGION_UNSET:
			default:
				break;
			}
		}
	}

	return start_freq;
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
int morse_s1g_get_primary_channel(struct hostapd_config *conf, int bw)
{
	int ht_center_chan = morse_ht_chan_to_ht_chan_center(conf, conf->channel);
	int s1g_op_chan = morse_ht_chan_to_s1g_chan(ht_center_chan);
	int op_bw = morse_s1g_chan_to_bw(s1g_op_chan);

	/* Can only retrieve the 1Mhz or 2MHz primary channel variant */
	if (bw < 1 || bw > 2)
		return MORSE_INVALID_CHANNEL;

	if (conf->s1g_prim_1mhz_chan_index >= op_bw)
		return MORSE_INVALID_CHANNEL;

	return morse_cc_get_primary_s1g_channel(op_bw,
						bw,
						s1g_op_chan,
						conf->s1g_prim_1mhz_chan_index,
						conf->op_country);
}

/* Validate ht centre channel with index and returns corresponding ht channel */
int morse_validate_ht_channel_with_idx(u8 s1g_op_class, int ht_center_channel,
				int *oper_chwidth, int s1g_prim_1mhz_chan_index,
				struct hostapd_config *conf)
{
	int errors = 0;

	/* Update the operating class to S1G regional specific */
	conf->s1g_op_class = s1g_op_class;

	/* Update primary channel index to common configuration*/
	conf->s1g_prim_1mhz_chan_index = s1g_prim_1mhz_chan_index;

	/* Enable 80211n mode */
	conf->ieee80211n = 1;

	/* Enable 80211ac mode (to allow VHT capabilties mapped to S1G). */
	conf->ieee80211ac = 1;

	*oper_chwidth = morse_s1g_op_class_to_ch_width(conf->s1g_op_class);
	if (*oper_chwidth < 0)
		return MORSE_S1G_RETURN_ERROR;

	if (*oper_chwidth != 1)
		conf->secondary_channel = (conf->s1g_prim_1mhz_chan_index % 2 ? -1 : 1);

	switch (*oper_chwidth) {
	case IEEE80211_CHAN_1MHZ:
		conf->s1g_prim_chwidth = S1G_PRIM_CHWIDTH_1;
		conf->vht_oper_chwidth = 0;
		break;
	case IEEE80211_CHAN_2MHZ:
		conf->s1g_prim_chwidth = S1G_PRIM_CHWIDTH_1;
		conf->ht_capab |= HT_CAP_INFO_SUPP_CHANNEL_WIDTH_SET;
		conf->vht_oper_chwidth = 0;
		break;
	case IEEE80211_CHAN_4MHZ:
		conf->s1g_prim_chwidth = S1G_PRIM_CHWIDTH_2;
		conf->ht_capab |= HT_CAP_INFO_SUPP_CHANNEL_WIDTH_SET;
		/* Based on the WLAN channel allocation, the HT control
		 * channel is offset by 6 from the VHT80 channel index
		 */
		conf->vht_oper_chwidth = 1;
		conf->vht_oper_centr_freq_seg0_idx = ht_center_channel;
		if (conf->s1g_capab & S1G_CAP0_SGI_4MHZ)
			conf->vht_capab |= VHT_CAP_SHORT_GI_80;
		break;
	case IEEE80211_CHAN_8MHZ:
		conf->s1g_prim_chwidth = S1G_PRIM_CHWIDTH_2;
		conf->ht_capab |= HT_CAP_INFO_SUPP_CHANNEL_WIDTH_SET;
		/* valid 8MHz channel - map to 160MHz */
		wpa_printf(MSG_INFO,
			"Automatically configuring VHT due to 160MHz channel selection");
		conf->vht_oper_chwidth = 2;
		/* Based on the WLAN channel allocation, the HT control
		 * channel is offset by 14 from the VHT160 channel index
		 */
		conf->vht_oper_centr_freq_seg0_idx = ht_center_channel;
		if (conf->s1g_capab & S1G_CAP0_SGI_8MHZ)
			conf->vht_capab |= VHT_CAP_SHORT_GI_80 | VHT_CAP_SHORT_GI_160;
		break;
	default:
		errors++;
		break;
	}

	if (errors)
		return MORSE_S1G_RETURN_ERROR;

	return morse_ht_center_chan_to_ht_chan(conf, ht_center_channel);
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

/* Convert s1g frequency to s1g channel */
static int morse_s1g_freq_to_s1g_channel(int s1g_frequency, int s1g_start_frequency,
					const struct ah_class *class)
{
	int channel;

	channel = (s1g_frequency - s1g_start_frequency) / S1G_CHAN_SEP_KHZ;

	return morse_s1g_op_class_channel_valid(class, channel, false);
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
/* Convert s1g frequency to ht frequency */
int morse_s1g_freq_to_ht_freq(int s1g_frequency, const struct ah_class *class, bool report_error)
{
	int s1g_channel, ht_channel;
	int s1g_start_frequency = class->s1g_freq_start;

	/* Get S1G channel from S1G frequency */
	s1g_channel = morse_s1g_freq_to_s1g_channel(s1g_frequency, s1g_start_frequency, class);
	if (s1g_channel < 0) {
		if (report_error)
			wpa_printf(MSG_ERROR, "Failed s1g freq to s1g channel conversion");
		return MORSE_INVALID_CHANNEL;
	}

	/* Convert S1G channel to ht channel */
	ht_channel = morse_s1g_chan_to_ht_chan(s1g_channel);
	if (ht_channel < 0) {
		if (report_error)
			wpa_printf(MSG_ERROR, "Failed s1g channel to ht channel conversion");
		return MORSE_INVALID_CHANNEL;
	}

	/* Get HT frequency */
	return ieee80211_channel_to_frequency(ht_channel, NL80211_BAND_5GHZ);
}

/* Get the HT frequency for an S1G frequency and country code */
int morse_s1g_freq_and_cc_to_ht_freq(int s1g_frequency, const char *cc)
{
	unsigned int i;

	for (i = 0; i < S1G_OP_CLASSES_LEN; i++) {
		const struct ah_class *class = s1g_op_classes[i];

		if (class && morse_s1g_op_class_has_cc(class, cc)) {
			int ht_freq;

			ht_freq = morse_s1g_freq_to_ht_freq(s1g_frequency, class, false);
			if (ht_freq > 0)
				return ht_freq;
		}
	}

	return MORSE_S1G_RETURN_ERROR;
}

/**
 * Find the 5G-mapped centre frequency of a primary channel
 *
 * @param s1g_op_bw S1G operating bandwidth (MHz)
 * @param s1g_prim_bw S1G primary bandwidth (MHz)
 * @param s1g_op_chan Operating channel
 * @param s1g_prim_1mhz_chan_index Primary S1G 1MHz channel index
 * @param country Country code
 *
 * @return 5G-mapped centre frequency of primary channel (KHz)
 */
static int morse_s1g_chan_get_primary_chan_freq_ht(int s1g_op_bw, int s1g_prim_bw, int s1g_op_chan,
					    int s1g_prim_1mhz_chan_index, char* country)
{
	int s1g_prim_chan;
	int ht_prim_chan;
	int ht_prim_freq;

	s1g_prim_chan = morse_cc_get_primary_s1g_channel(s1g_op_bw, s1g_prim_bw, s1g_op_chan,
							     s1g_prim_1mhz_chan_index, country);
	if (s1g_prim_chan < 0)
		return MORSE_S1G_RETURN_ERROR;

	ht_prim_chan = morse_s1g_chan_to_ht20_prim_chan(s1g_op_chan, s1g_prim_chan, country);
	if (ht_prim_chan < 0)
		return MORSE_S1G_RETURN_ERROR;

	ht_prim_freq = ieee80211_channel_to_frequency(ht_prim_chan, NL80211_BAND_5GHZ);
	return ht_prim_freq ? ht_prim_freq : MORSE_S1G_RETURN_ERROR;
}

int morse_s1g_oper_ie_get_prim_ht_freq(const struct ieee80211_s1g_operation *s1g_oper)
{
	char cc[COUNTRY_CODE_LEN];
	int ht_prim_chan, ht_prim_freq, prim_bw;

	if (!s1g_oper)
		return MORSE_S1G_RETURN_ERROR;

	if (morse_s1g_op_class_to_country(s1g_oper->s1g_oper_class, cc) != MORSE_SUCCESS)
		return MORSE_S1G_RETURN_ERROR;

	/* When greater than 1MHz, the primary channel communicated in the S1G operation IE
	 * does not require context of the wider channel it's embedded within. Translation from
	 * S1G to HT is performed directly from the channel map. We do not want to apply any
	 * offsets for overlapping regdoms maintained in morse_s1g_chan_to_ht20_prim_chan().
	 *
	 * When the channel is 1MHz, this table alone cannot perform the conversion. This is
	 * especially true of regdoms where channels overlap. Which HT channel we map to is
	 * dependent on the wider context of the operating channel it is within.
	 */
	prim_bw = morse_s1g_chan_to_bw(s1g_oper->s1g_primary_ch);
	if (prim_bw > IEEE80211_CHAN_1MHZ)
		ht_prim_chan = morse_s1g_chan_to_ht_chan(s1g_oper->s1g_primary_ch);
	else
		ht_prim_chan = morse_s1g_chan_to_ht20_prim_chan(s1g_oper->s1g_oper_ch,
								s1g_oper->s1g_primary_ch,
								cc);

	if (ht_prim_chan <= 0)
		return MORSE_S1G_RETURN_ERROR;

	ht_prim_freq = ieee80211_channel_to_frequency(ht_prim_chan, NL80211_BAND_5GHZ);
	return (ht_prim_freq > 0) ? ht_prim_freq : MORSE_S1G_RETURN_ERROR;
}

int morse_s1g_conf_get_prim_ht_freq(struct hostapd_config *conf)
{
	int ht_center_chan, s1g_op_chan, s1g_op_bw, s1g_prim_bw;

	if (!conf)
		return MORSE_S1G_RETURN_ERROR;

	ht_center_chan = morse_ht_chan_to_ht_chan_center(conf, conf->channel);
	s1g_op_chan = morse_ht_chan_to_s1g_chan(ht_center_chan);
	s1g_op_bw = morse_s1g_chan_to_bw(s1g_op_chan);
	if (s1g_op_bw == MORSE_S1G_RETURN_ERROR)
		return MORSE_S1G_RETURN_ERROR;

	s1g_prim_bw = (conf->s1g_prim_chwidth == S1G_PRIM_CHWIDTH_2) ?
		IEEE80211_CHAN_2MHZ : IEEE80211_CHAN_1MHZ;

	return morse_s1g_chan_get_primary_chan_freq_ht(s1g_op_bw, s1g_prim_bw, s1g_op_chan,
						       conf->s1g_prim_1mhz_chan_index,
						       conf->op_country);
}

bool morse_s1g_is_chan_conf_primary_disabled(struct hostapd_config *conf,
					     struct hostapd_hw_modes *mode, int s1g_op_chan)
{
	int ht20_prim_freq;
	int ht20_sec_freq;
	int s1g_op_bw;
	struct hostapd_channel_data *chan;

	/* Primary 1MHz channel index taken from config means that this function is not capable of
	 * validating operating channel with a different bandwidth to the configuration, as the
	 * 1MHz index will be meaningless and potentially invalid.
	 */
	char* country = conf->op_country;
	int s1g_prim_1mhz_chan_index = conf->s1g_prim_1mhz_chan_index;

	s1g_op_bw = morse_s1g_chan_to_bw(s1g_op_chan);
	if (s1g_op_bw == MORSE_S1G_RETURN_ERROR)
		return true;

	/* HT mapping of S1G 1MHz primary channel, not S1G primary channel. This is the HT primary
	 * channel in the 5G mapping
	 */
	ht20_prim_freq = morse_s1g_chan_get_primary_chan_freq_ht(s1g_op_bw, IEEE80211_CHAN_1MHZ,
								 s1g_op_chan,
								 s1g_prim_1mhz_chan_index,
								 country);
	if (ht20_prim_freq == MORSE_S1G_RETURN_ERROR)
		return true;

	chan = hw_mode_get_channel(mode, ht20_prim_freq, 0, NULL);
	if (!chan || (chan->flag & HOSTAPD_CHAN_DISABLED))
		return true;

	/* 2, 4 and 8MHz channels have an HT 20MHz secondary channel, which maps to the S1G 1MHz
	 * secondary channel. Validate it if S1G primary channel width is 2MHz.
	 */
	if (conf->secondary_channel && conf->s1g_prim_chwidth == S1G_PRIM_CHWIDTH_2) {
		ht20_sec_freq = ht20_prim_freq + conf->secondary_channel * 20;
		chan = hw_mode_get_channel(mode, ht20_sec_freq, 0, NULL);
		if (!chan || (chan->flag & HOSTAPD_CHAN_DISABLED))
			return true;
	}
	return false;
}

/* Validate ECSA primary channel with the current primary and operating channels */
int morse_s1g_csa_validate_primary_chan(struct hostapd_iface *iface, int csa_ht20_frequency)
{
	int oper_chwidth;
	int prim_chwidth;
	int current_ht20_frequency;
	int ht_center_chan = morse_ht_chan_to_ht_chan_center(iface->conf, iface->conf->channel);
	int current_s1g_chan_center = morse_ht_chan_to_s1g_chan(ht_center_chan);

	oper_chwidth = morse_s1g_op_class_to_ch_width(iface->conf->s1g_op_class);
	if (oper_chwidth < 0) {
		wpa_printf(MSG_ERROR,
			"%s: error determining S1G operating channel width from operating class (%d)",
			__func__, iface->conf->s1g_op_class);
		return MORSE_S1G_RETURN_ERROR;
	}

	switch (iface->conf->s1g_prim_chwidth) {
	case S1G_PRIM_CHWIDTH_1:
		prim_chwidth = 1;
		break;
	case S1G_PRIM_CHWIDTH_2:
		prim_chwidth = 2;
		break;
	default:
		wpa_printf(MSG_ERROR, "Error found in config, invalid prim_chwidth");
		return MORSE_S1G_RETURN_ERROR;
	}

	if (prim_chwidth > oper_chwidth) {
		wpa_printf(MSG_ERROR, "Invalid primary channel width");
		return MORSE_S1G_RETURN_ERROR;
	}

	current_ht20_frequency = morse_s1g_chan_get_primary_chan_freq_ht(
					oper_chwidth,
					IEEE80211_CHAN_1MHZ,
					current_s1g_chan_center,
					iface->conf->s1g_prim_1mhz_chan_index,
					iface->conf->op_country
				);
	if (current_ht20_frequency == MORSE_S1G_RETURN_ERROR)
		return MORSE_S1G_RETURN_ERROR;

	if (csa_ht20_frequency == current_ht20_frequency) {
		wpa_printf(MSG_ERROR,
			   "ECSA: Switching to same primary 1Mhz channel not allowed (freq: %d)",
			   current_ht20_frequency);
		return MORSE_S1G_RETURN_ERROR;
	}

	return MORSE_SUCCESS;
}

/* Validate ECSA parameters and do necessary conversions */
int morse_s1g_validate_csa_params(struct hostapd_iface *iface,	struct csa_settings *settings)
{
	const struct ah_class *class;
	const struct ah_class *prim_class;
	int s1g_prim_channel_index = -1;
	int s1g_op_channel;
	int s1g_prim_channel;
	int s1g_prim_1MHz_channel;
	int s1g_start_freq;
	int ht20_mapped_channel;

	int s1g_bandwidth = settings->freq_params.bandwidth;
	int s1g_prim_bw = settings->freq_params.prim_bandwidth;
	int s1g_prim_frequency = settings->freq_params.freq;
	int s1g_center_frequency = settings->freq_params.center_freq1;

	if (settings->cs_count < 2) {
		wpa_printf(MSG_ERROR, "cs_count must be >= 2");
		return MORSE_S1G_RETURN_ERROR;
	}

	/* Increase the channel switch count by 1 to match the number of Beacons going out
	 * with ECSA IE. The mac80211 function ieee80211_beacon_get first decrements
	 * the channel switch count and then uses it in beacon. So if the user gives cs_count
	 * of 2, actually it sends only 1 Beacon with ECSA IE.
	 */
	if (settings->cs_count < UINT8_MAX)
		settings->cs_count += 1;

	/* Get the start frequency for regdomain based on operating bandwdith*/
	s1g_start_freq = morse_s1g_get_start_freq_for_country(
				iface->conf->op_country, s1g_center_frequency, s1g_bandwidth);
	s1g_op_channel = (s1g_center_frequency - s1g_start_freq) / S1G_CHAN_SEP_KHZ;

	/* Get the start frequency for regdomain based on primary bandwdith*/
	s1g_start_freq = morse_s1g_get_start_freq_for_country(
				iface->conf->op_country, s1g_prim_frequency, s1g_prim_bw);
	s1g_prim_channel = (s1g_prim_frequency - s1g_start_freq) / S1G_CHAN_SEP_KHZ;

	class = morse_s1g_ch_to_op_class(s1g_bandwidth,
				iface->conf->op_country, s1g_op_channel, true);
	if (!class) {
		wpa_printf(MSG_ERROR, "Failed to derive class from s1g operating bandwidth");
		return MORSE_S1G_RETURN_ERROR;
	}

	prim_class = morse_s1g_ch_to_op_class(s1g_prim_bw,
					iface->conf->op_country, s1g_prim_channel, true);
	if (!prim_class) {
		wpa_printf(MSG_ERROR, "Failed to derive class from s1g primary bandwidth");
		return MORSE_S1G_RETURN_ERROR;
	}

	/* Derive s1g channel index corresponding to s1g primary channel */
	if (s1g_prim_frequency > s1g_center_frequency)
		s1g_prim_channel_index = ((s1g_bandwidth - 1) +
			((s1g_prim_frequency - s1g_center_frequency) / S1G_CHAN_SEP_KHZ)) / 2;
	else if (s1g_prim_frequency < s1g_center_frequency)
		s1g_prim_channel_index = ((s1g_bandwidth - 1) -
			((s1g_center_frequency - s1g_prim_frequency) / S1G_CHAN_SEP_KHZ)) / 2;
	else if (s1g_prim_frequency == s1g_center_frequency &&
			(s1g_bandwidth == 1 || s1g_bandwidth == 2))
		s1g_prim_channel_index = 0;

	if (s1g_prim_channel_index < 0 || s1g_prim_channel_index > (s1g_bandwidth - 1)) {
		wpa_printf(MSG_ERROR,
			"Invalid bandwidth, freq, center_freq1 combination for country %c%c",
			iface->conf->op_country[0], iface->conf->op_country[1]);
		return MORSE_S1G_RETURN_ERROR;
	}

	/* When Operating BW is 1MHz, set sec_channel_offset to 0 */
	if (s1g_bandwidth == IEEE80211_CHAN_1MHZ) {
		settings->freq_params.sec_channel_offset = 0;
	} else if (settings->freq_params.sec_channel_offset != -1 &&
				settings->freq_params.sec_channel_offset != 1) {
		wpa_printf(MSG_ERROR, "Invalid secondary channel offset %d, s1g_prim_bw=%d",
					settings->freq_params.sec_channel_offset, s1g_prim_bw);
		return MORSE_S1G_RETURN_ERROR;
	}

	/* When primary channel bandwidth is 2MHz, the s1g_prim_channel_index points to
	 * lower side of 2MHz primay channel, so, increment primary channel index to point
	 * to upper side (at odd index) if sec_channel_offset is -1.
	 */
	if (settings->freq_params.sec_channel_offset == -1 && s1g_prim_bw == IEEE80211_CHAN_2MHZ)
		s1g_prim_channel_index++;

	/* Enable VHT so that capabilities matched to S1G can be used. If VHT is enabled, HT must
	 * also be enabled.
	 */
	settings->freq_params.vht_enabled = 1;
	settings->freq_params.ht_enabled = 1;

	switch (s1g_bandwidth) {
	case 8:
		settings->freq_params.bandwidth = 160;
		break;
	case 4:
		settings->freq_params.bandwidth = 80;
		break;
	case 2:
		settings->freq_params.bandwidth = 40;
		break;
	case 1:
		settings->freq_params.bandwidth = 20;
		break;
	default:
		settings->freq_params.bandwidth = 20;
		break;
	}

	s1g_prim_1MHz_channel = morse_cc_get_primary_s1g_channel(s1g_bandwidth,
			IEEE80211_CHAN_1MHZ, s1g_op_channel, s1g_prim_channel_index,
			iface->conf->op_country);


	ht20_mapped_channel = morse_s1g_chan_to_ht20_prim_chan(s1g_op_channel,s1g_prim_1MHz_channel,
				iface->conf->op_country);

	settings->freq_params.center_freq1 = morse_s1g_freq_to_ht_freq(s1g_center_frequency, class,
									true);
	settings->freq_params.freq = ieee80211_channel_to_frequency(ht20_mapped_channel,
									NL80211_BAND_5GHZ);

	if (morse_s1g_csa_validate_primary_chan(iface, settings->freq_params.freq)) {
		wpa_printf(MSG_ERROR, "Block CSA as primary 1MHz channel is same as current");
		return MORSE_S1G_RETURN_ERROR;
	}

	settings->s1g_freq_params.s1g_prim_channel_index_1MHz = s1g_prim_channel_index;
	/*
	 * Advertise local op class in ECSA IE also to be consistent with
	 * S1G Operation IE.
	 * TODO - SW-8116: Updating S1G Op IE also to global would require interop
	 * testing with other vendors, which will be done as part of Q2 2023.
	 */
	settings->s1g_freq_params.s1g_global_op_class = class->s1g_op_class;
	settings->s1g_freq_params.s1g_prim_bw = s1g_prim_bw;
	settings->s1g_freq_params.s1g_oper_bw = s1g_bandwidth;
	settings->s1g_freq_params.s1g_oper_freq = s1g_center_frequency;
	settings->s1g_freq_params.s1g_prim_ch_global_op_class = prim_class->global_op_class;

	return MORSE_SUCCESS;
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

/*
 * Remove duplicate entries in a buffer and arrange in ascending order
 * Eg: For "JP" supported operating classes IE buffer fills the global_op_class
 * values 73, 64, 64, 65, 65 corresponding to each S1G_local_op_class.
 * After processing the elements will be arranged as 64, 65, 73
 */
int morse_remove_duplicates_and_sort_buf(struct wpabuf *buf, int buf_offset)
{
	int i, j, k;
	u8 high_value;
	int ie_len = wpabuf_len(buf);
	u8 *ie_buf = (u8 *)wpabuf_head(buf);

	/* Removes duplicate entries from buffer */
	for (i = buf_offset; i < ie_len; i++) {
		for (j = i + 1; j < ie_len; j++) {
			if (memcmp((ie_buf + i), (ie_buf + j), 1) == 0) {
				for (k = j; k < ie_len; k++)
					memcpy((ie_buf + k), (ie_buf + k + 1), 1);
				j--;
				ie_len--;
				buf->used = ie_len;
			}
		}
	}

	/* Sort buffer in ascending order */
	for (i = buf_offset; i < (int)wpabuf_len(buf); ++i) {
		for (j = i + 1; j < (int)wpabuf_len(buf); ++j) {
			if (memcmp((ie_buf + i), (ie_buf + j), 1) > 0) {
				high_value = *(ie_buf + i);
				memcpy((ie_buf + i), (ie_buf + j), 1);
				*(ie_buf + j) = high_value;
			}
		}
	}

	return 0;
}

int morse_insert_supported_op_class(struct wpabuf *buf, char *cc,
				int s1g_ch_width, int s1g_op_chan)
{
	const struct ah_class *class = NULL;
	const struct ah_class *current_class;
	unsigned int i;

	/* Fill current operating class based on oper ie */
	current_class = morse_s1g_ch_to_op_class(s1g_ch_width, cc, s1g_op_chan, false);
	if (!current_class) {
		wpa_printf(MSG_ERROR, "Failed to derive class from s1g op_bw=%d, op_channel=%d\n",
							s1g_ch_width, s1g_op_chan);
		return MORSE_S1G_RETURN_ERROR;
	}

	wpabuf_put_u8(buf, current_class->global_op_class);

	/* Fill list of all supported operating class for the country */
	for (i = 0; i < S1G_OP_CLASSES_LEN; i++ ) {
		if (morse_s1g_op_class_valid(i, &class) >= 0) {
			if (class) {
				if (morse_s1g_op_class_has_cc(class, cc))
					wpabuf_put_u8(buf, class->global_op_class);
			}
		}
	}

	return MORSE_SUCCESS;
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
/*
 * If a frequency is in the S1G band, convert it to an HT frequency
 * for internal processing.
 * The value will be converted back to S1G in the driver, for use by firmware.
 */
int morse_convert_s1g_freq_to_ht_freq(int freq, const char *country)
{
	int ht_freq;

	if (freq < MIN_S1G_FREQ_KHZ || freq > MAX_S1G_FREQ_KHZ)
		return freq;

	wpa_printf(MSG_DEBUG, "Converting s1g freq %d to ht freq", freq);
	if (!country[0]) {
		wpa_printf(MSG_ERROR,
			"Country not configured - cannot convert s1g scan_freq %d",
			freq);
		return freq;
	}

	ht_freq = morse_s1g_freq_and_cc_to_ht_freq(freq, country);
	if (ht_freq <= 0) {
		wpa_printf(MSG_INFO, "Failed to get ht freq for s1g freq %d", freq);
		return freq;
	}

	wpa_printf(MSG_INFO, "Processing s1g freq %d internally as ht freq %d", freq, ht_freq);

	return ht_freq;
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

int morse_s1g_get_first_center_freq_for_country(char *cc)
{
	int freq = 902500;
	unsigned int region;

	for (region = 0; region < sizeof(ah_country)/sizeof(char *); region++) {
		if (strncmp(ah_country[region], cc, COUNTRY_CODE_LEN) == 0) {
			switch (region) {
			case MORSE_AU:
			case MORSE_AR:
			case MORSE_CL:
			case MORSE_CO:
			case MORSE_EC:
			case MORSE_SV:
			case MORSE_HT:
			case MORSE_UY:
				if (!morse_dot11_2020_channelization_is_in_use())
					freq = 916000;
				else
					freq = 915500;
				break;
			case MORSE_NZ:
				freq = 915500;
				break;
			case MORSE_BR:
			case MORSE_CA:
			case MORSE_US:
			case MORSE_MX:
			case MORSE_BS:
			case MORSE_BB:
			case MORSE_BZ:
			case MORSE_CR:
			case MORSE_GY:
			case MORSE_HN:
			case MORSE_JM:
			case MORSE_NI:
			case MORSE_PA:
				freq = 902500;
				break;
			case MORSE_EU:
			case MORSE_GB:
			case MORSE_AL:
			case MORSE_AT:
			case MORSE_BE:
			case MORSE_BA:
			case MORSE_BG:
			case MORSE_HR:
			case MORSE_CY:
			case MORSE_CZ:
			case MORSE_DK:
			case MORSE_EE:
			case MORSE_FI:
			case MORSE_FR:
			case MORSE_DE:
			case MORSE_GR:
			case MORSE_HU:
			case MORSE_IS:
			case MORSE_IE:
			case MORSE_IT:
			case MORSE_LV:
			case MORSE_LI:
			case MORSE_LT:
			case MORSE_LU:
			case MORSE_MT:
			case MORSE_MD:
			case MORSE_NL:
			case MORSE_MK:
			case MORSE_NO:
			case MORSE_PL:
			case MORSE_PT:
			case MORSE_RO:
			case MORSE_SK:
			case MORSE_SI:
			case MORSE_ES:
			case MORSE_SE:
			case MORSE_CH:
			case MORSE_TR:
			case MORSE_AD:
			case MORSE_GF:
			case MORSE_GE:
			case MORSE_KE:
			case MORSE_MC:
			case MORSE_ME:
			case MORSE_SM:
			case MORSE_RS:
			case MORSE_UG:
			case MORSE_UA:
			case MORSE_VA:
				freq = 863500;
				break;
			case MORSE_IN:
				freq = 865500;
				break;
			case MORSE_JP:
				freq = 923000;
				break;
			case MORSE_KR:
				freq = 917500;
				break;
			case MORSE_SG:
				freq = 917500;
				break;
			case MORSE_TW:
				freq = 921000;
				break;
			case REGION_UNSET:
			default:
				break;
			}

			/* Match found. Stop processing. */
			break;
		}
	}

	return freq;
}

#ifdef CONFIG_MORSE_5GHZ_MAPPED
int morse_set_interface(struct hostapd_iface *iface)
{
	const struct ah_class *op_chan_class = NULL;
	const struct ah_class *prim_chan_class = NULL;
	int ret;
	int prim_chwidth;
	int oper_freq;
	int oper_chwidth;
	int ht_center_chan;
	int s1g_chan_center;
	int s1g_prim_chan;
	u32 driver_channelization_scheme = CHANNELIZATION_SCHEME_DEFAULT;
	const struct wpa_driver_ops *ops = iface->bss[0]->driver;

	/* Set channel with morse_cli to convey to the driver parameters that can't be
	 * mapped to 5GHz, namely S1G primary channel width
	 */
	prim_chwidth = iface->conf->s1g_prim_chwidth == S1G_PRIM_CHWIDTH_1 ? 1 : 2;

	ret = morse_s1g_op_class_valid(iface->conf->s1g_op_class, &op_chan_class);
	if (ret == OP_CLASS_INVALID) {
		wpa_printf(MSG_ERROR, "Invalid OP class (%d)", iface->conf->s1g_op_class);
		goto fail;
	}

	oper_chwidth = morse_s1g_op_class_to_ch_width(iface->conf->s1g_op_class);
	if (oper_chwidth == MORSE_S1G_RETURN_ERROR) {
		wpa_printf(MSG_ERROR,
			   "error determining S1G operating channel width from op class (%d)",
			   iface->conf->s1g_op_class);
		goto fail;
	}

	ht_center_chan = morse_ht_chan_to_ht_chan_center(iface->conf,
								iface->conf->channel);
	if (ht_center_chan == MORSE_S1G_RETURN_ERROR) {
		wpa_printf(MSG_ERROR, "No HT centre chan for HT chan %d", iface->conf->channel);
		goto fail;
	}

	s1g_chan_center = morse_ht_chan_to_s1g_chan(ht_center_chan);
	if (s1g_chan_center == MORSE_S1G_RETURN_ERROR) {
		wpa_printf(MSG_ERROR, "NO S1G chan for HT chan %d", ht_center_chan);
		goto fail;
	}

	wpa_printf(MSG_INFO, "%s: s1g_chan_center=%d, ht_center_chan=%d, ht_chan=%d\n",
		__func__, s1g_chan_center, ht_center_chan, iface->conf->channel);

	if (morse_is_multi_channelization_country(iface->conf->op_country)) {
#ifdef CONFIG_DRIVER_NL80211_MORSE
		if (!ops->param_get_set) {
			wpa_printf(MSG_ERROR,
				   "Driver interface not defined for param_get_set");
			return -1;
		}

		if (ops->param_get_set(iface->bss[0]->drv_priv,
				       MORSE_CMD_PARAM_ID_CHANNELIZATION,
				       MORSE_CMD_PARAM_ACTION_GET, 0,
				       &driver_channelization_scheme)) {
			wpa_printf(MSG_ERROR, "%s: Failed to get channelization scheme for %c%c",
				__func__, iface->conf->op_country[0], iface->conf->op_country[1]);
			return -1;
		}
#endif /* CONFIG_DRIVER_NL80211_MORSE */

		if (driver_channelization_scheme != channelization_scheme_in_use) {
			if (morse_dot11_2020_channelization_is_in_use() ||
			    driver_channelization_scheme == CHANNELIZATION_SCHEME_IEEE80211_2020) {
				wpa_printf(MSG_ERROR,
					"Driver channelization scheme (%u) does not include configured Op class (%u)\n",
					 driver_channelization_scheme, op_chan_class ?
					op_chan_class->global_op_class : iface->conf->s1g_op_class);
				return -1;
			}

			if (driver_channelization_scheme == CHANNELIZATION_SCHEME_IEEE80211_2024 &&
				s1g_chan_center >= 51) {
				wpa_printf(MSG_ERROR,
					"Driver channelization scheme (%u) does not include configured Op class (%u)\n",
					 driver_channelization_scheme, op_chan_class ?
					op_chan_class->global_op_class : iface->conf->s1g_op_class);
				return -1;
			}

			morse_set_channelization_scheme(iface->conf->op_country,
							driver_channelization_scheme);
		}
	}

	oper_freq = morse_s1g_op_class_ht_chan_to_s1g_freq(iface->conf->s1g_op_class,
							   ht_center_chan);
	if (oper_freq < 0) {
		wpa_printf(MSG_ERROR, "S1G freq not found to match op class %d ht chan %d",
			   iface->conf->s1g_op_class, ht_center_chan);

		/* In the case of failure because op class does not match desired channel,
		 * recalculate a new op class and proceed. This is a WAR for failing WFA tests.
		 */
		wpa_printf(MSG_INFO, "Default to new op class for chan %d", s1g_chan_center);

		oper_chwidth = morse_s1g_chan_to_bw(s1g_chan_center);
		if (oper_chwidth == MORSE_S1G_RETURN_ERROR) {
			wpa_printf(MSG_ERROR, "No BW for S1G chan %d", s1g_chan_center);
			goto fail;
		}

		op_chan_class = morse_s1g_ch_to_op_class(oper_chwidth, iface->conf->op_country,
							 s1g_chan_center, true);
		if (!op_chan_class) {
			wpa_printf(MSG_ERROR, "Could not find new op class for chan %d bw %dMHz",
				   s1g_chan_center, oper_chwidth);
			goto fail;
		}

		wpa_printf(MSG_DEBUG, "New S1G op class: %d", op_chan_class->s1g_op_class);
		iface->conf->s1g_op_class = op_chan_class->s1g_op_class;

		oper_freq = morse_s1g_op_class_ht_chan_to_s1g_freq(iface->conf->s1g_op_class,
								   ht_center_chan);
		if (oper_freq < 0) {
			wpa_printf(MSG_ERROR, "S1G freq not found to match op class %d ht chan %d",
				   iface->conf->s1g_op_class, ht_center_chan);
			goto fail;
		}

		iface->conf->s1g_prim_1mhz_chan_index =
			iface->conf->s1g_prim_1mhz_chan_index % oper_chwidth;
		iface->conf->s1g_prim_chwidth =
			oper_chwidth == 1 ? 0 : iface->conf->s1g_prim_chwidth;
		prim_chwidth = iface->conf->s1g_prim_chwidth == S1G_PRIM_CHWIDTH_1 ? 1 : 2;
		wpa_printf(MSG_DEBUG, "Adjusted primary channel params: Width %d index %d",
			   prim_chwidth, iface->conf->s1g_prim_1mhz_chan_index);

	}

	s1g_prim_chan = morse_cc_get_primary_s1g_channel(oper_chwidth, prim_chwidth,
							 s1g_chan_center,
							 iface->conf->s1g_prim_1mhz_chan_index,
							 iface->conf->op_country);
	if (s1g_prim_chan < 0) {
		wpa_printf(MSG_ERROR, "No S1G primary chan (%d)", s1g_prim_chan);
		goto fail;
	}

	prim_chan_class = morse_s1g_ch_to_op_class(prim_chwidth, iface->conf->op_country,
						   s1g_prim_chan, true);
	if (!prim_chan_class) {
		wpa_printf(MSG_ERROR, "No OP class for prim ch_width(%d)", prim_chwidth);
		goto fail;
	}

	/* Validated necessary parameters, now set channel and op class */
	wpa_printf(MSG_INFO, "S1G operating channel %d (BW: %d, freq: %d, local class: %d)",
		   s1g_chan_center, oper_chwidth, oper_freq, iface->conf->s1g_op_class);
	wpa_printf(MSG_INFO,
		   "S1G primary channel %d (BW: %d, 1MHz primary chan index: %d, global class: %d)",
		   s1g_prim_chan, prim_chwidth, iface->conf->s1g_prim_1mhz_chan_index,
		   prim_chan_class->global_op_class);

#ifdef CONFIG_DRIVER_NL80211_MORSE
	if (!ops->set_s1g_prim_chan_params) {
		wpa_printf(MSG_ERROR, "Driver interface not defined for set_s1g_prim_chan_params");
		goto fail;
	}
	ret = ops->set_s1g_prim_chan_params(iface->bss[0]->drv_priv, prim_chwidth,
					    iface->conf->s1g_prim_1mhz_chan_index);
	if ((ret == -EINVAL || ret == -EOPNOTSUPP) && ops->set_s1g_channel) {
		wpa_printf(MSG_DEBUG,
			   "Failed to set prim chan params (ret: %d) - fall back to set_s1g_channel",
			   ret);

		ret = ops->set_s1g_channel(iface->bss[0]->drv_priv, oper_freq, oper_chwidth,
					  prim_chwidth, iface->conf->s1g_prim_1mhz_chan_index);

		if (ret) {
			wpa_printf(MSG_ERROR, "Failed to set channel: ret %d%s", ret,
				   ret == 1 ? " (Unsupported by firmware)" : "");
			goto fail;
		}
	} else if (ret) {
		wpa_printf(MSG_DEBUG, "Failed to set prim chan params (ret: %d)", ret);
		goto fail;
	}

	if (!ops->set_s1g_op_class) {
		wpa_printf(MSG_ERROR, "Driver interface not defined for set_s1g_op_class");
		goto fail;
	}
	ret = ops->set_s1g_op_class(iface->bss[0]->drv_priv, op_chan_class->s1g_op_class,
				    prim_chan_class->global_op_class);
	if (ret) {
		wpa_printf(MSG_ERROR, "Failed to set op_class (ret %d)", ret);
		goto fail;
	}

	if (!ops->set_bss_color) {
		wpa_printf(MSG_ERROR, "Driver interface not defined for set_bss_color");
		goto fail;
	}

	ret = ops->set_bss_color(iface->bss[0]->drv_priv, iface->conf->bss[0]->s1g_bss_color);
	if (ret) {
		wpa_printf(MSG_ERROR, "Failed to set s1g_bss_color (ret %d)", ret);
		goto fail;
	}
#endif /* CONFIG_DRIVER_NL80211_MORSE */
	return 0;
fail:
	wpa_printf(MSG_ERROR, "%s: Could not setup interface", __func__);
	return MORSE_S1G_RETURN_ERROR;
}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */
