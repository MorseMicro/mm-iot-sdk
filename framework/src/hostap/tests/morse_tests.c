/*
 * Copyright 2022 Morse Micro
 */

/*
 * To run these tests:
 *	make -f morse_test.mk
 */

#include "morse.h"
#include "unity.h"

void setUp (void) {} /* Is run before every test, put unit init calls here. */
void tearDown (void) {} /* Is run after every test, put unit clean-up calls here. */

extern int morse_s1g_verify_ht_chan_pairs(void);

void verify_chan_pairs_default(void)
{
	morse_set_s1g_ht_chan_pairs(NULL);
	TEST_ASSERT_EQUAL(0, morse_s1g_verify_ht_chan_pairs());
}

void verify_chan_pairs_jp(void)
{
	morse_set_s1g_ht_chan_pairs("JP");
	TEST_ASSERT_EQUAL(0, morse_s1g_verify_ht_chan_pairs());
}

void verify_chan_pairs_kr(void)
{
	morse_set_s1g_ht_chan_pairs("KR");
	TEST_ASSERT_EQUAL(0, morse_s1g_verify_ht_chan_pairs());
}

void verify_chan_pairs_au(void)
{
	morse_set_s1g_ht_chan_pairs("AU");
	TEST_ASSERT_EQUAL(0, morse_s1g_verify_ht_chan_pairs());
}

void verify_chan_pairs_tw(void)
{
	morse_set_s1g_ht_chan_pairs("TW");
	TEST_ASSERT_EQUAL(0, morse_s1g_verify_ht_chan_pairs());
}

/* Convert ht channel to s1g channel */
void test_morse_ht_chan_to_s1g_chan_default(void)
{
	/* test borders and variety of bandwidths in each section */
	TEST_ASSERT_EQUAL(1, morse_ht_chan_to_s1g_chan(132));
	TEST_ASSERT_EQUAL(2, morse_ht_chan_to_s1g_chan(134));
	TEST_ASSERT_EQUAL(3, morse_ht_chan_to_s1g_chan(136));
	TEST_ASSERT_EQUAL(5, morse_ht_chan_to_s1g_chan(36));
	TEST_ASSERT_EQUAL(6, morse_ht_chan_to_s1g_chan(38));
	TEST_ASSERT_EQUAL(8, morse_ht_chan_to_s1g_chan(42));
	TEST_ASSERT_EQUAL(12, morse_ht_chan_to_s1g_chan(50));
	TEST_ASSERT_EQUAL(19, morse_ht_chan_to_s1g_chan(64));
	TEST_ASSERT_EQUAL(21, morse_ht_chan_to_s1g_chan(100));
	TEST_ASSERT_EQUAL(22, morse_ht_chan_to_s1g_chan(102));
	TEST_ASSERT_EQUAL(24, morse_ht_chan_to_s1g_chan(106));
	TEST_ASSERT_EQUAL(28, morse_ht_chan_to_s1g_chan(114));
	TEST_ASSERT_EQUAL(34, morse_ht_chan_to_s1g_chan(126));
	TEST_ASSERT_EQUAL(35, morse_ht_chan_to_s1g_chan(128));
	TEST_ASSERT_EQUAL(37, morse_ht_chan_to_s1g_chan(149));
	TEST_ASSERT_EQUAL(38, morse_ht_chan_to_s1g_chan(151));
	TEST_ASSERT_EQUAL(44, morse_ht_chan_to_s1g_chan(163));
	TEST_ASSERT_EQUAL(48, morse_ht_chan_to_s1g_chan(171));
	TEST_ASSERT_EQUAL(50, morse_ht_chan_to_s1g_chan(175));
	TEST_ASSERT_EQUAL(51, morse_ht_chan_to_s1g_chan(177));

	/* sprinkling of unmapped */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_chan_to_s1g_chan(170));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_chan_to_s1g_chan(130));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_chan_to_s1g_chan(51));
}

void test_morse_ht_chan_to_s1g_chan_au(void)
{
	/* test borders and variety of bandwidths in each section */
	TEST_ASSERT_EQUAL(28, morse_ht_chan_to_s1g_chan(36));
	TEST_ASSERT_EQUAL(29, morse_ht_chan_to_s1g_chan(38));
	TEST_ASSERT_EQUAL(31, morse_ht_chan_to_s1g_chan(42));
	TEST_ASSERT_EQUAL(35, morse_ht_chan_to_s1g_chan(50));
	TEST_ASSERT_EQUAL(39, morse_ht_chan_to_s1g_chan(58));
	TEST_ASSERT_EQUAL(42, morse_ht_chan_to_s1g_chan(64));
	TEST_ASSERT_EQUAL(44, morse_ht_chan_to_s1g_chan(116));
	TEST_ASSERT_EQUAL(45, morse_ht_chan_to_s1g_chan(118));
	TEST_ASSERT_EQUAL(47, morse_ht_chan_to_s1g_chan(122));
	TEST_ASSERT_EQUAL(49, morse_ht_chan_to_s1g_chan(126));
	TEST_ASSERT_EQUAL(50, morse_ht_chan_to_s1g_chan(128));
	TEST_ASSERT_EQUAL(51, morse_ht_chan_to_s1g_chan(155));
	TEST_ASSERT_EQUAL(55, morse_ht_chan_to_s1g_chan(163));
	TEST_ASSERT_EQUAL(59, morse_ht_chan_to_s1g_chan(171));

	/* sprinkling of unmapped */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_chan_to_s1g_chan(170));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_chan_to_s1g_chan(130));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_chan_to_s1g_chan(51));
}

/* Convert HT frequency to S1G channel */
void test_morse_ht_freq_to_s1g_chan_au(void)
{
	/* test borders and variety of bandwidths in each section */
	TEST_ASSERT_EQUAL(28, morse_ht_freq_to_s1g_chan(5180, "AU"));
	TEST_ASSERT_EQUAL(29, morse_ht_freq_to_s1g_chan(5190, "AU"));
	TEST_ASSERT_EQUAL(30, morse_ht_freq_to_s1g_chan(5200, "AU"));
	TEST_ASSERT_EQUAL(31, morse_ht_freq_to_s1g_chan(5210, "AU"));
	TEST_ASSERT_EQUAL(32, morse_ht_freq_to_s1g_chan(5220, "AU"));
	TEST_ASSERT_EQUAL(33, morse_ht_freq_to_s1g_chan(5230, "AU"));
	TEST_ASSERT_EQUAL(34, morse_ht_freq_to_s1g_chan(5240, "AU"));
	TEST_ASSERT_EQUAL(35, morse_ht_freq_to_s1g_chan(5250, "AU"));
	TEST_ASSERT_EQUAL(36, morse_ht_freq_to_s1g_chan(5260, "AU"));
	TEST_ASSERT_EQUAL(37, morse_ht_freq_to_s1g_chan(5270, "AU"));
	TEST_ASSERT_EQUAL(38, morse_ht_freq_to_s1g_chan(5280, "AU"));
	TEST_ASSERT_EQUAL(39, morse_ht_freq_to_s1g_chan(5290, "AU"));
	TEST_ASSERT_EQUAL(40, morse_ht_freq_to_s1g_chan(5300, "AU"));
	TEST_ASSERT_EQUAL(41, morse_ht_freq_to_s1g_chan(5310, "AU"));
	TEST_ASSERT_EQUAL(42, morse_ht_freq_to_s1g_chan(5320, "AU"));
	TEST_ASSERT_EQUAL(43, morse_ht_freq_to_s1g_chan(5570, "AU"));
	TEST_ASSERT_EQUAL(44, morse_ht_freq_to_s1g_chan(5580, "AU"));
	TEST_ASSERT_EQUAL(45, morse_ht_freq_to_s1g_chan(5590, "AU"));
	TEST_ASSERT_EQUAL(46, morse_ht_freq_to_s1g_chan(5600, "AU"));
	TEST_ASSERT_EQUAL(47, morse_ht_freq_to_s1g_chan(5610, "AU"));
	TEST_ASSERT_EQUAL(48, morse_ht_freq_to_s1g_chan(5620, "AU"));
	TEST_ASSERT_EQUAL(49, morse_ht_freq_to_s1g_chan(5630, "AU"));
	TEST_ASSERT_EQUAL(50, morse_ht_freq_to_s1g_chan(5640, "AU"));
	TEST_ASSERT_EQUAL(51, morse_ht_freq_to_s1g_chan(5775, "AU"));
	TEST_ASSERT_EQUAL(55, morse_ht_freq_to_s1g_chan(5815, "AU"));
	TEST_ASSERT_EQUAL(59, morse_ht_freq_to_s1g_chan(5855, "AU"));

	/* sprinkling of unmapped */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5850, "AU"));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5650, "AU"));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5255, "AU"));
}

/* Convert ht frequency to s1g channel */
void test_morse_ht_freq_to_s1g_chan_default(void)
{
	/* test borders and variety of bandwidths in each section */
	TEST_ASSERT_EQUAL(1, morse_ht_freq_to_s1g_chan(5660, "US"));
	TEST_ASSERT_EQUAL(2, morse_ht_freq_to_s1g_chan(5670, "US"));
	TEST_ASSERT_EQUAL(3, morse_ht_freq_to_s1g_chan(5680, "US"));
	TEST_ASSERT_EQUAL(5, morse_ht_freq_to_s1g_chan(5180, "US"));
	TEST_ASSERT_EQUAL(6, morse_ht_freq_to_s1g_chan(5190, "US"));
	TEST_ASSERT_EQUAL(8, morse_ht_freq_to_s1g_chan(5210, "US"));
	TEST_ASSERT_EQUAL(12, morse_ht_freq_to_s1g_chan(5250, "US"));
	TEST_ASSERT_EQUAL(19, morse_ht_freq_to_s1g_chan(5320, "US"));
	TEST_ASSERT_EQUAL(21, morse_ht_freq_to_s1g_chan(5500, "US"));
	TEST_ASSERT_EQUAL(22, morse_ht_freq_to_s1g_chan(5510, "US"));
	TEST_ASSERT_EQUAL(24, morse_ht_freq_to_s1g_chan(5530, "US"));
	TEST_ASSERT_EQUAL(28, morse_ht_freq_to_s1g_chan(5570, "US"));
	TEST_ASSERT_EQUAL(34, morse_ht_freq_to_s1g_chan(5630, "US"));
	TEST_ASSERT_EQUAL(35, morse_ht_freq_to_s1g_chan(5640, "US"));
	TEST_ASSERT_EQUAL(37, morse_ht_freq_to_s1g_chan(5745, "US"));
	TEST_ASSERT_EQUAL(38, morse_ht_freq_to_s1g_chan(5755, "US"));
	TEST_ASSERT_EQUAL(44, morse_ht_freq_to_s1g_chan(5815, "US"));
	TEST_ASSERT_EQUAL(48, morse_ht_freq_to_s1g_chan(5855, "US"));
	TEST_ASSERT_EQUAL(50, morse_ht_freq_to_s1g_chan(5875, "US"));
	TEST_ASSERT_EQUAL(51, morse_ht_freq_to_s1g_chan(5885, "US"));

	/* sprinkling of unmapped */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5850, "US"));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5650, "US"));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5255, "US"));
}

/* Convert s1g channel to ht channel */
void test_morse_s1g_chan_to_ht_chan_au(void)
{
	/* test borders and variety of bandwidths in each section */
	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht_chan(28));
	TEST_ASSERT_EQUAL(38, morse_s1g_chan_to_ht_chan(29));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht_chan(30));
	TEST_ASSERT_EQUAL(42, morse_s1g_chan_to_ht_chan(31));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht_chan(32));
	TEST_ASSERT_EQUAL(46, morse_s1g_chan_to_ht_chan(33));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht_chan(34));
	TEST_ASSERT_EQUAL(50, morse_s1g_chan_to_ht_chan(35));
	TEST_ASSERT_EQUAL(52, morse_s1g_chan_to_ht_chan(36));
	TEST_ASSERT_EQUAL(54, morse_s1g_chan_to_ht_chan(37));
	TEST_ASSERT_EQUAL(56, morse_s1g_chan_to_ht_chan(38));
	TEST_ASSERT_EQUAL(58, morse_s1g_chan_to_ht_chan(39));
	TEST_ASSERT_EQUAL(60, morse_s1g_chan_to_ht_chan(40));
	TEST_ASSERT_EQUAL(62, morse_s1g_chan_to_ht_chan(41));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht_chan(42));
	TEST_ASSERT_EQUAL(120, morse_s1g_chan_to_ht_chan(46));
	TEST_ASSERT_EQUAL(122, morse_s1g_chan_to_ht_chan(47));
	TEST_ASSERT_EQUAL(124, morse_s1g_chan_to_ht_chan(48));
	TEST_ASSERT_EQUAL(126, morse_s1g_chan_to_ht_chan(49));
	TEST_ASSERT_EQUAL(128, morse_s1g_chan_to_ht_chan(50));
	TEST_ASSERT_EQUAL(155, morse_s1g_chan_to_ht_chan(51));
	TEST_ASSERT_EQUAL(163, morse_s1g_chan_to_ht_chan(55));
	TEST_ASSERT_EQUAL(171, morse_s1g_chan_to_ht_chan(59));
}

/* Convert s1g channel to ht channel */
void test_morse_s1g_chan_to_ht_chan_default(void)
{
	/* test borders and variety of bandwidths in each section */
	TEST_ASSERT_EQUAL(132, morse_s1g_chan_to_ht_chan(1));
	TEST_ASSERT_EQUAL(134, morse_s1g_chan_to_ht_chan(2));
	TEST_ASSERT_EQUAL(136, morse_s1g_chan_to_ht_chan(3));
	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht_chan(5));
	TEST_ASSERT_EQUAL(38, morse_s1g_chan_to_ht_chan(6));
	TEST_ASSERT_EQUAL(42, morse_s1g_chan_to_ht_chan(8));
	TEST_ASSERT_EQUAL(50, morse_s1g_chan_to_ht_chan(12));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht_chan(19));
	TEST_ASSERT_EQUAL(100, morse_s1g_chan_to_ht_chan(21));
	TEST_ASSERT_EQUAL(102, morse_s1g_chan_to_ht_chan(22));
	TEST_ASSERT_EQUAL(106, morse_s1g_chan_to_ht_chan(24));
	TEST_ASSERT_EQUAL(114, morse_s1g_chan_to_ht_chan(28));
	TEST_ASSERT_EQUAL(126, morse_s1g_chan_to_ht_chan(34));
	TEST_ASSERT_EQUAL(128, morse_s1g_chan_to_ht_chan(35));
	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht_chan(37));
	TEST_ASSERT_EQUAL(151, morse_s1g_chan_to_ht_chan(38));
	TEST_ASSERT_EQUAL(163, morse_s1g_chan_to_ht_chan(44));
	TEST_ASSERT_EQUAL(171, morse_s1g_chan_to_ht_chan(48));
	TEST_ASSERT_EQUAL(175, morse_s1g_chan_to_ht_chan(50));
	TEST_ASSERT_EQUAL(177, morse_s1g_chan_to_ht_chan(51));
}

/* Convert s1g channel to bandwidth */
void test_morse_s1g_chan_to_bw_au(void)
{
	unsigned int i;

	for (i = 28; i <= 50; i += 2)
		TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(i));

	for (i = 29; i <= 50; i += 4)
		TEST_ASSERT_EQUAL(2, morse_s1g_chan_to_bw(i));

	for (i = 31; i <= 50; i += 8)
		TEST_ASSERT_EQUAL(4, morse_s1g_chan_to_bw(i));

	for (i = 35; i <= 50; i += 16)
		TEST_ASSERT_EQUAL(8, morse_s1g_chan_to_bw(i));
}

/* Convert s1g channel to bandwidth */
void test_morse_s1g_chan_to_bw_default(void)
{
	unsigned int i;

	for (i = 1; i <= 51; i += 2)
		TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(i));

	for (i = 2; i <= 51; i += 4)
		TEST_ASSERT_EQUAL(2, morse_s1g_chan_to_bw(i));

	for (i = 8; i <= 51; i += 8)
		TEST_ASSERT_EQUAL(4, morse_s1g_chan_to_bw(i));

	for (i = 12; i <= 51; i += 16)
		TEST_ASSERT_EQUAL(8, morse_s1g_chan_to_bw(i));
}

/* Convert an operating class to channel width */
void test_morse_s1g_oper_class_to_ch_width(void)
{
	u32 channelization_scheme;

	/* invalid edge cases */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(-1));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(0));
	/* valid */
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(1));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(2));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(3));
	TEST_ASSERT_EQUAL(8, morse_s1g_op_class_to_ch_width(4));
	/* no 16MHz support */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(5));
	/* valid */
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(6));
	/* valid */
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(8));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(9));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(10));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(11));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(12));
	/* reserved */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(13));
	/* valid */
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(14));
	/* classes 15 and 16 removed (KR has no 2 or 4 MHz channels) */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(15));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(16));
	/* classes 17 and 19 removed (no 863MHz SG channels) */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(17));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(18));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(19));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(20));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(21));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(22));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(23));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(24));
	TEST_ASSERT_EQUAL(8, morse_s1g_op_class_to_ch_width(25));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(26));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(27));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(28));
	TEST_ASSERT_EQUAL(8, morse_s1g_op_class_to_ch_width(29));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(30));
	/* classes 32-34 are TW */
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(32));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(33));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(34));
	/* reserved region boundaries */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(35));
	/* valid */
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(65));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(66));
	/* class 67 removed with EU7 */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(67));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(68));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(69));
	TEST_ASSERT_EQUAL(4, morse_s1g_op_class_to_ch_width(70));
	TEST_ASSERT_EQUAL(8, morse_s1g_op_class_to_ch_width(71));
	/* fail as no 16Mhz support */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(72));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(73));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(74));
	/* classes 75 and 76 removed, kr15 2MHz and kr16 4MHz channels */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(75));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(76));
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(77));
	/* next reserved region boundary / unsupported s1g */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_to_ch_width(78));

	channelization_scheme = morse_get_channelization_scheme_in_use();
	morse_set_channelization_scheme("JP", CHANNELIZATION_SCHEME_IEEE80211_REVMF);
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_to_ch_width(195));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_to_ch_width(196));
	morse_set_channelization_scheme("JP", channelization_scheme);
}

/* Convert an operating class to country code */
#define MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY(expect_cc, class) { \
	char cc[2]; \
	TEST_ASSERT_EQUAL(0, morse_s1g_op_class_to_country(class, cc)); \
	TEST_ASSERT_EQUAL_CHAR_ARRAY(expect_cc, cc, 2); \
}

#define MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY_FAIL(class) { \
	char cc[2]; \
	TEST_ASSERT_LESS_THAN(0, morse_s1g_op_class_to_country(class, cc)); \
}

void test_morse_s1g_oper_class_to_country(void)
{
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("US", 1);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("US", 2);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("US", 3);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("US", 4);
	/* no knowledge of 16 MHz */
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY_FAIL(5);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("EU", 6);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("JP", 8);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("JP", 9);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("JP", 10);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("JP", 11);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("JP", 12);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY_FAIL(13);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("KR", 14);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY_FAIL(15);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY_FAIL(16);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("SG", 18);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("SG", 20);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("SG", 21);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("AU", 22);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("AU", 23);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("AU", 24);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("AU", 25);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("NZ", 26);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("NZ", 27);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("NZ", 28);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("NZ", 29);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("AT", 30);
	MORSE_TEST_S1G_OPER_CLASS_TO_COUNTRY("SG", 31);
}

/* Convert an operating class and s1g channel to frequency (kHz) */
void test_morse_s1g_oper_class_chan_to_freq_au(void)
{
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_chan_to_freq(22, 50));
	TEST_ASSERT_EQUAL(926500, morse_s1g_op_class_chan_to_freq(23, 49));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_chan_to_freq(24, 47));
	TEST_ASSERT_EQUAL(923500, morse_s1g_op_class_chan_to_freq(25, 43));
	TEST_ASSERT_EQUAL(919500, morse_s1g_op_class_chan_to_freq(39, 51));
	TEST_ASSERT_EQUAL(923500, morse_s1g_op_class_chan_to_freq(39, 59));
	TEST_ASSERT_EQUAL(921500, morse_s1g_op_class_chan_to_freq(40, 55));
}

/* Convert an operating class and s1g channel to frequency (kHz) */
void test_morse_s1g_oper_class_chan_to_freq_default(void)
{
	TEST_ASSERT_EQUAL(922500, morse_s1g_op_class_chan_to_freq(1, 41));
	TEST_ASSERT_EQUAL(907000, morse_s1g_op_class_chan_to_freq(2, 10));
	TEST_ASSERT_EQUAL(906000, morse_s1g_op_class_chan_to_freq(3, 8));
	TEST_ASSERT_EQUAL(916000, morse_s1g_op_class_chan_to_freq(4, 28));

	TEST_ASSERT_EQUAL(866500, morse_s1g_op_class_chan_to_freq(6, 7));

	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_chan_to_freq(8, 19));

	TEST_ASSERT_EQUAL(922500, morse_s1g_op_class_chan_to_freq(14, 11));
	/* 925-931 MHz block is disabled: ch 17-27 and the 2 MHz class 15 are gone */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_chan_to_freq(14, 27));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_chan_to_freq(15, 20));
	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_chan_to_freq(18, 45));
	TEST_ASSERT_EQUAL(922000, morse_s1g_op_class_chan_to_freq(20, 40));
	TEST_ASSERT_EQUAL(923000, morse_s1g_op_class_chan_to_freq(21, 42));
	TEST_ASSERT_EQUAL(927500, morse_s1g_op_class_chan_to_freq(22, 51));
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_chan_to_freq(23, 50));
	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_chan_to_freq(24, 48));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_chan_to_freq(25, 44));
	TEST_ASSERT_EQUAL(916500, morse_s1g_op_class_chan_to_freq(26, 29));
	TEST_ASSERT_EQUAL(917000, morse_s1g_op_class_chan_to_freq(27, 30));
	TEST_ASSERT_EQUAL(918000, morse_s1g_op_class_chan_to_freq(28, 32));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_chan_to_freq(29, 44));
	TEST_ASSERT_EQUAL(917900, morse_s1g_op_class_chan_to_freq(30, 33));
	TEST_ASSERT_EQUAL(921000, morse_s1g_op_class_chan_to_freq(31, 38));
}

/* Convert ht channel and s1g operating class to s1g frequency (kHz) */
void test_morse_s1g_op_class_ht_chan_to_s1g_freq_au(void)
{
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_ht_chan_to_s1g_freq(22, 128));
	TEST_ASSERT_EQUAL(926500, morse_s1g_op_class_ht_chan_to_s1g_freq(23, 126));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_ht_chan_to_s1g_freq(24, 122));
	TEST_ASSERT_EQUAL(923500, morse_s1g_op_class_ht_chan_to_s1g_freq(25, 114));
}

/* Convert ht channel and s1g operating class to s1g frequency (kHz) */
void test_morse_s1g_op_class_ht_chan_to_s1g_freq_default(void)
{
	TEST_ASSERT_EQUAL(922500, morse_s1g_op_class_ht_chan_to_s1g_freq(1, 157));
	TEST_ASSERT_EQUAL(907000, morse_s1g_op_class_ht_chan_to_s1g_freq(2, 46));
	TEST_ASSERT_EQUAL(906000, morse_s1g_op_class_ht_chan_to_s1g_freq(3, 42));
	TEST_ASSERT_EQUAL(916000, morse_s1g_op_class_ht_chan_to_s1g_freq(4, 114));

	TEST_ASSERT_EQUAL(866500, morse_s1g_op_class_ht_chan_to_s1g_freq(6, 40));

	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_ht_chan_to_s1g_freq(8, 64));

	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_ht_chan_to_s1g_freq(18, 165));
	TEST_ASSERT_EQUAL(922000, morse_s1g_op_class_ht_chan_to_s1g_freq(20, 155));
	TEST_ASSERT_EQUAL(923000, morse_s1g_op_class_ht_chan_to_s1g_freq(21, 159));
	TEST_ASSERT_EQUAL(927500, morse_s1g_op_class_ht_chan_to_s1g_freq(22, 177));
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_ht_chan_to_s1g_freq(23, 175));
	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_ht_chan_to_s1g_freq(24, 171));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_ht_chan_to_s1g_freq(25, 163));
	TEST_ASSERT_EQUAL(916500, morse_s1g_op_class_ht_chan_to_s1g_freq(26, 116));
	TEST_ASSERT_EQUAL(917000, morse_s1g_op_class_ht_chan_to_s1g_freq(27, 118));
	TEST_ASSERT_EQUAL(918000, morse_s1g_op_class_ht_chan_to_s1g_freq(28, 122));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_ht_chan_to_s1g_freq(29, 163));
	TEST_ASSERT_EQUAL(917900, morse_s1g_op_class_ht_chan_to_s1g_freq(30, 124));
	TEST_ASSERT_EQUAL(921000, morse_s1g_op_class_ht_chan_to_s1g_freq(31, 151));
}

/* Convert ht channel and s1g operating class to s1g frequency (kHz) */
void test_morse_s1g_op_class_ht_chan_to_s1g_freq_kr(void)
{
	TEST_ASSERT_EQUAL(920500, morse_s1g_op_class_ht_chan_to_s1g_freq(14, 48));
	TEST_ASSERT_EQUAL(922500, morse_s1g_op_class_ht_chan_to_s1g_freq(14, 56));
	/* 925-931 MHz block is disabled: ch 17-27 and the 2 MHz class 15 are gone */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_ht_chan_to_s1g_freq(14, 124));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_ht_chan_to_s1g_freq(15, 110));
}

/* Convert an operating class and ht frequency into a s1g frequency (kHz) */
void test_morse_s1g_op_class_ht_freq_to_s1g_freq_au(void)
{
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_ht_freq_to_s1g_freq(22, 5640));
	TEST_ASSERT_EQUAL(926500, morse_s1g_op_class_ht_freq_to_s1g_freq(23, 5630));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_ht_freq_to_s1g_freq(24, 5610));
	TEST_ASSERT_EQUAL(923500, morse_s1g_op_class_ht_freq_to_s1g_freq(25, 5570));
}

/* Convert an operating class and ht frequency into a s1g frequency (kHz) */
void test_morse_s1g_op_class_ht_freq_to_s1g_freq_default(void)
{
	TEST_ASSERT_EQUAL(922500, morse_s1g_op_class_ht_freq_to_s1g_freq(1, 5785));
	TEST_ASSERT_EQUAL(907000, morse_s1g_op_class_ht_freq_to_s1g_freq(2, 5230));
	TEST_ASSERT_EQUAL(906000, morse_s1g_op_class_ht_freq_to_s1g_freq(3, 5210));
	TEST_ASSERT_EQUAL(916000, morse_s1g_op_class_ht_freq_to_s1g_freq(4, 5570));

	TEST_ASSERT_EQUAL(866500, morse_s1g_op_class_ht_freq_to_s1g_freq(6, 5200));

	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_ht_freq_to_s1g_freq(8, 5320));

	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_ht_freq_to_s1g_freq(18, 5825));
	TEST_ASSERT_EQUAL(922000, morse_s1g_op_class_ht_freq_to_s1g_freq(20, 5775));
	TEST_ASSERT_EQUAL(923000, morse_s1g_op_class_ht_freq_to_s1g_freq(21, 5795));
	TEST_ASSERT_EQUAL(927500, morse_s1g_op_class_ht_freq_to_s1g_freq(22, 5885));
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_ht_freq_to_s1g_freq(23, 5875));
	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_ht_freq_to_s1g_freq(24, 5855));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_ht_freq_to_s1g_freq(25, 5815));
	TEST_ASSERT_EQUAL(916500, morse_s1g_op_class_ht_freq_to_s1g_freq(26, 5580));
	TEST_ASSERT_EQUAL(917000, morse_s1g_op_class_ht_freq_to_s1g_freq(27, 5590));
	TEST_ASSERT_EQUAL(918000, morse_s1g_op_class_ht_freq_to_s1g_freq(28, 5610));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_ht_freq_to_s1g_freq(29, 5815));
	TEST_ASSERT_EQUAL(917900, morse_s1g_op_class_ht_freq_to_s1g_freq(30, 5620));
	TEST_ASSERT_EQUAL(921000, morse_s1g_op_class_ht_freq_to_s1g_freq(31, 5755));
}

/* Convert an operating class and ht frequency into a s1g frequency (kHz) */
void test_morse_s1g_op_class_ht_freq_to_s1g_freq_kr(void)
{
	TEST_ASSERT_EQUAL(920500, morse_s1g_op_class_ht_freq_to_s1g_freq(14, 5240));
	TEST_ASSERT_EQUAL(922500, morse_s1g_op_class_ht_freq_to_s1g_freq(14, 5280));
	/* 925-931 MHz block is disabled: ch 17-27 and the 2 MHz class 15 are gone */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_ht_freq_to_s1g_freq(14, 5620));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_ht_freq_to_s1g_freq(15, 5550));
}

/* Convert a country and ht frequency into a s1g frequency (kHz) */
void test_morse_cc_ht_freq_to_s1g_freq_au(void)
{
	TEST_ASSERT_EQUAL(927000, morse_cc_ht_freq_to_s1g_freq("AU", 5640));
	TEST_ASSERT_EQUAL(926500, morse_cc_ht_freq_to_s1g_freq("AU", 5630));
	TEST_ASSERT_EQUAL(925500, morse_cc_ht_freq_to_s1g_freq("AU", 5610));
	TEST_ASSERT_EQUAL(923500, morse_cc_ht_freq_to_s1g_freq("AU", 5570));
	TEST_ASSERT_EQUAL(927000, morse_cc_ht_freq_to_s1g_freq("EC", 5640));
	TEST_ASSERT_EQUAL(923500, morse_cc_ht_freq_to_s1g_freq("UY", 5570));
}

/* Convert a country and ht frequency into a s1g frequency (kHz) */
void test_morse_cc_ht_freq_to_s1g_freq_default(void)
{
	TEST_ASSERT_EQUAL(922500, morse_cc_ht_freq_to_s1g_freq("US", 5785));
	TEST_ASSERT_EQUAL(907000, morse_cc_ht_freq_to_s1g_freq("US", 5230));
	TEST_ASSERT_EQUAL(906000, morse_cc_ht_freq_to_s1g_freq("US", 5210));
	TEST_ASSERT_EQUAL(916000, morse_cc_ht_freq_to_s1g_freq("US", 5570));

	TEST_ASSERT_EQUAL(922500, morse_cc_ht_freq_to_s1g_freq("BR", 5785));
	TEST_ASSERT_EQUAL(905000, morse_cc_ht_freq_to_s1g_freq("BR", 5190));
	TEST_ASSERT_EQUAL(918000, morse_cc_ht_freq_to_s1g_freq("BR", 5610));
	TEST_ASSERT_EQUAL(924000, morse_cc_ht_freq_to_s1g_freq("BR", 5815));

	TEST_ASSERT_EQUAL(866500, morse_cc_ht_freq_to_s1g_freq("EU", 5200));

	TEST_ASSERT_EQUAL(926000, morse_cc_ht_freq_to_s1g_freq("JP", 5320));

	TEST_ASSERT_EQUAL(917500, morse_cc_ht_freq_to_s1g_freq("SG", 5600));
	TEST_ASSERT_EQUAL(924500, morse_cc_ht_freq_to_s1g_freq("SG", 5825));
	TEST_ASSERT_EQUAL(927500, morse_cc_ht_freq_to_s1g_freq("AU", 5885));
	TEST_ASSERT_EQUAL(927000, morse_cc_ht_freq_to_s1g_freq("AU", 5875));
	TEST_ASSERT_EQUAL(926000, morse_cc_ht_freq_to_s1g_freq("AU", 5855));
	TEST_ASSERT_EQUAL(924000, morse_cc_ht_freq_to_s1g_freq("AU", 5815));
	TEST_ASSERT_EQUAL(916500, morse_cc_ht_freq_to_s1g_freq("NZ", 5580));
	TEST_ASSERT_EQUAL(917000, morse_cc_ht_freq_to_s1g_freq("NZ", 5590));
	TEST_ASSERT_EQUAL(918000, morse_cc_ht_freq_to_s1g_freq("NZ", 5610));
	TEST_ASSERT_EQUAL(924000, morse_cc_ht_freq_to_s1g_freq("NZ", 5815));
	/* Class 77 channel 31 is now supported for full-set EU member states */
	TEST_ASSERT_EQUAL(917900, morse_cc_ht_freq_to_s1g_freq("AT", 5620));
	TEST_ASSERT_EQUAL(866500, morse_cc_ht_freq_to_s1g_freq("IN", 5200));
	TEST_ASSERT_EQUAL(922500, morse_cc_ht_freq_to_s1g_freq("CR", 5785));
	TEST_ASSERT_EQUAL(916000, morse_cc_ht_freq_to_s1g_freq("PA", 5570));
}

/* Convert a country and ht frequency into a s1g frequency (kHz) */
void test_morse_cc_ht_freq_to_s1g_freq_kr(void)
{
	TEST_ASSERT_EQUAL(920500, morse_cc_ht_freq_to_s1g_freq("KR", 5240));
	TEST_ASSERT_EQUAL(922500, morse_cc_ht_freq_to_s1g_freq("KR", 5280));
	/* 925-931 MHz block is disabled: ch 17-27 and the 2 MHz class 15 are gone */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_cc_ht_freq_to_s1g_freq("KR", 5620));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_cc_ht_freq_to_s1g_freq("KR", 5550));
}

/* Return the first valid channel from an s1g operating class */
void test_morse_s1g_op_class_first_chan(void)
{
	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_first_chan(1));
	TEST_ASSERT_EQUAL(2, morse_s1g_op_class_first_chan(2));
	TEST_ASSERT_EQUAL(8, morse_s1g_op_class_first_chan(3));
	TEST_ASSERT_EQUAL(12, morse_s1g_op_class_first_chan(4));

	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_first_chan(6));

	TEST_ASSERT_EQUAL(9, morse_s1g_op_class_first_chan(8));

	TEST_ASSERT_EQUAL(1, morse_s1g_op_class_first_chan(14));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_op_class_first_chan(15));
	TEST_ASSERT_EQUAL(31, morse_s1g_op_class_first_chan(18));
	TEST_ASSERT_EQUAL(32, morse_s1g_op_class_first_chan(20));
	TEST_ASSERT_EQUAL(34, morse_s1g_op_class_first_chan(21));
	TEST_ASSERT_EQUAL(27, morse_s1g_op_class_first_chan(22));
	TEST_ASSERT_EQUAL(30, morse_s1g_op_class_first_chan(23));
	TEST_ASSERT_EQUAL(32, morse_s1g_op_class_first_chan(24));
	TEST_ASSERT_EQUAL(44, morse_s1g_op_class_first_chan(25));
	TEST_ASSERT_EQUAL(27, morse_s1g_op_class_first_chan(26));
	TEST_ASSERT_EQUAL(30, morse_s1g_op_class_first_chan(27));
	TEST_ASSERT_EQUAL(32, morse_s1g_op_class_first_chan(28));
	TEST_ASSERT_EQUAL(44, morse_s1g_op_class_first_chan(29));
	TEST_ASSERT_EQUAL(31, morse_s1g_op_class_first_chan(30));
	TEST_ASSERT_EQUAL(38, morse_s1g_op_class_first_chan(31));
}

/* Returns the center channel, taking into account VHT channel offsets */
int morse_ht_chan_to_ht_chan_center(struct hostapd_config *conf, int ht_chan);

#define TEST_HT_CHAN_CENTER(expec, chan, s1g_prim_1mhz_idx, vht) \
{ \
	struct hostapd_config conf = { \
		.ieee80211ac = vht, \
		.vht_oper_chwidth = vht, \
		.s1g_prim_1mhz_chan_index = s1g_prim_1mhz_idx \
	}; \
	TEST_ASSERT_EQUAL(expec, morse_ht_chan_to_ht_chan_center(&conf, chan)); \
}

void test_morse_ht_chan_to_ht_chan_center(void)
{
	TEST_HT_CHAN_CENTER(36, 36, 0, 0);
	TEST_HT_CHAN_CENTER(38, 38, 0, CHANWIDTH_USE_HT);
	TEST_HT_CHAN_CENTER(42, 42, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(58, 58, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(106, 106, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(122, 122, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(155, 155, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(171, 171, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(50, 50, 0, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(114, 114, 0, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(163, 163, 0, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(42, 36, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(58, 52, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(106, 100, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(122, 116, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(155, 149, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(171, 165, 0, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(50, 36, 0, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(114, 100, 0, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(163, 149, 0, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(42, 48, 3, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(58, 64, 3, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(106, 112, 3, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(122, 128, 3, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(155, 161, 3, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(171, 177, 3, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(50, 64, 7, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(114, 128, 7, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(163, 177, 7, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(42, 40, 1, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(58, 56, 1, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(106, 104, 1, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(122, 120, 1, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(155, 153, 1, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(171, 169, 1, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_CENTER(50, 48, 3, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(114, 112, 3, CHANWIDTH_160MHZ);
	TEST_HT_CHAN_CENTER(163, 161, 3, CHANWIDTH_160MHZ);
}

/* Returns the ht channel, taking into account VHT channel offsets */
#define TEST_HT_CHAN_OFFSET(expec, chan, vht) \
{ \
	struct hostapd_config conf = {.ieee80211ac = vht, .vht_oper_chwidth = vht}; \
	TEST_ASSERT_EQUAL(expec, morse_ht_center_chan_to_ht_chan(&conf, chan)); \
}
void test_morse_ht_center_chan_to_ht_chan(void)
{
	TEST_HT_CHAN_OFFSET(36, 36, 0);
	TEST_HT_CHAN_OFFSET(38, 38, CHANWIDTH_USE_HT);
	TEST_HT_CHAN_OFFSET(36, 42, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_OFFSET(52, 58, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_OFFSET(100, 106, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_OFFSET(116, 122, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_OFFSET(149, 155, CHANWIDTH_80MHZ);
	TEST_HT_CHAN_OFFSET(165, 171, CHANWIDTH_80MHZ);
}

/*
 * Verify operating class and country code (no channel).
 * Returns S1G local operating class if valid combination, negative if invalid.
 */

#define MORSE_TEST_S1G_VERIFY_CLASS_CASE(expect_retval, class, cc, s1g_prim_1mhz_chan_index) { \
	TEST_ASSERT_EQUAL(expect_retval, morse_s1g_verify_op_class_country(class, cc, \
					  s1g_prim_1mhz_chan_index)); \
}

void test_morse_s1g_verify_oper_class_country(void)
{
	u32 channelization_scheme;

	/* local operating class, no cc */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(20, 20, NULL, 0);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(20, 20, "", 0);
	/* global operating class, valid CC */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(18, 68, "SG", 0);
	/* IN is a subset of EU, so maps to class 6 */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(6, 66, "IN", 0);

	channelization_scheme = morse_get_channelization_scheme_in_use();
	morse_set_channelization_scheme("JP", CHANNELIZATION_SCHEME_IEEE80211_REVMF);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(195, 195, "JP", 0);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(196, 196, "JP", 1);
	morse_set_channelization_scheme("JP", channelization_scheme);

	/* local operating class, valid cc */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(22, 22, "AU", 0);
	/* global operating class, no CC */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 67, NULL, 0);
	/* global operating class, CC not mapped */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 67, "AU", 0);
	/* global 67 no longer mapped to SG (class 19 removed) */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 67, "SG", 0);
	/* global operating class, CC mapped */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(20, 61, "SG", 0);
	/* correct s1g 1mhz prim channel index */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(20, 20, NULL, 1);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(20, 20, "", 1);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(20, 61, "SG", 1);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(24, 24, "AU", 3);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(24, 70, "AU", 2);
	/* IN is a subset of EU, so maps to class 6 */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(6, 66, "IN", 0);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(4, 71, "US", 6);

	MORSE_TEST_S1G_VERIFY_CLASS_CASE(1, 68, "BR", 0);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(2, 69, "BR", 1);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(3, 70, "BR", 3);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(4, 71, "BR", 6);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(-1, 70, "BR", 6);

	/* invalid s1g 1mhz prim channel index */
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 20, NULL, 2);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 20, "", 3);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 61, "SG", 5);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 24, "AU", 4);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 70, "AU", 5);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 66, "IN", 2);
	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 71, "US", 8);

	MORSE_TEST_S1G_VERIFY_CLASS_CASE(MORSE_S1G_RETURN_ERROR, 71, "BR", 8);
}

/*
 * Verify operating class, country code and channel.
 * Returns S1G local operating class if valid combination, negative if invalid.
 */

#define MORSE_TEST_S1G_VERIFY_CASE(expect_retval, class, cc, chan, s1g_prim_1mhz_chan_index) { \
	TEST_ASSERT_EQUAL(expect_retval, morse_s1g_verify_op_class_country_channel(class, \
				cc, chan, s1g_prim_1mhz_chan_index)); \
}

void test_morse_s1g_verify_oper_class_country_channel(void)
{
	u32 channelization_scheme;

	/* local operating class, valid channel, no cc */
	MORSE_TEST_S1G_VERIFY_CASE(20, 20, NULL, 32, 0);
	/* global operating class, valid channel, valid CC */
	MORSE_TEST_S1G_VERIFY_CASE(18, 68, "SG", 37, 0);
	/* IN is a subset of EU, so maps to class 6 */
	MORSE_TEST_S1G_VERIFY_CASE(6, 66, "IN", 7, 0);

	channelization_scheme = morse_get_channelization_scheme_in_use();
	morse_set_channelization_scheme("JP", CHANNELIZATION_SCHEME_IEEE80211_REVMF);
	MORSE_TEST_S1G_VERIFY_CASE(195, 195, "JP", 94, 0);
	MORSE_TEST_S1G_VERIFY_CASE(195, 195, "JP", 96, 0);
	MORSE_TEST_S1G_VERIFY_CASE(196, 196, "JP", 95, 1);
	morse_set_channelization_scheme("JP", channelization_scheme);

	/* local operating class, valid channel, valid cc */
	MORSE_TEST_S1G_VERIFY_CASE(22, 22, "AU", 27, 0);
	/* local operating class, invalid channel, valid cc */
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 22, "AU", 28, 0);
	/* global operating class, no CC */
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 67, NULL, 10, 0);
	/* global operating class, CC not mapped */
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 67, "AU", 10, 0);
	/* correct s1g 1mhz prim channel index */
	MORSE_TEST_S1G_VERIFY_CASE(20, 20, NULL, 32, 1);
	MORSE_TEST_S1G_VERIFY_CASE(20, 61, "SG", 32, 1);
	/* EU only channels for EU/GB on class 6 */
	MORSE_TEST_S1G_VERIFY_CASE(6, 66, "EU", 1, 0);
	MORSE_TEST_S1G_VERIFY_CASE(6, 66, "GB", 3, 0);
	/* Other EU channels on class 6 */
	MORSE_TEST_S1G_VERIFY_CASE(6, 66, "EU", 5, 0);
	MORSE_TEST_S1G_VERIFY_CASE(6, 66, "GB", 9, 0);
	/* IN is a subset of EU, so maps to class 6 */
	MORSE_TEST_S1G_VERIFY_CASE(6, 66, "IN", 7, 0);
	MORSE_TEST_S1G_VERIFY_CASE(23, 23, "AU", 38, 1);
	MORSE_TEST_S1G_VERIFY_CASE(4, 71, "US", 28, 7);

	MORSE_TEST_S1G_VERIFY_CASE(1, 68, "BR", 5, 0);
	MORSE_TEST_S1G_VERIFY_CASE(2, 69, "BR", 6, 1);
	MORSE_TEST_S1G_VERIFY_CASE(3, 70, "BR", 32, 3);
	MORSE_TEST_S1G_VERIFY_CASE(4, 71, "BR", 44, 7);

	MORSE_TEST_S1G_VERIFY_CASE(1, 68, "CR", 5, 0);
	MORSE_TEST_S1G_VERIFY_CASE(4, 71, "PA", 44, 7);

	/* IN is a subset of EU on class 6: channels 1 and 3 are EU/GB-only and must be
	 * rejected for IN, via both the global (66) and local (6) operating class paths.
	 */
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 66, "IN", 1, 0);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 66, "IN", 3, 0);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 6, "IN", 1, 0);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 6, "IN", 3, 0);

	/* Class 77 (local 30): full-set EU countries permit channels 31, 33 and 35 */
	MORSE_TEST_S1G_VERIFY_CASE(30, 77, "AT", 31, 0);
	MORSE_TEST_S1G_VERIFY_CASE(30, 77, "AT", 33, 0);
	MORSE_TEST_S1G_VERIFY_CASE(30, 77, "AT", 35, 0);
	MORSE_TEST_S1G_VERIFY_CASE(30, 30, "SE", 31, 0);
	/* Subset countries permit only channels 33 and 35 on class 77 */
	MORSE_TEST_S1G_VERIFY_CASE(30, 77, "FR", 33, 0);
	MORSE_TEST_S1G_VERIFY_CASE(30, 77, "FR", 35, 0);
	MORSE_TEST_S1G_VERIFY_CASE(30, 30, "IT", 35, 0);
	/* Channel 31 is not permitted for subset countries, via global and local paths */
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 77, "FR", 31, 0);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 30, "FR", 31, 0);
	/* Countries without class 77 support are rejected */
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 77, "DE", 33, 0);

	/* invalid s1g 1mhz prim channel index */
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 20, NULL, 32, 2);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 68, "SG", 10, 3);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 66, "IN", 7, 5);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 23, "AU", 38, 7);
	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 71, "US", 28, 8);

	MORSE_TEST_S1G_VERIFY_CASE(MORSE_S1G_RETURN_ERROR, 71, "BR", 44, 8);
}

void test_morse_ht_freq_to_s1g_chan_jp(void)
{
	TEST_ASSERT_EQUAL(9, morse_ht_freq_to_s1g_chan(5540, "JP"));
	TEST_ASSERT_EQUAL(13, morse_ht_freq_to_s1g_chan(5180, "JP"));
	TEST_ASSERT_EQUAL(15, morse_ht_freq_to_s1g_chan(5200, "JP"));
	TEST_ASSERT_EQUAL(17, morse_ht_freq_to_s1g_chan(5220, "JP"));
	TEST_ASSERT_EQUAL(19, morse_ht_freq_to_s1g_chan(5240, "JP"));
	TEST_ASSERT_EQUAL(21, morse_ht_freq_to_s1g_chan(5320, "JP"));
	TEST_ASSERT_EQUAL(2, morse_ht_freq_to_s1g_chan(5190, "JP"));
	TEST_ASSERT_EQUAL(6, morse_ht_freq_to_s1g_chan(5230, "JP"));
	TEST_ASSERT_EQUAL(36, morse_ht_freq_to_s1g_chan(5210, "JP"));
	TEST_ASSERT_EQUAL(4, morse_ht_freq_to_s1g_chan(5270, "JP"));
	TEST_ASSERT_EQUAL(8, morse_ht_freq_to_s1g_chan(5310, "JP"));
	TEST_ASSERT_EQUAL(38, morse_ht_freq_to_s1g_chan(5290, "JP"));

	/* Check a few unmapped */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5500, "JP"));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_ht_freq_to_s1g_chan(5610, "JP"));
}

void test_morse_s1g_chan_to_ht_chan_jp(void)
{
	TEST_ASSERT_EQUAL(108, morse_s1g_chan_to_ht_chan(9));
	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht_chan(13));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht_chan(15));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht_chan(17));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht_chan(19));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht_chan(21));
	TEST_ASSERT_EQUAL(38, morse_s1g_chan_to_ht_chan(2));
	TEST_ASSERT_EQUAL(46, morse_s1g_chan_to_ht_chan(6));
	TEST_ASSERT_EQUAL(54, morse_s1g_chan_to_ht_chan(4));
	TEST_ASSERT_EQUAL(62, morse_s1g_chan_to_ht_chan(8));
	TEST_ASSERT_EQUAL(42, morse_s1g_chan_to_ht_chan(36));
	TEST_ASSERT_EQUAL(58, morse_s1g_chan_to_ht_chan(38));
}

void test_morse_s1g_chan_to_bw_jp(void)
{
	unsigned int i;

	TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(9));
	for (i = 13; i <= 21; i += 2)
		TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(i));

	for (i = 2; i <= 8; i += 2)
		TEST_ASSERT_EQUAL(2, morse_s1g_chan_to_bw(i));

	for (i = 36; i <= 38; i += 2)
		TEST_ASSERT_EQUAL(4, morse_s1g_chan_to_bw(i));
}

void test_morse_s1g_oper_class_chan_to_freq_jp(void)
{
	/* JP850 op classes (195, 196) only exist in the REVMF table. */
	u32 channelization_scheme;

	channelization_scheme = morse_get_channelization_scheme_in_use();
	morse_set_channelization_scheme("JP", CHANNELIZATION_SCHEME_IEEE80211_REVMF);

	TEST_ASSERT_EQUAL(921000, morse_s1g_op_class_chan_to_freq(8, 9));
	TEST_ASSERT_EQUAL(923000, morse_s1g_op_class_chan_to_freq(8, 13));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_chan_to_freq(8, 15));
	TEST_ASSERT_EQUAL(925000, morse_s1g_op_class_chan_to_freq(8, 17));
	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_chan_to_freq(8, 19));
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_chan_to_freq(8, 21));
	TEST_ASSERT_EQUAL(923500, morse_s1g_op_class_chan_to_freq(9, 2));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_chan_to_freq(9, 6));
	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_chan_to_freq(10, 4));
	TEST_ASSERT_EQUAL(926500, morse_s1g_op_class_chan_to_freq(10, 8));
	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_chan_to_freq(11, 36));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_chan_to_freq(12, 38));
	TEST_ASSERT_EQUAL(847000, morse_s1g_op_class_chan_to_freq(195, 94));
	TEST_ASSERT_EQUAL(848000, morse_s1g_op_class_chan_to_freq(195, 96));
	TEST_ASSERT_EQUAL(847500, morse_s1g_op_class_chan_to_freq(196, 95));

	morse_set_channelization_scheme("JP", channelization_scheme);
}

void test_morse_s1g_op_class_ht_chan_to_s1g_freq_jp(void)
{
	u32 channelization_scheme;

	channelization_scheme = morse_get_channelization_scheme_in_use();
	morse_set_channelization_scheme("JP", CHANNELIZATION_SCHEME_IEEE80211_REVMF);

	TEST_ASSERT_EQUAL(923000, morse_s1g_op_class_ht_chan_to_s1g_freq(8, 36));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_ht_chan_to_s1g_freq(8, 40));
	TEST_ASSERT_EQUAL(925000, morse_s1g_op_class_ht_chan_to_s1g_freq(8, 44));
	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_ht_chan_to_s1g_freq(8, 48));
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_ht_chan_to_s1g_freq(8, 64));
	TEST_ASSERT_EQUAL(921000, morse_s1g_op_class_ht_chan_to_s1g_freq(8, 108));
	TEST_ASSERT_EQUAL(923500, morse_s1g_op_class_ht_chan_to_s1g_freq(9, 38));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_ht_chan_to_s1g_freq(9, 46));
	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_ht_chan_to_s1g_freq(10, 54));
	TEST_ASSERT_EQUAL(926500, morse_s1g_op_class_ht_chan_to_s1g_freq(10, 62));
	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_ht_chan_to_s1g_freq(11, 42));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_ht_chan_to_s1g_freq(12, 58));
	TEST_ASSERT_EQUAL(847000, morse_s1g_op_class_ht_chan_to_s1g_freq(195, 149));
	TEST_ASSERT_EQUAL(847500, morse_s1g_op_class_ht_chan_to_s1g_freq(196, 151));
	TEST_ASSERT_EQUAL(848000, morse_s1g_op_class_ht_chan_to_s1g_freq(195, 153));

	morse_set_channelization_scheme("JP", channelization_scheme);
}

void test_morse_s1g_op_class_ht_freq_to_s1g_freq_jp(void)
{
	u32 channelization_scheme;

	channelization_scheme = morse_get_channelization_scheme_in_use();
	morse_set_channelization_scheme("JP", CHANNELIZATION_SCHEME_IEEE80211_REVMF);

	TEST_ASSERT_EQUAL(923000, morse_s1g_op_class_ht_freq_to_s1g_freq(8, 5180));
	TEST_ASSERT_EQUAL(924000, morse_s1g_op_class_ht_freq_to_s1g_freq(8, 5200));
	TEST_ASSERT_EQUAL(925000, morse_s1g_op_class_ht_freq_to_s1g_freq(8, 5220));
	TEST_ASSERT_EQUAL(926000, morse_s1g_op_class_ht_freq_to_s1g_freq(8, 5240));
	TEST_ASSERT_EQUAL(927000, morse_s1g_op_class_ht_freq_to_s1g_freq(8, 5320));
	TEST_ASSERT_EQUAL(921000, morse_s1g_op_class_ht_freq_to_s1g_freq(8, 5540));
	TEST_ASSERT_EQUAL(923500, morse_s1g_op_class_ht_freq_to_s1g_freq(9, 5190));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_ht_freq_to_s1g_freq(9, 5230));
	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_ht_freq_to_s1g_freq(10, 5270));
	TEST_ASSERT_EQUAL(926500, morse_s1g_op_class_ht_freq_to_s1g_freq(10, 5310));
	TEST_ASSERT_EQUAL(924500, morse_s1g_op_class_ht_freq_to_s1g_freq(11, 5210));
	TEST_ASSERT_EQUAL(925500, morse_s1g_op_class_ht_freq_to_s1g_freq(12, 5290));
	TEST_ASSERT_EQUAL(847000, morse_s1g_op_class_ht_freq_to_s1g_freq(195, 5745));
	TEST_ASSERT_EQUAL(847500, morse_s1g_op_class_ht_freq_to_s1g_freq(196, 5755));
	TEST_ASSERT_EQUAL(848000, morse_s1g_op_class_ht_freq_to_s1g_freq(195, 5765));
	/* An op class not in the JP850 band must not resolve at a JP850 frequency. */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR,
			  morse_s1g_op_class_ht_freq_to_s1g_freq(194, 5745));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR,
			  morse_s1g_op_class_ht_freq_to_s1g_freq(194, 5755));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR,
			  morse_s1g_op_class_ht_freq_to_s1g_freq(194, 5765));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR,
			  morse_s1g_op_class_ht_freq_to_s1g_freq(195, 5755));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR,
			  morse_s1g_op_class_ht_freq_to_s1g_freq(196, 5745));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR,
			  morse_s1g_op_class_ht_freq_to_s1g_freq(196, 5765));

	morse_set_channelization_scheme("JP", channelization_scheme);
}

void test_morse_cc_ht_freq_to_s1g_freq_jp(void)
{
	TEST_ASSERT_EQUAL(923000, morse_cc_ht_freq_to_s1g_freq("JP", 5180));
	TEST_ASSERT_EQUAL(924000, morse_cc_ht_freq_to_s1g_freq("JP", 5200));
	TEST_ASSERT_EQUAL(925000, morse_cc_ht_freq_to_s1g_freq("JP", 5220));
	TEST_ASSERT_EQUAL(926000, morse_cc_ht_freq_to_s1g_freq("JP", 5240));
	TEST_ASSERT_EQUAL(927000, morse_cc_ht_freq_to_s1g_freq("JP", 5320));
	TEST_ASSERT_EQUAL(923500, morse_cc_ht_freq_to_s1g_freq("JP", 5190));
	TEST_ASSERT_EQUAL(925500, morse_cc_ht_freq_to_s1g_freq("JP", 5230));
	TEST_ASSERT_EQUAL(924500, morse_cc_ht_freq_to_s1g_freq("JP", 5210));
	TEST_ASSERT_EQUAL(924500, morse_cc_ht_freq_to_s1g_freq("JP", 5270));
	TEST_ASSERT_EQUAL(926500, morse_cc_ht_freq_to_s1g_freq("JP", 5310));
	TEST_ASSERT_EQUAL(925500, morse_cc_ht_freq_to_s1g_freq("JP", 5290));
	TEST_ASSERT_EQUAL(921000, morse_cc_ht_freq_to_s1g_freq("JP", 5540));
}

void test_morse_cc_verify_get_primary_s1g_channel(void)
{
	/* Validate JP primary channels */
	TEST_ASSERT_EQUAL(15, morse_calculate_primary_s1g_channel_jp(4, 1, 38, 0));
	TEST_ASSERT_EQUAL(17, morse_calculate_primary_s1g_channel_jp(4, 1, 38, 1));
	TEST_ASSERT_EQUAL(19, morse_calculate_primary_s1g_channel_jp(4, 1, 38, 2));
	TEST_ASSERT_EQUAL(21, morse_calculate_primary_s1g_channel_jp(4, 1, 38, 3));
	TEST_ASSERT_EQUAL(4,  morse_calculate_primary_s1g_channel_jp(4, 2, 38, 1));
	TEST_ASSERT_EQUAL(8,  morse_calculate_primary_s1g_channel_jp(4, 2, 38, 2));
	TEST_ASSERT_EQUAL(13, morse_calculate_primary_s1g_channel_jp(4, 1, 36, 0));
	TEST_ASSERT_EQUAL(15, morse_calculate_primary_s1g_channel_jp(4, 1, 36, 1));
	TEST_ASSERT_EQUAL(17, morse_calculate_primary_s1g_channel_jp(4, 1, 36, 2));
	TEST_ASSERT_EQUAL(19, morse_calculate_primary_s1g_channel_jp(4, 1, 36, 3));
	TEST_ASSERT_EQUAL(2,  morse_calculate_primary_s1g_channel_jp(4, 2, 36, 1));
	TEST_ASSERT_EQUAL(6,  morse_calculate_primary_s1g_channel_jp(4, 2, 36, 3));
	TEST_ASSERT_EQUAL(2,  morse_calculate_primary_s1g_channel_jp(2, 2, 2, 0));
	TEST_ASSERT_EQUAL(15, morse_calculate_primary_s1g_channel_jp(2, 1, 2, 1));
	TEST_ASSERT_EQUAL(6,  morse_calculate_primary_s1g_channel_jp(2, 2, 6, 0));
	TEST_ASSERT_EQUAL(19, morse_calculate_primary_s1g_channel_jp(2, 1, 6, 1));
	TEST_ASSERT_EQUAL(4,  morse_calculate_primary_s1g_channel_jp(2, 2, 4, 0));
	TEST_ASSERT_EQUAL(17, morse_calculate_primary_s1g_channel_jp(2, 1, 4, 1));
	TEST_ASSERT_EQUAL(8,  morse_calculate_primary_s1g_channel_jp(2, 2, 8, 0));
	TEST_ASSERT_EQUAL(21, morse_calculate_primary_s1g_channel_jp(2, 1, 8, 1));
	TEST_ASSERT_EQUAL(13, morse_calculate_primary_s1g_channel_jp(1, 1, 13, 0));
	TEST_ASSERT_EQUAL(15, morse_calculate_primary_s1g_channel_jp(1, 1, 15, 0));
	TEST_ASSERT_EQUAL(17, morse_calculate_primary_s1g_channel_jp(1, 1, 17, 0));
	TEST_ASSERT_EQUAL(19, morse_calculate_primary_s1g_channel_jp(1, 1, 19, 0));
	TEST_ASSERT_EQUAL(21, morse_calculate_primary_s1g_channel_jp(1, 1, 21, 0));
	TEST_ASSERT_EQUAL(13, morse_calculate_primary_s1g_channel_jp(2, 1, 2, 0));
	/* JP850 transition channels: 1MHz channels are their own primary, and the
	 * 2MHz channel (95) is numbered contiguously with its 1MHz primaries (94/96),
	 * unlike JP's other 2MHz channels.
	 */
	TEST_ASSERT_EQUAL(94, morse_calculate_primary_s1g_channel_jp(1, 1, 94, 0));
	TEST_ASSERT_EQUAL(94, morse_calculate_primary_s1g_channel_jp(2, 1, 95, 0));
	TEST_ASSERT_EQUAL(96, morse_calculate_primary_s1g_channel_jp(2, 1, 95, 1));
	TEST_ASSERT_EQUAL(95, morse_calculate_primary_s1g_channel_jp(2, 2, 95, 0));
	TEST_ASSERT_EQUAL(96, morse_calculate_primary_s1g_channel_jp(1, 1, 96, 0));

	/* Validate all countries other than Japan */
	TEST_ASSERT_EQUAL(37, morse_calculate_primary_s1g_channel(8, 1, 44, 0));
	TEST_ASSERT_EQUAL(41, morse_calculate_primary_s1g_channel(8, 1, 44, 2));
	TEST_ASSERT_EQUAL(47, morse_calculate_primary_s1g_channel(8, 1, 44, 5));
	TEST_ASSERT_EQUAL(51, morse_calculate_primary_s1g_channel(8, 1, 44, 7));
	TEST_ASSERT_EQUAL(38, morse_calculate_primary_s1g_channel(8, 2, 44, 1));
	TEST_ASSERT_EQUAL(42, morse_calculate_primary_s1g_channel(8, 2, 44, 3));
	TEST_ASSERT_EQUAL(46, morse_calculate_primary_s1g_channel(8, 2, 44, 4));
	TEST_ASSERT_EQUAL(50, morse_calculate_primary_s1g_channel(8, 2, 44, 6));
	TEST_ASSERT_EQUAL(21, morse_calculate_primary_s1g_channel(8, 1, 28, 0));
	TEST_ASSERT_EQUAL(25, morse_calculate_primary_s1g_channel(8, 1, 28, 2));
	TEST_ASSERT_EQUAL(31, morse_calculate_primary_s1g_channel(8, 1, 28, 5));
	TEST_ASSERT_EQUAL(35, morse_calculate_primary_s1g_channel(8, 1, 28, 7));
	TEST_ASSERT_EQUAL(22, morse_calculate_primary_s1g_channel(8, 2, 28, 1));
	TEST_ASSERT_EQUAL(26, morse_calculate_primary_s1g_channel(8, 2, 28, 3));
	TEST_ASSERT_EQUAL(30, morse_calculate_primary_s1g_channel(8, 2, 28, 4));
	TEST_ASSERT_EQUAL(34, morse_calculate_primary_s1g_channel(8, 2, 28, 6));
	TEST_ASSERT_EQUAL(7,  morse_calculate_primary_s1g_channel(8, 1, 12, 1));
	TEST_ASSERT_EQUAL(11, morse_calculate_primary_s1g_channel(8, 1, 12, 3));
	TEST_ASSERT_EQUAL(13, morse_calculate_primary_s1g_channel(8, 1, 12, 4));
	TEST_ASSERT_EQUAL(17, morse_calculate_primary_s1g_channel(8, 1, 12, 6));
	TEST_ASSERT_EQUAL(6,  morse_calculate_primary_s1g_channel(8, 2, 12, 0));
	TEST_ASSERT_EQUAL(10, morse_calculate_primary_s1g_channel(8, 2, 12, 2));
	TEST_ASSERT_EQUAL(14, morse_calculate_primary_s1g_channel(8, 2, 12, 5));
	TEST_ASSERT_EQUAL(18, morse_calculate_primary_s1g_channel(8, 2, 12, 7));
	TEST_ASSERT_EQUAL(37, morse_calculate_primary_s1g_channel(4, 1, 40, 0));
	TEST_ASSERT_EQUAL(41, morse_calculate_primary_s1g_channel(4, 1, 40, 2));
	TEST_ASSERT_EQUAL(38, morse_calculate_primary_s1g_channel(4, 2, 40, 0));
	TEST_ASSERT_EQUAL(42, morse_calculate_primary_s1g_channel(4, 2, 40, 2));
	TEST_ASSERT_EQUAL(47, morse_calculate_primary_s1g_channel(4, 1, 48, 1));
	TEST_ASSERT_EQUAL(51, morse_calculate_primary_s1g_channel(4, 1, 48, 3));
	TEST_ASSERT_EQUAL(46, morse_calculate_primary_s1g_channel(4, 2, 48, 1));
	TEST_ASSERT_EQUAL(50, morse_calculate_primary_s1g_channel(4, 2, 48, 3));
	TEST_ASSERT_EQUAL(21, morse_calculate_primary_s1g_channel(4, 1, 24, 0));
	TEST_ASSERT_EQUAL(25, morse_calculate_primary_s1g_channel(4, 1, 24, 2));
	TEST_ASSERT_EQUAL(22, morse_calculate_primary_s1g_channel(4, 2, 24, 1));
	TEST_ASSERT_EQUAL(26, morse_calculate_primary_s1g_channel(4, 2, 24, 3));
	TEST_ASSERT_EQUAL(31, morse_calculate_primary_s1g_channel(4, 1, 32, 1));
	TEST_ASSERT_EQUAL(35, morse_calculate_primary_s1g_channel(4, 1, 32, 3));
	TEST_ASSERT_EQUAL(30, morse_calculate_primary_s1g_channel(4, 2, 32, 0));
	TEST_ASSERT_EQUAL(34, morse_calculate_primary_s1g_channel(4, 2, 32, 2));
	TEST_ASSERT_EQUAL(7,  morse_calculate_primary_s1g_channel(4, 1, 8, 1));
	TEST_ASSERT_EQUAL(11, morse_calculate_primary_s1g_channel(4, 1, 8, 3));
	TEST_ASSERT_EQUAL(6,  morse_calculate_primary_s1g_channel(4, 2, 8, 0));
	TEST_ASSERT_EQUAL(10, morse_calculate_primary_s1g_channel(4, 2, 8, 2));
	TEST_ASSERT_EQUAL(15, morse_calculate_primary_s1g_channel(4, 1, 16, 1));
	TEST_ASSERT_EQUAL(19, morse_calculate_primary_s1g_channel(4, 1, 16, 3));
	TEST_ASSERT_EQUAL(14, morse_calculate_primary_s1g_channel(4, 2, 16, 0));
	TEST_ASSERT_EQUAL(18, morse_calculate_primary_s1g_channel(4, 2, 16, 2));
	TEST_ASSERT_EQUAL(37, morse_calculate_primary_s1g_channel(2, 1, 38, 0));
	TEST_ASSERT_EQUAL(38, morse_calculate_primary_s1g_channel(2, 2, 38, 1));
	TEST_ASSERT_EQUAL(41, morse_calculate_primary_s1g_channel(2, 1, 42, 0));
	TEST_ASSERT_EQUAL(42, morse_calculate_primary_s1g_channel(2, 2, 42, 1));
	TEST_ASSERT_EQUAL(45, morse_calculate_primary_s1g_channel(2, 1, 46, 0));
	TEST_ASSERT_EQUAL(46, morse_calculate_primary_s1g_channel(2, 2, 46, 1));
	TEST_ASSERT_EQUAL(49, morse_calculate_primary_s1g_channel(2, 1, 50, 0));
	TEST_ASSERT_EQUAL(50, morse_calculate_primary_s1g_channel(2, 2, 50, 1));
	TEST_ASSERT_EQUAL(21, morse_calculate_primary_s1g_channel(2, 1, 22, 0));
	TEST_ASSERT_EQUAL(22, morse_calculate_primary_s1g_channel(2, 2, 22, 1));
	TEST_ASSERT_EQUAL(25, morse_calculate_primary_s1g_channel(2, 1, 26, 0));
	TEST_ASSERT_EQUAL(26, morse_calculate_primary_s1g_channel(2, 2, 26, 1));
	TEST_ASSERT_EQUAL(29, morse_calculate_primary_s1g_channel(2, 1, 30, 0));
	TEST_ASSERT_EQUAL(30, morse_calculate_primary_s1g_channel(2, 2, 30, 1));
	TEST_ASSERT_EQUAL(33, morse_calculate_primary_s1g_channel(2, 1, 34, 0));
	TEST_ASSERT_EQUAL(34, morse_calculate_primary_s1g_channel(2, 2, 34, 1));
	TEST_ASSERT_EQUAL(1,  morse_calculate_primary_s1g_channel(2, 1, 2, 0));
	TEST_ASSERT_EQUAL(2,  morse_calculate_primary_s1g_channel(2, 2, 2, 1));
	TEST_ASSERT_EQUAL(5,  morse_calculate_primary_s1g_channel(2, 1, 6, 0));
	TEST_ASSERT_EQUAL(6,  morse_calculate_primary_s1g_channel(2, 2, 6, 1));
	TEST_ASSERT_EQUAL(9,  morse_calculate_primary_s1g_channel(2, 1, 10, 0));
	TEST_ASSERT_EQUAL(10, morse_calculate_primary_s1g_channel(2, 2, 10, 1));
	TEST_ASSERT_EQUAL(13, morse_calculate_primary_s1g_channel(2, 1, 14, 0));
	TEST_ASSERT_EQUAL(14, morse_calculate_primary_s1g_channel(2, 2, 14, 1));
	TEST_ASSERT_EQUAL(17, morse_calculate_primary_s1g_channel(2, 1, 18, 0));
	TEST_ASSERT_EQUAL(18, morse_calculate_primary_s1g_channel(2, 2, 18, 1));
	TEST_ASSERT_EQUAL(37, morse_calculate_primary_s1g_channel(1, 1, 37, 0));
	TEST_ASSERT_EQUAL(41, morse_calculate_primary_s1g_channel(1, 1, 41, 0));
	TEST_ASSERT_EQUAL(43, morse_calculate_primary_s1g_channel(1, 1, 43, 0));
	TEST_ASSERT_EQUAL(51, morse_calculate_primary_s1g_channel(1, 1, 51, 0));
	TEST_ASSERT_EQUAL(23, morse_calculate_primary_s1g_channel(1, 1, 23, 0));
	TEST_ASSERT_EQUAL(29, morse_calculate_primary_s1g_channel(1, 1, 29, 0));
	TEST_ASSERT_EQUAL(1,  morse_calculate_primary_s1g_channel(1, 1, 1, 0));
	TEST_ASSERT_EQUAL(9,  morse_calculate_primary_s1g_channel(1, 1, 9, 0));
	TEST_ASSERT_EQUAL(17, morse_calculate_primary_s1g_channel(1, 1, 17, 0));
}

void test_morse_cc_get_sec_channel_offset(void)
{
	/* Get s1g secondary channel offset for JP */
	TEST_ASSERT_EQUAL(-13, morse_cc_get_sec_channel_offset(3, "JP", 15));
	TEST_ASSERT_EQUAL(-11, morse_cc_get_sec_channel_offset(1, "JP", 13));

	/* JP850 is contiguous, so it takes the default offsets */
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "JP", 96));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "JP", 94));

	/* Get s1g seconday channel offset for all countries */
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "US", 3));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "US", 1));
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "BR", 3));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "BR", 1));
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "EU", 3));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "EU", 1));
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "KR", 3));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "KR", 1));
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "SG", 33));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "SG", 31));
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "AU", 33));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "AU", 31));
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "NZ", 3));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "NZ", 1));
	TEST_ASSERT_EQUAL(-1, morse_cc_get_sec_channel_offset(3, "IN", 7));
	TEST_ASSERT_EQUAL(1,  morse_cc_get_sec_channel_offset(1, "IN", 5));
}

void test_morse_s1g_chan_to_ht20_prim_chan_jp(void)
{
	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht20_prim_chan(36, 13, "JP"));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht20_prim_chan(36, 15, "JP"));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht20_prim_chan(36, 17, "JP"));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht20_prim_chan(36, 19, "JP"));
	TEST_ASSERT_EQUAL(52, morse_s1g_chan_to_ht20_prim_chan(38, 15, "JP"));
	TEST_ASSERT_EQUAL(56, morse_s1g_chan_to_ht20_prim_chan(38, 17, "JP"));
	TEST_ASSERT_EQUAL(60, morse_s1g_chan_to_ht20_prim_chan(38, 19, "JP"));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht20_prim_chan(38, 21, "JP"));
	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht20_prim_chan(2, 13, "JP"));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht20_prim_chan(2, 15, "JP"));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht20_prim_chan(6, 17, "JP"));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht20_prim_chan(6, 19, "JP"));
	TEST_ASSERT_EQUAL(52, morse_s1g_chan_to_ht20_prim_chan(4, 15, "JP"));
	TEST_ASSERT_EQUAL(56, morse_s1g_chan_to_ht20_prim_chan(4, 17, "JP"));
	TEST_ASSERT_EQUAL(60, morse_s1g_chan_to_ht20_prim_chan(8, 19, "JP"));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht20_prim_chan(8, 21, "JP"));
	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht20_prim_chan(13, 13, "JP"));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht20_prim_chan(15, 15, "JP"));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht20_prim_chan(17, 17, "JP"));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht20_prim_chan(21, 21, "JP"));
	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht20_prim_chan(94, 94, "JP"));
	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht20_prim_chan(95, 94, "JP"));
	TEST_ASSERT_EQUAL(153, morse_s1g_chan_to_ht20_prim_chan(95, 96, "JP"));
	TEST_ASSERT_EQUAL(153, morse_s1g_chan_to_ht20_prim_chan(96, 96, "JP"));
}

void test_morse_s1g_chan_to_ht20_prim_chan_au(void)
{
	TEST_ASSERT_EQUAL(60, morse_s1g_chan_to_ht20_prim_chan(41, 40, "AU"));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht20_prim_chan(42, 42, "AU"));
	TEST_ASSERT_EQUAL(120, morse_s1g_chan_to_ht20_prim_chan(45, 46, "AU"));
	TEST_ASSERT_EQUAL(124, morse_s1g_chan_to_ht20_prim_chan(49, 48, "AU"));
	TEST_ASSERT_EQUAL(128, morse_s1g_chan_to_ht20_prim_chan(50, 50, "AU"));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht20_prim_chan(33, 32, "AU"));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht20_prim_chan(34, 34, "AU"));
	TEST_ASSERT_EQUAL(56, morse_s1g_chan_to_ht20_prim_chan(37, 38, "AU"));

	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht20_prim_chan(31, 28, "AU"));
	TEST_ASSERT_EQUAL(38, morse_s1g_chan_to_ht20_prim_chan(31, 29, "AU"));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht20_prim_chan(31, 30, "AU"));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht20_prim_chan(31, 32, "AU"));
	TEST_ASSERT_EQUAL(46, morse_s1g_chan_to_ht20_prim_chan(31, 33, "AU"));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht20_prim_chan(31, 34, "AU"));

	TEST_ASSERT_EQUAL(52, morse_s1g_chan_to_ht20_prim_chan(39, 36, "AU"));
	TEST_ASSERT_EQUAL(54, morse_s1g_chan_to_ht20_prim_chan(39, 37, "AU"));
	TEST_ASSERT_EQUAL(56, morse_s1g_chan_to_ht20_prim_chan(39, 38, "AU"));
	TEST_ASSERT_EQUAL(60, morse_s1g_chan_to_ht20_prim_chan(39, 40, "AU"));
	TEST_ASSERT_EQUAL(62, morse_s1g_chan_to_ht20_prim_chan(39, 41, "AU"));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht20_prim_chan(39, 42, "AU"));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht20_prim_chan(60, 44, "AU"));

	TEST_ASSERT_EQUAL(116, morse_s1g_chan_to_ht20_prim_chan(47, 44, "AU"));
	TEST_ASSERT_EQUAL(118, morse_s1g_chan_to_ht20_prim_chan(47, 45, "AU"));
	TEST_ASSERT_EQUAL(120, morse_s1g_chan_to_ht20_prim_chan(47, 46, "AU"));
	TEST_ASSERT_EQUAL(124, morse_s1g_chan_to_ht20_prim_chan(47, 48, "AU"));
	TEST_ASSERT_EQUAL(126, morse_s1g_chan_to_ht20_prim_chan(47, 49, "AU"));
	TEST_ASSERT_EQUAL(128, morse_s1g_chan_to_ht20_prim_chan(47, 50, "AU"));

	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht20_prim_chan(35, 28, "AU"));
	TEST_ASSERT_EQUAL(38, morse_s1g_chan_to_ht20_prim_chan(35, 29, "AU"));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht20_prim_chan(35, 30, "AU"));
	TEST_ASSERT_EQUAL(42, morse_s1g_chan_to_ht20_prim_chan(35, 31, "AU"));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht20_prim_chan(35, 32, "AU"));
	TEST_ASSERT_EQUAL(46, morse_s1g_chan_to_ht20_prim_chan(35, 33, "AU"));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht20_prim_chan(35, 34, "AU"));
	TEST_ASSERT_EQUAL(52, morse_s1g_chan_to_ht20_prim_chan(35, 36, "AU"));
	TEST_ASSERT_EQUAL(54, morse_s1g_chan_to_ht20_prim_chan(35, 37, "AU"));
	TEST_ASSERT_EQUAL(56, morse_s1g_chan_to_ht20_prim_chan(35, 38, "AU"));
	TEST_ASSERT_EQUAL(58, morse_s1g_chan_to_ht20_prim_chan(35, 39, "AU"));
	TEST_ASSERT_EQUAL(60, morse_s1g_chan_to_ht20_prim_chan(35, 40, "AU"));
	TEST_ASSERT_EQUAL(62, morse_s1g_chan_to_ht20_prim_chan(35, 41, "AU"));
	TEST_ASSERT_EQUAL(64, morse_s1g_chan_to_ht20_prim_chan(35, 42, "AU"));

	TEST_ASSERT_EQUAL(100, morse_s1g_chan_to_ht20_prim_chan(43, 36, "AU"));
	TEST_ASSERT_EQUAL(102, morse_s1g_chan_to_ht20_prim_chan(43, 37, "AU"));
	TEST_ASSERT_EQUAL(104, morse_s1g_chan_to_ht20_prim_chan(43, 38, "AU"));
	TEST_ASSERT_EQUAL(106, morse_s1g_chan_to_ht20_prim_chan(43, 39, "AU"));
	TEST_ASSERT_EQUAL(108, morse_s1g_chan_to_ht20_prim_chan(43, 40, "AU"));
	TEST_ASSERT_EQUAL(110, morse_s1g_chan_to_ht20_prim_chan(43, 41, "AU"));
	TEST_ASSERT_EQUAL(112, morse_s1g_chan_to_ht20_prim_chan(43, 42, "AU"));
	TEST_ASSERT_EQUAL(116, morse_s1g_chan_to_ht20_prim_chan(43, 44, "AU"));
	TEST_ASSERT_EQUAL(118, morse_s1g_chan_to_ht20_prim_chan(43, 45, "AU"));
	TEST_ASSERT_EQUAL(120, morse_s1g_chan_to_ht20_prim_chan(43, 46, "AU"));
	TEST_ASSERT_EQUAL(122, morse_s1g_chan_to_ht20_prim_chan(43, 47, "AU"));
	TEST_ASSERT_EQUAL(124, morse_s1g_chan_to_ht20_prim_chan(43, 48, "AU"));
	TEST_ASSERT_EQUAL(126, morse_s1g_chan_to_ht20_prim_chan(43, 49, "AU"));
	TEST_ASSERT_EQUAL(128, morse_s1g_chan_to_ht20_prim_chan(43, 50, "AU"));

	/* Proposed AU channels */
	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht20_prim_chan(51, 32, "AU"));
	TEST_ASSERT_EQUAL(153, morse_s1g_chan_to_ht20_prim_chan(51, 34, "AU"));
	TEST_ASSERT_EQUAL(157, morse_s1g_chan_to_ht20_prim_chan(51, 36, "AU"));
	TEST_ASSERT_EQUAL(161, morse_s1g_chan_to_ht20_prim_chan(51, 38, "AU"));
	TEST_ASSERT_EQUAL(151, morse_s1g_chan_to_ht20_prim_chan(51, 33, "AU"));
	TEST_ASSERT_EQUAL(159, morse_s1g_chan_to_ht20_prim_chan(51, 37, "AU"));

	TEST_ASSERT_EQUAL(165, morse_s1g_chan_to_ht20_prim_chan(59, 40, "AU"));
	TEST_ASSERT_EQUAL(169, morse_s1g_chan_to_ht20_prim_chan(59, 42, "AU"));
	TEST_ASSERT_EQUAL(173, morse_s1g_chan_to_ht20_prim_chan(59, 44, "AU"));
	TEST_ASSERT_EQUAL(177, morse_s1g_chan_to_ht20_prim_chan(59, 46, "AU"));
	TEST_ASSERT_EQUAL(167, morse_s1g_chan_to_ht20_prim_chan(59, 41, "AU"));
	TEST_ASSERT_EQUAL(175, morse_s1g_chan_to_ht20_prim_chan(59, 45, "AU"));

	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht20_prim_chan(55, 32, "AU"));
	TEST_ASSERT_EQUAL(153, morse_s1g_chan_to_ht20_prim_chan(55, 34, "AU"));
	TEST_ASSERT_EQUAL(157, morse_s1g_chan_to_ht20_prim_chan(55, 36, "AU"));
	TEST_ASSERT_EQUAL(161, morse_s1g_chan_to_ht20_prim_chan(55, 38, "AU"));
	TEST_ASSERT_EQUAL(151, morse_s1g_chan_to_ht20_prim_chan(55, 33, "AU"));
	TEST_ASSERT_EQUAL(159, morse_s1g_chan_to_ht20_prim_chan(55, 37, "AU"));

	TEST_ASSERT_EQUAL(165, morse_s1g_chan_to_ht20_prim_chan(55, 40, "AU"));
	TEST_ASSERT_EQUAL(169, morse_s1g_chan_to_ht20_prim_chan(55, 42, "AU"));
	TEST_ASSERT_EQUAL(173, morse_s1g_chan_to_ht20_prim_chan(55, 44, "AU"));
	TEST_ASSERT_EQUAL(177, morse_s1g_chan_to_ht20_prim_chan(55, 46, "AU"));
	TEST_ASSERT_EQUAL(167, morse_s1g_chan_to_ht20_prim_chan(55, 41, "AU"));
	TEST_ASSERT_EQUAL(175, morse_s1g_chan_to_ht20_prim_chan(55, 45, "AU"));
}

void test_morse_s1g_chan_to_ht20_prim_chan_default(void)
{
	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht20_prim_chan(44, 37, "US"));
	TEST_ASSERT_EQUAL(153, morse_s1g_chan_to_ht20_prim_chan(40, 39, "US"));
	TEST_ASSERT_EQUAL(157, morse_s1g_chan_to_ht20_prim_chan(42, 41, "US"));
	TEST_ASSERT_EQUAL(161, morse_s1g_chan_to_ht20_prim_chan(43, 43, "US"));
	TEST_ASSERT_EQUAL(165, morse_s1g_chan_to_ht20_prim_chan(48, 45, "US"));
	TEST_ASSERT_EQUAL(169, morse_s1g_chan_to_ht20_prim_chan(46, 47, "US"));
	TEST_ASSERT_EQUAL(173, morse_s1g_chan_to_ht20_prim_chan(50, 49, "US"));
	TEST_ASSERT_EQUAL(177, morse_s1g_chan_to_ht20_prim_chan(51, 51, "US"));
	TEST_ASSERT_EQUAL(100, morse_s1g_chan_to_ht20_prim_chan(28, 21, "US"));
	TEST_ASSERT_EQUAL(104, morse_s1g_chan_to_ht20_prim_chan(24, 23, "US"));
	TEST_ASSERT_EQUAL(108, morse_s1g_chan_to_ht20_prim_chan(26, 25, "US"));
	TEST_ASSERT_EQUAL(112, morse_s1g_chan_to_ht20_prim_chan(27, 27, "US"));
	TEST_ASSERT_EQUAL(116, morse_s1g_chan_to_ht20_prim_chan(32, 29, "US"));
	TEST_ASSERT_EQUAL(120, morse_s1g_chan_to_ht20_prim_chan(30, 31, "US"));
	TEST_ASSERT_EQUAL(124, morse_s1g_chan_to_ht20_prim_chan(34, 33, "US"));
	TEST_ASSERT_EQUAL(128, morse_s1g_chan_to_ht20_prim_chan(35, 35, "US"));
	TEST_ASSERT_EQUAL(132, morse_s1g_chan_to_ht20_prim_chan(2, 1, "US"));
	TEST_ASSERT_EQUAL(136, morse_s1g_chan_to_ht20_prim_chan(3, 3, "US"));
	TEST_ASSERT_EQUAL(36,  morse_s1g_chan_to_ht20_prim_chan(12, 5, "US"));
	TEST_ASSERT_EQUAL(40,  morse_s1g_chan_to_ht20_prim_chan(8, 7, "US"));
	TEST_ASSERT_EQUAL(44,  morse_s1g_chan_to_ht20_prim_chan(10, 9, "US"));
	TEST_ASSERT_EQUAL(48,  morse_s1g_chan_to_ht20_prim_chan(11, 11, "US"));
	TEST_ASSERT_EQUAL(52,  morse_s1g_chan_to_ht20_prim_chan(16, 13, "US"));
	TEST_ASSERT_EQUAL(56,  morse_s1g_chan_to_ht20_prim_chan(14, 15, "US"));
	TEST_ASSERT_EQUAL(60,  morse_s1g_chan_to_ht20_prim_chan(18, 17, "US"));
	TEST_ASSERT_EQUAL(64,  morse_s1g_chan_to_ht20_prim_chan(19, 19, "US"));

	TEST_ASSERT_EQUAL(132, morse_s1g_chan_to_ht20_prim_chan(2, 1, "BR"));
	TEST_ASSERT_EQUAL(136, morse_s1g_chan_to_ht20_prim_chan(3, 3, "BR"));
	TEST_ASSERT_EQUAL(36,  morse_s1g_chan_to_ht20_prim_chan(12, 5, "BR"));
	TEST_ASSERT_EQUAL(40,  morse_s1g_chan_to_ht20_prim_chan(8, 7, "BR"));
	TEST_ASSERT_EQUAL(44,  morse_s1g_chan_to_ht20_prim_chan(10, 9, "BR"));
	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht20_prim_chan(44, 37, "BR"));
	TEST_ASSERT_EQUAL(153, morse_s1g_chan_to_ht20_prim_chan(40, 39, "BR"));
	TEST_ASSERT_EQUAL(157, morse_s1g_chan_to_ht20_prim_chan(42, 41, "BR"));
	TEST_ASSERT_EQUAL(161, morse_s1g_chan_to_ht20_prim_chan(43, 43, "BR"));
	TEST_ASSERT_EQUAL(165, morse_s1g_chan_to_ht20_prim_chan(48, 45, "BR"));
	TEST_ASSERT_EQUAL(169, morse_s1g_chan_to_ht20_prim_chan(46, 47, "BR"));
	TEST_ASSERT_EQUAL(173, morse_s1g_chan_to_ht20_prim_chan(50, 49, "BR"));
	TEST_ASSERT_EQUAL(177, morse_s1g_chan_to_ht20_prim_chan(51, 51, "BR"));
	TEST_ASSERT_EQUAL(112, morse_s1g_chan_to_ht20_prim_chan(27, 27, "BR"));
	TEST_ASSERT_EQUAL(116, morse_s1g_chan_to_ht20_prim_chan(32, 29, "BR"));
	TEST_ASSERT_EQUAL(120, morse_s1g_chan_to_ht20_prim_chan(30, 31, "BR"));
	TEST_ASSERT_EQUAL(124, morse_s1g_chan_to_ht20_prim_chan(34, 33, "BR"));
	TEST_ASSERT_EQUAL(128, morse_s1g_chan_to_ht20_prim_chan(35, 35, "BR"));
}

void test_morse_ht_chan_offset_au(void)
{
	/* Get offset for HT channels */
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(36, -2, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(40, -2, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(44, -2, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(48, -2, 1));
	TEST_ASSERT_EQUAL(48, morse_ht_chan_offset_au(100, -1, 1));
	TEST_ASSERT_EQUAL(48, morse_ht_chan_offset_au(102, -1, 1));
	TEST_ASSERT_EQUAL(48, morse_ht_chan_offset_au(104, -1, 1));
	TEST_ASSERT_EQUAL(48,  morse_ht_chan_offset_au(108, 0, 1));

	/* Proposed AU channels */
	TEST_ASSERT_EQUAL(105, morse_ht_chan_offset_au(149, -1, 1));
	TEST_ASSERT_EQUAL(0, morse_ht_chan_offset_au(155, -1, 1));
	TEST_ASSERT_EQUAL(105, morse_ht_chan_offset_au(157, -1, 1));
	TEST_ASSERT_EQUAL(0, morse_ht_chan_offset_au(163, -1, 1));
	TEST_ASSERT_EQUAL(105,  morse_ht_chan_offset_au(169, 0, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(171, 0, 1));
	TEST_ASSERT_EQUAL(57,  morse_ht_chan_offset_au(173, 0, 1));
	TEST_ASSERT_EQUAL(57,  morse_ht_chan_offset_au(177, 0, 1));

	/* Get offset for S1G channels */
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(35, 32, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(35, 34, 0));
	TEST_ASSERT_EQUAL(48, morse_ht_chan_offset_au(43, 39, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(38, 29, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(35, 30, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(35, 36, 0));
	TEST_ASSERT_EQUAL(48, morse_ht_chan_offset_au(43, 36, 0));
	TEST_ASSERT_EQUAL(48, morse_ht_chan_offset_au(43, 42, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_au(35, 28, 0));

	/* Proposed AU channels */
	TEST_ASSERT_EQUAL(105,  morse_ht_chan_offset_au(51, 32, 0));
	TEST_ASSERT_EQUAL(105,  morse_ht_chan_offset_au(51, 34, 0));
	TEST_ASSERT_EQUAL(105,  morse_ht_chan_offset_au(51, 38, 0));
	TEST_ASSERT_EQUAL(105,  morse_ht_chan_offset_au(55, 40, 0));
	TEST_ASSERT_EQUAL(57,  morse_ht_chan_offset_au(55, 45, 0));
	TEST_ASSERT_EQUAL(57,  morse_ht_chan_offset_au(55, 46, 0));
	TEST_ASSERT_EQUAL(105,  morse_ht_chan_offset_au(59, 42, 0));
	TEST_ASSERT_EQUAL(57,  morse_ht_chan_offset_au(59, 44, 0));
}

void test_morse_ht_chan_offset_jp(void)
{
	/* Get offset for ht channels */
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(36, -2, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(40, -2, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(44, -2, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(48, -2, 1));
	TEST_ASSERT_EQUAL(12, morse_ht_chan_offset_jp(52, -2, 1));
	TEST_ASSERT_EQUAL(12, morse_ht_chan_offset_jp(56, -2, 1));
	TEST_ASSERT_EQUAL(12, morse_ht_chan_offset_jp(60, -2, 1));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(64, -2, 1));

	/* Get offset for S1G channels */
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(36, 13, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(36, 19, 0));
	TEST_ASSERT_EQUAL(12, morse_ht_chan_offset_jp(38, 17, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(38, 21, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(2, 15, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(6, 17, 0));
	TEST_ASSERT_EQUAL(12, morse_ht_chan_offset_jp(4, 15, 0));
	TEST_ASSERT_EQUAL(12, morse_ht_chan_offset_jp(8, 19, 0));
	TEST_ASSERT_EQUAL(0,  morse_ht_chan_offset_jp(8, 21, 0));
}

void test_morse_s1g_get_start_freq_for_country(void)
{
	/* Get the start frequency for JP */
	TEST_ASSERT_EQUAL(916500, morse_s1g_get_start_freq_for_country("JP", 923000, 1));
	TEST_ASSERT_EQUAL(922500, morse_s1g_get_start_freq_for_country("JP", 924500, 2));
	TEST_ASSERT_EQUAL(906500, morse_s1g_get_start_freq_for_country("JP", 925500, 4));
	/* Get the start frequency for AU/NZ/US/BR */
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("AU", 924000, 8));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("NZ", 922000, 4));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("US", 913000, 2));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("US", 925500, 1));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("BR", 919000, 2));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("BR", 925500, 1));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("CR", 925500, 1));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("PA", 913000, 2));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("EC", 924000, 8));
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("UY", 924000, 8));

	/* Get the start frequency for EU */
	TEST_ASSERT_EQUAL(901400, morse_s1g_get_start_freq_for_country("EU", 922000, 4));
	TEST_ASSERT_EQUAL(863000, morse_s1g_get_start_freq_for_country("EU", 866500, 1));
	/* Get the start frequency for GB */
	TEST_ASSERT_EQUAL(901400, morse_s1g_get_start_freq_for_country("GB", 922000, 4));
	TEST_ASSERT_EQUAL(863000, morse_s1g_get_start_freq_for_country("GB", 866500, 1));
	/* Other EU member states behave identically to EU/GB */
	TEST_ASSERT_EQUAL(901400, morse_s1g_get_start_freq_for_country("FR", 922000, 4));
	TEST_ASSERT_EQUAL(863000, morse_s1g_get_start_freq_for_country("FR", 866500, 1));
	TEST_ASSERT_EQUAL(901400, morse_s1g_get_start_freq_for_country("DE", 922000, 4));
	TEST_ASSERT_EQUAL(863000, morse_s1g_get_start_freq_for_country("TR", 866500, 1));
	TEST_ASSERT_EQUAL(901400, morse_s1g_get_start_freq_for_country("AD", 922000, 4));
	TEST_ASSERT_EQUAL(863000, morse_s1g_get_start_freq_for_country("UA", 866500, 1));
	/* Get the start frequency for IN */
	TEST_ASSERT_EQUAL(863000, morse_s1g_get_start_freq_for_country("IN", 867500, 1));
	/* Get the start frequency for KR */
	TEST_ASSERT_EQUAL(917000, morse_s1g_get_start_freq_for_country("KR", 922500, 1));
	/* Get the start frequency for SG */
	TEST_ASSERT_EQUAL(902000, morse_s1g_get_start_freq_for_country("SG", 919000, 4));
}

void test_morse_s1g_country_to_global_op_class(void)
{
	TEST_ASSERT_EQUAL(68, morse_s1g_country_to_global_op_class("BR"));
}

/* Tests for morse_s1g_oper_ie_get_prim_ht_freq() */

void test_morse_s1g_oper_ie_get_prim_ht_freq_default(void)
{
	struct ieee80211_s1g_operation oper;

	/* op_class 2 maps to "US"; use the 2020 IEEE channelization */
	morse_set_channelization_scheme("US", CHANNELIZATION_SCHEME_IEEE80211_2020);

	/* 8 MHz BSS, prim within upper half: s1g_oper_ch=44, s1g_primary_ch=37 ->
	 * HT 149 -> 5745 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 44, .s1g_primary_ch = 37,
	};
	TEST_ASSERT_EQUAL(5745, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 2 MHz BSS in the 130 MHz region: s1g_oper_ch=2, s1g_primary_ch=1 -> HT 132 -> 5660 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 2, .s1g_primary_ch = 1,
	};
	TEST_ASSERT_EQUAL(5660, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 8 MHz BSS spanning UNII-1: s1g_oper_ch=12, s1g_primary_ch=5 -> HT 36 -> 5180 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 12, .s1g_primary_ch = 5,
	};
	TEST_ASSERT_EQUAL(5180, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 2 MHz BSS at top of UNII-1: s1g_oper_ch=19, s1g_primary_ch=19 -> HT 64 -> 5320 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 19, .s1g_primary_ch = 19,
	};
	TEST_ASSERT_EQUAL(5320, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 2 MHz BSS at top of US S1G band: s1g_oper_ch=51, s1g_primary_ch=51 ->
	 * HT 177 -> 5885 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 51, .s1g_primary_ch = 51,
	};
	TEST_ASSERT_EQUAL(5885, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 16 MHz BSS in UNII-2A: s1g_oper_ch=28, s1g_primary_ch=21 -> HT 100 -> 5500 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 28, .s1g_primary_ch = 21,
	};
	TEST_ASSERT_EQUAL(5500, morse_s1g_oper_ie_get_prim_ht_freq(&oper));
}

void test_morse_s1g_oper_ie_get_prim_ht_freq_jp(void)
{
	struct ieee80211_s1g_operation oper;

	/* op_class 8 maps to "JP" */
	morse_set_s1g_ht_chan_pairs("JP");

	/* 8 MHz BSS low end: s1g_oper_ch=36, s1g_primary_ch=13 -> HT 36 -> 5180 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 8, .s1g_oper_ch = 36, .s1g_primary_ch = 13,
	};
	TEST_ASSERT_EQUAL(5180, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 8 MHz BSS high end: s1g_oper_ch=38, s1g_primary_ch=21 -> HT 64 -> 5320 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 8, .s1g_oper_ch = 38, .s1g_primary_ch = 21,
	};
	TEST_ASSERT_EQUAL(5320, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 4 MHz BSS mid range: s1g_oper_ch=6, s1g_primary_ch=17 -> HT 44 -> 5220 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 8, .s1g_oper_ch = 6, .s1g_primary_ch = 17,
	};
	TEST_ASSERT_EQUAL(5220, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 10, .s1g_oper_ch = 4, .s1g_primary_ch = 4,
	};
	TEST_ASSERT_EQUAL(5270, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 10, .s1g_oper_ch = 8, .s1g_primary_ch = 8,
	};
	TEST_ASSERT_EQUAL(5310, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 4 MHz BSS (op_class 8), 2 MHz primary lower half (ch4): s1g_oper_ch=38, s1g_primary_ch=4
	 * -> HT 54 -> 5270 MHz (was 5330 MHz without fix) */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 8, .s1g_oper_ch = 38, .s1g_primary_ch = 4,
	};
	TEST_ASSERT_EQUAL(5270, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 4 MHz BSS (op_class 8), 2 MHz primary upper half (ch8): s1g_oper_ch=38, s1g_primary_ch=8
	 * -> HT 62 -> 5310 MHz (was 5370 MHz without fix) */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 8, .s1g_oper_ch = 38, .s1g_primary_ch = 8,
	};
	TEST_ASSERT_EQUAL(5310, morse_s1g_oper_ie_get_prim_ht_freq(&oper));
}

void test_morse_s1g_oper_ie_get_prim_ht_freq_au(void)
{
	struct ieee80211_s1g_operation oper;

	/* op_class 22 maps to "AU"; must use REVmf channelization */
	morse_set_channelization_scheme("AU", CHANNELIZATION_SCHEME_IEEE80211_REVMF);

	/* 4 MHz BSS: s1g_oper_ch=41, s1g_primary_ch=40 -> HT 60 -> 5300 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 22, .s1g_oper_ch = 41, .s1g_primary_ch = 40,
	};
	TEST_ASSERT_EQUAL(5300, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 2 MHz BSS: s1g_oper_ch=42, s1g_primary_ch=42 -> HT 64 -> 5320 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 22, .s1g_oper_ch = 42, .s1g_primary_ch = 42,
	};
	TEST_ASSERT_EQUAL(5320, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* Proposed AU higher channels: s1g_oper_ch=51, s1g_primary_ch=32 -> HT 149 -> 5745 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 22, .s1g_oper_ch = 51, .s1g_primary_ch = 32,
	};
	TEST_ASSERT_EQUAL(5745, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* s1g_oper_ch=59, s1g_primary_ch=46 -> HT 177 -> 5885 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 22, .s1g_oper_ch = 59, .s1g_primary_ch = 46,
	};
	TEST_ASSERT_EQUAL(5885, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* Invalid AU channel combination (no mapping exists) -> MORSE_S1G_RETURN_ERROR */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 22, .s1g_oper_ch = 60, .s1g_primary_ch = 44,
	};
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_oper_ie_get_prim_ht_freq(&oper));
}

void test_morse_s1g_oper_ie_get_prim_ht_freq_au_2020(void)
{
	struct ieee80211_s1g_operation oper;

	/* 2 MHz BSS (op_class 23), 1 MHz lower primary: s1g_oper_ch=30, s1g_primary_ch=29
	 * -> HT116 -> 5580 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 23, .s1g_oper_ch = 30, .s1g_primary_ch = 29,
	};
	TEST_ASSERT_EQUAL(5580, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 2 MHz BSS (op_class 23), 1 MHz upper primary: s1g_oper_ch=30, s1g_primary_ch=31
	 * -> HT120 -> 5600 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 23, .s1g_oper_ch = 30, .s1g_primary_ch = 31,
	};
	TEST_ASSERT_EQUAL(5600, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 2 MHz BSS (op_class 23), full-width 2 MHz primary: op == prim
	 * -> HT118 -> 5590 MHz. */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 23, .s1g_oper_ch = 30, .s1g_primary_ch = 30,
	};
	TEST_ASSERT_EQUAL(5590, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 4 MHz BSS (op_class 24), 1 MHz primary: s1g_oper_ch=40, s1g_primary_ch=39
	 * -> HT153 -> 5765 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 24, .s1g_oper_ch = 40, .s1g_primary_ch = 39,
	};
	TEST_ASSERT_EQUAL(5765, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 4 MHz BSS (op_class 24), 1 MHz primary: s1g_oper_ch=40, s1g_primary_ch=41
	 * -> HT157 -> 5785 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 24, .s1g_oper_ch = 40, .s1g_primary_ch = 41,
	};
	TEST_ASSERT_EQUAL(5785, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 8 MHz BSS (op_class 25), 1 MHz primary: s1g_oper_ch=44, s1g_primary_ch=43
	 * -> HT161 -> 5805 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 25, .s1g_oper_ch = 44, .s1g_primary_ch = 43,
	};
	TEST_ASSERT_EQUAL(5805, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* 8 MHz BSS (op_class 25), 1 MHz primary on the upper side: s1g_oper_ch=44,
	 * s1g_primary_ch=47 -> HT169 -> 5845 MHz */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 25, .s1g_oper_ch = 44, .s1g_primary_ch = 47,
	};
	TEST_ASSERT_EQUAL(5845, morse_s1g_oper_ie_get_prim_ht_freq(&oper));
}

void test_morse_s1g_oper_ie_get_prim_ht_freq_errors(void)
{
	struct ieee80211_s1g_operation oper;

	/* NULL pointer must return MORSE_S1G_RETURN_ERROR */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_oper_ie_get_prim_ht_freq(NULL));

	/* op_class 0 is not a valid S1G local op-class */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 0, .s1g_oper_ch = 44, .s1g_primary_ch = 37,
	};
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* op_class 5 (16 MHz) is unsupported */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 5, .s1g_oper_ch = 44, .s1g_primary_ch = 37,
	};
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_oper_ie_get_prim_ht_freq(&oper));

	/* op_class 13 is unknown */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 13, .s1g_oper_ch = 44, .s1g_primary_ch = 37,
	};
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_oper_ie_get_prim_ht_freq(&oper));
}

/* Tests for morse_s1g_conf_get_prim_ht_freq() */

/*
 * Construct a minimal hostapd_config suitable for use with
 * morse_s1g_conf_get_prim_ht_freq().
 *
 * Mirrors what morse_validate_ht_channel_with_idx() sets up when
 * configured as a 2 MHz operating channel (HT40, 1 MHz primary).
 *
 * @ht_prim_chan:     HT channel number of the 1 MHz primary sub-channel.
 *                   This becomes conf.channel.
 * @secondary:        +1 for HT40+, -1 for HT40-.
 * @prim_1mhz_index: conf->s1g_prim_1mhz_chan_index.
 * @country:          2-char ISO country code.
 */
static struct hostapd_config make_conf_2mhz(int ht_prim_chan,
					    int secondary,
					    int prim_1mhz_index,
					    const char *country)
{
	struct hostapd_config conf;

	os_memset(&conf, 0, sizeof(conf));
	conf.channel = ht_prim_chan;
	conf.secondary_channel = secondary;
	conf.ieee80211n = 1;
	conf.ieee80211ac = 1;
	conf.vht_oper_chwidth = CHANWIDTH_USE_HT;
	conf.s1g_prim_chwidth = S1G_PRIM_CHWIDTH_1;
	conf.s1g_prim_1mhz_chan_index = prim_1mhz_index;
	os_strlcpy(conf.op_country, country, sizeof(conf.op_country));
	return conf;
}

/*
 * Construct a minimal hostapd_config for a 2 MHz operating channel with a
 * full-width 2 MHz primary (S1G_PRIM_CHWIDTH_2), i.e. no narrower 1 MHz
 * primary sub-channel. conf->channel is the HT40 control channel.
 */
static struct hostapd_config make_conf_2mhz_full_prim(int ht_ctrl_chan,
						       int secondary,
						       int prim_1mhz_index,
						       const char *country)
{
	struct hostapd_config conf;

	os_memset(&conf, 0, sizeof(conf));
	conf.channel = ht_ctrl_chan;
	conf.secondary_channel = secondary;
	conf.ieee80211n = 1;
	conf.ieee80211ac = 1;
	conf.vht_oper_chwidth = CHANWIDTH_USE_HT;
	conf.s1g_prim_chwidth = S1G_PRIM_CHWIDTH_2;
	conf.s1g_prim_1mhz_chan_index = prim_1mhz_index;
	os_strlcpy(conf.op_country, country, sizeof(conf.op_country));
	return conf;
}

/*
 * Construct a minimal hostapd_config for a 4 MHz operating channel
 * (VHT80, 2 MHz primary).
 */
static struct hostapd_config make_conf_4mhz_2mprim(int ht_prim_chan,
						    int secondary,
						    int prim_1mhz_index,
						    const char *country)
{
	struct hostapd_config conf;

	os_memset(&conf, 0, sizeof(conf));
	conf.channel = ht_prim_chan;
	conf.secondary_channel = secondary;
	conf.ieee80211n = 1;
	conf.ieee80211ac = 1;
	conf.vht_oper_chwidth = CHANWIDTH_80MHZ;
	conf.s1g_prim_chwidth = S1G_PRIM_CHWIDTH_2;
	conf.s1g_prim_1mhz_chan_index = prim_1mhz_index;
	os_strlcpy(conf.op_country, country, sizeof(conf.op_country));
	return conf;
}

void test_morse_s1g_conf_get_prim_ht_freq_null(void)
{
	/* NULL must not crash and must return MORSE_S1G_RETURN_ERROR */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_conf_get_prim_ht_freq(NULL));
}

void test_morse_s1g_conf_get_prim_ht_freq_1mhz_primary_us(void)
{
	struct hostapd_config conf;

	morse_set_channelization_scheme("US", CHANNELIZATION_SCHEME_IEEE80211_2020);

	/* 2 MHz operating BSS, lower 1 MHz primary (index 0):
	 * S1G op_ch=2, prim_1MHz_ch=1 -> HT 132 -> 5660 MHz
	 * conf->channel is the 1 MHz primary HT channel (132).
	 */
	conf = make_conf_2mhz(132, 1, 0, "US");
	TEST_ASSERT_EQUAL(5660, morse_s1g_conf_get_prim_ht_freq(&conf));

	/* 2 MHz operating BSS, upper 1 MHz primary (index 1):
	 * S1G op_ch=2, prim_1MHz_ch=3 -> HT 136 -> 5680 MHz
	 */
	conf = make_conf_2mhz(136, -1, 1, "US");
	TEST_ASSERT_EQUAL(5680, morse_s1g_conf_get_prim_ht_freq(&conf));
}

void test_morse_s1g_conf_get_prim_ht_freq_2mhz_primary_us(void)
{
	struct hostapd_config conf;
	struct ieee80211_s1g_operation oper;
	int conf_result, ie_result;

	morse_set_channelization_scheme("US", CHANNELIZATION_SCHEME_IEEE80211_2020);

	/* 4 MHz operating BSS with 2 MHz primary (S1G_PRIM_CHWIDTH_2).
	 * S1G op_ch=8 (HT center 42), lower 2 MHz primary at S1G ch 6 (HT 38 -> 5190).
	 * conf->channel is the 1 MHz sub-channel within the 2 MHz primary: HT 36.
	 */
	conf = make_conf_4mhz_2mprim(36, 1, 0, "US");
	TEST_ASSERT_EQUAL(5190, morse_s1g_conf_get_prim_ht_freq(&conf));

	/* Cross-validate: the matching S1G Operation IE must yield the same freq */
	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 8, .s1g_primary_ch = 6,
	};
	ie_result = morse_s1g_oper_ie_get_prim_ht_freq(&oper);
	conf_result = morse_s1g_conf_get_prim_ht_freq(&conf);
	TEST_ASSERT_EQUAL(ie_result, conf_result);

	/* Upper 2 MHz primary of the same 4 MHz BSS (index 2, S1G ch 10 -> HT 46 -> 5230) */
	conf = make_conf_4mhz_2mprim(44, 1, 2, "US");
	TEST_ASSERT_EQUAL(5230, morse_s1g_conf_get_prim_ht_freq(&conf));

	oper = (struct ieee80211_s1g_operation){
		.s1g_oper_class = 2, .s1g_oper_ch = 8, .s1g_primary_ch = 10,
	};
	ie_result = morse_s1g_oper_ie_get_prim_ht_freq(&oper);
	conf_result = morse_s1g_conf_get_prim_ht_freq(&conf);
	TEST_ASSERT_EQUAL(ie_result, conf_result);
}

void test_morse_s1g_conf_get_prim_ht_freq_jp(void)
{
	struct hostapd_config conf;

	morse_set_s1g_ht_chan_pairs("JP");

	/* S1G chan 4 is one of JP's overlapping channels (see s1g_overlap_chan_jp).
	 * With a full-width 2 MHz primary, the primary IS the operating channel
	 * (prim_ch == op_ch == 4), so no overlap-position offset applies:
	 * HT 54 -> 5270 MHz.
	 */
	conf = make_conf_2mhz_full_prim(52, 1, 0, "JP");
	TEST_ASSERT_EQUAL(5270, morse_s1g_conf_get_prim_ht_freq(&conf));

	/* S1G chan 8, the other overlapping channel in this op class: HT 62 -> 5310 MHz. */
	conf = make_conf_2mhz_full_prim(60, -1, 0, "JP");
	TEST_ASSERT_EQUAL(5310, morse_s1g_conf_get_prim_ht_freq(&conf));

	/* S1G chan 38 (also in s1g_overlap_chan_jp), 4 MHz operating channel with a
	 * narrower 2 MHz primary at index 1: the primary (S1G chan 4) is a 2 MHz
	 * channel, which already maps within chan 38's 5 GHz block, so the overlap
	 * offset (only for 1 MHz primaries) doesn't apply: HT 54 -> 5270 MHz.
	 */
	conf = make_conf_4mhz_2mprim(56, 1, 1, "JP");
	TEST_ASSERT_EQUAL(5270, morse_s1g_conf_get_prim_ht_freq(&conf));
}

/* Tests for int_array_del() */

void test_int_array_del_middle(void)
{
	int *arr = NULL;

	/* Build [1, 2, 3] then delete 2 → [1, 3] */
	int_array_add_unique(&arr, 1);
	int_array_add_unique(&arr, 2);
	int_array_add_unique(&arr, 3);
	int_array_del(&arr, 2);
	TEST_ASSERT_EQUAL(2, int_array_len(arr));
	TEST_ASSERT_EQUAL(1, arr[0]);
	TEST_ASSERT_EQUAL(3, arr[1]);
	TEST_ASSERT_EQUAL(0, arr[2]);
	os_free(arr);
}

void test_int_array_del_only_element(void)
{
	int *arr = NULL;

	/* Build [5] then delete 5 → [] */
	int_array_add_unique(&arr, 5);
	int_array_del(&arr, 5);
	TEST_ASSERT_EQUAL(0, int_array_len(arr));
	TEST_ASSERT_EQUAL(0, arr[0]);
	os_free(arr);
}

void test_int_array_del_absent(void)
{
	int *arr = NULL;

	/* Delete a value not in the array — array should be unchanged */
	int_array_add_unique(&arr, 10);
	int_array_add_unique(&arr, 20);
	int_array_del(&arr, 99);
	TEST_ASSERT_EQUAL(2, int_array_len(arr));
	TEST_ASSERT_EQUAL(10, arr[0]);
	TEST_ASSERT_EQUAL(20, arr[1]);
	TEST_ASSERT_EQUAL(0, arr[2]);
	os_free(arr);
}

void test_int_array_del_null(void)
{
	int *arr = NULL;

	/* Must not crash */
	int_array_del(NULL, 42);
	int_array_del(&arr, 42);
}

void test_int_array_del_first_and_last(void)
{
	int *arr = NULL;

	/* Build [1, 2, 3, 4] - delete first element */
	int_array_add_unique(&arr, 1);
	int_array_add_unique(&arr, 2);
	int_array_add_unique(&arr, 3);
	int_array_add_unique(&arr, 4);
	int_array_del(&arr, 1);
	TEST_ASSERT_EQUAL(3, int_array_len(arr));
	TEST_ASSERT_EQUAL(2, arr[0]);
	TEST_ASSERT_EQUAL(3, arr[1]);
	TEST_ASSERT_EQUAL(4, arr[2]);
	TEST_ASSERT_EQUAL(0, arr[3]);

	/* Delete last element → [2, 3] */
	int_array_del(&arr, 4);
	TEST_ASSERT_EQUAL(2, int_array_len(arr));
	TEST_ASSERT_EQUAL(2, arr[0]);
	TEST_ASSERT_EQUAL(3, arr[1]);
	TEST_ASSERT_EQUAL(0, arr[2]);
	os_free(arr);
}

/* Class 6 is shared by EU/GB and IN, IN only gets the upper three channels */
void test_morse_s1g_op_class_has_channel(void)
{
	const struct ah_class *class = NULL;

	TEST_ASSERT_EQUAL(OP_CLASS_S1G_LOCAL, morse_s1g_op_class_valid(6, &class));
	TEST_ASSERT_NOT_NULL(class);

	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "EU", 1));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "EU", 3));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "EU", 5));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "EU", 9));

	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "IN", 1));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "IN", 3));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "IN", 5));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "IN", 9));

	/* no country means the class default */
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, NULL, 1));

	/* channels the class does not have, and out of range */
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "EU", 2));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "EU", 11));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "EU", S1G_CHAN_MIN - 1));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "EU", S1G_CHAN_MAX + 1));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(NULL, "EU", 1));
}

/* Only the proprietary JP850 classes require the Morse vendor IE */
void test_morse_s1g_op_class_requires_morse_vendor_ie(void)
{
	TEST_ASSERT_TRUE(morse_s1g_op_class_requires_morse_vendor_ie(195));
	TEST_ASSERT_TRUE(morse_s1g_op_class_requires_morse_vendor_ie(196));
	TEST_ASSERT_FALSE(morse_s1g_op_class_requires_morse_vendor_ie(194));
	TEST_ASSERT_FALSE(morse_s1g_op_class_requires_morse_vendor_ie(197));
	TEST_ASSERT_FALSE(morse_s1g_op_class_requires_morse_vendor_ie(8));
	TEST_ASSERT_FALSE(morse_s1g_op_class_requires_morse_vendor_ie(0));
}

/* JP850 channels 94-96 map to 5GHz 149/151/153 */
void test_morse_jp850_channel_mapping(void)
{
	TEST_ASSERT_EQUAL(149, morse_s1g_chan_to_ht_chan(94));
	TEST_ASSERT_EQUAL(151, morse_s1g_chan_to_ht_chan(95));
	TEST_ASSERT_EQUAL(153, morse_s1g_chan_to_ht_chan(96));

	TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(94));
	TEST_ASSERT_EQUAL(2, morse_s1g_chan_to_bw(95));
	TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(96));

	TEST_ASSERT_EQUAL(94, morse_ht_chan_to_s1g_chan(149));
	TEST_ASSERT_EQUAL(95, morse_ht_chan_to_s1g_chan(151));
	TEST_ASSERT_EQUAL(96, morse_ht_chan_to_s1g_chan(153));

	TEST_ASSERT_EQUAL(94, morse_ht_freq_to_s1g_chan(5745, "JP"));
	TEST_ASSERT_EQUAL(95, morse_ht_freq_to_s1g_chan(5755, "JP"));
	TEST_ASSERT_EQUAL(96, morse_ht_freq_to_s1g_chan(5765, "JP"));

	TEST_ASSERT_EQUAL(847000, morse_cc_ht_freq_to_s1g_freq("JP", 5745));
	TEST_ASSERT_EQUAL(847500, morse_cc_ht_freq_to_s1g_freq("JP", 5755));
	TEST_ASSERT_EQUAL(848000, morse_cc_ht_freq_to_s1g_freq("JP", 5765));

	/* no other regulatory gains these channels */
	morse_set_s1g_ht_chan_pairs("US");
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(94));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(95));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(96));
	morse_set_s1g_ht_chan_pairs("JP");
}

/* 195 holds the 1MHz channels, 196 the 2MHz one */
void test_morse_jp850_op_classes(void)
{
	const struct ah_class *class = NULL;

	TEST_ASSERT_EQUAL(OP_CLASS_S1G_LOCAL, morse_s1g_op_class_valid(195, &class));
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(195, class->global_op_class);
	TEST_ASSERT_EQUAL(IEEE80211_CHAN_1MHZ, class->s1g_width);
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "JP", 94));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "JP", 95));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "JP", 96));
	TEST_ASSERT_EQUAL(94, morse_s1g_op_class_first_chan(195));

	TEST_ASSERT_EQUAL(OP_CLASS_S1G_LOCAL, morse_s1g_op_class_valid(196, &class));
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(196, class->global_op_class);
	TEST_ASSERT_EQUAL(IEEE80211_CHAN_2MHZ, class->s1g_width);
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "JP", 94));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "JP", 95));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "JP", 96));
	TEST_ASSERT_EQUAL(95, morse_s1g_op_class_first_chan(196));

	/* nothing above the JP850 channels is valid */
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "JP", S1G_CHAN_MAX + 1));

	/* channel + width must resolve back to the JP850 class */
	class = morse_s1g_ch_to_op_class(1, "JP", 94, false);
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(195, class->s1g_op_class);
	class = morse_s1g_ch_to_op_class(2, "JP", 95, false);
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(196, class->s1g_op_class);
	class = morse_s1g_ch_to_op_class(1, "JP", 96, false);
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(195, class->s1g_op_class);
}

/* 2MHz channel 95 derives primaries 94 and 96, not the 920MHz offsets */
void test_morse_jp850_primary_channel(void)
{
	TEST_ASSERT_EQUAL(94, morse_cc_get_primary_s1g_channel(2, 1, 95, 0, "JP"));
	TEST_ASSERT_EQUAL(96, morse_cc_get_primary_s1g_channel(2, 1, 95, 1, "JP"));
	TEST_ASSERT_EQUAL(95, morse_cc_get_primary_s1g_channel(2, 2, 95, 0, "JP"));
	TEST_ASSERT_EQUAL(94, morse_cc_get_primary_s1g_channel(1, 1, 94, 0, "JP"));
	TEST_ASSERT_EQUAL(96, morse_cc_get_primary_s1g_channel(1, 1, 96, 0, "JP"));

	/* the 920MHz channels are unchanged */
	TEST_ASSERT_EQUAL(13, morse_cc_get_primary_s1g_channel(2, 1, 2, 0, "JP"));
	TEST_ASSERT_EQUAL(15, morse_cc_get_primary_s1g_channel(2, 1, 2, 1, "JP"));
	TEST_ASSERT_EQUAL(21, morse_cc_get_primary_s1g_channel(2, 1, 8, 1, "JP"));
	TEST_ASSERT_EQUAL(13, morse_cc_get_primary_s1g_channel(4, 1, 36, 0, "JP"));
}

/* JP850 has its own start frequency */
void test_morse_jp850_start_freq(void)
{
	TEST_ASSERT_EQUAL(800000, morse_s1g_get_start_freq_for_country("JP", 847000, 1));
	TEST_ASSERT_EQUAL(800000, morse_s1g_get_start_freq_for_country("JP", 847500, 2));
	TEST_ASSERT_EQUAL(800000, morse_s1g_get_start_freq_for_country("JP", 848000, 1));

	/* the 920MHz band is unaffected */
	TEST_ASSERT_EQUAL(916500, morse_s1g_get_start_freq_for_country("JP", 921000, 1));
	TEST_ASSERT_EQUAL(922500, morse_s1g_get_start_freq_for_country("JP", 923500, 2));
	TEST_ASSERT_EQUAL(906500, morse_s1g_get_start_freq_for_country("JP", 924500, 4));
}


/* TW channels 162-168 map to 5GHz 36-48 */
void test_morse_tw_channel_mapping(void)
{
	morse_set_s1g_ht_chan_pairs("TW");

	TEST_ASSERT_EQUAL(36, morse_s1g_chan_to_ht_chan(162));
	TEST_ASSERT_EQUAL(38, morse_s1g_chan_to_ht_chan(163));
	TEST_ASSERT_EQUAL(40, morse_s1g_chan_to_ht_chan(164));
	TEST_ASSERT_EQUAL(42, morse_s1g_chan_to_ht_chan(165));
	TEST_ASSERT_EQUAL(44, morse_s1g_chan_to_ht_chan(166));
	TEST_ASSERT_EQUAL(46, morse_s1g_chan_to_ht_chan(167));
	TEST_ASSERT_EQUAL(48, morse_s1g_chan_to_ht_chan(168));

	TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(162));
	TEST_ASSERT_EQUAL(2, morse_s1g_chan_to_bw(163));
	TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(164));
	TEST_ASSERT_EQUAL(4, morse_s1g_chan_to_bw(165));
	TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(166));
	TEST_ASSERT_EQUAL(2, morse_s1g_chan_to_bw(167));
	TEST_ASSERT_EQUAL(1, morse_s1g_chan_to_bw(168));

	TEST_ASSERT_EQUAL(162, morse_ht_chan_to_s1g_chan(36));
	TEST_ASSERT_EQUAL(163, morse_ht_chan_to_s1g_chan(38));
	TEST_ASSERT_EQUAL(165, morse_ht_chan_to_s1g_chan(42));
	TEST_ASSERT_EQUAL(168, morse_ht_chan_to_s1g_chan(48));

	TEST_ASSERT_EQUAL(162, morse_ht_freq_to_s1g_chan(5180, "TW"));
	TEST_ASSERT_EQUAL(165, morse_ht_freq_to_s1g_chan(5210, "TW"));
	TEST_ASSERT_EQUAL(168, morse_ht_freq_to_s1g_chan(5240, "TW"));

	TEST_ASSERT_EQUAL(921000, morse_cc_ht_freq_to_s1g_freq("TW", 5180));
	TEST_ASSERT_EQUAL(921500, morse_cc_ht_freq_to_s1g_freq("TW", 5190));
	TEST_ASSERT_EQUAL(922500, morse_cc_ht_freq_to_s1g_freq("TW", 5210));
	TEST_ASSERT_EQUAL(924000, morse_cc_ht_freq_to_s1g_freq("TW", 5240));

	/* only 162-168 are mapped */
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(37));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(161));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(S1G_CHAN_MAX + 1));

	/* no other regulatory gains these channels */
	morse_set_s1g_ht_chan_pairs("US");
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(162));
	TEST_ASSERT_EQUAL(MORSE_S1G_RETURN_ERROR, morse_s1g_chan_to_ht_chan(168));
	morse_set_s1g_ht_chan_pairs("TW");
}

/* 32/33/34 hold the 1/2/4MHz channels, global classes 54/55/56 */
void test_morse_tw_op_classes(void)
{
	const struct ah_class *class = NULL;

	TEST_ASSERT_EQUAL(OP_CLASS_S1G_LOCAL, morse_s1g_op_class_valid(32, &class));
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(54, class->global_op_class);
	TEST_ASSERT_EQUAL(IEEE80211_CHAN_1MHZ, class->s1g_width);
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "TW", 162));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "TW", 168));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "TW", 163));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "TW", 165));
	TEST_ASSERT_EQUAL(162, morse_s1g_op_class_first_chan(32));

	TEST_ASSERT_EQUAL(OP_CLASS_S1G_LOCAL, morse_s1g_op_class_valid(33, &class));
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(55, class->global_op_class);
	TEST_ASSERT_EQUAL(IEEE80211_CHAN_2MHZ, class->s1g_width);
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "TW", 163));
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "TW", 167));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "TW", 165));
	TEST_ASSERT_EQUAL(163, morse_s1g_op_class_first_chan(33));

	TEST_ASSERT_EQUAL(OP_CLASS_S1G_LOCAL, morse_s1g_op_class_valid(34, &class));
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(56, class->global_op_class);
	TEST_ASSERT_EQUAL(IEEE80211_CHAN_4MHZ, class->s1g_width);
	TEST_ASSERT_TRUE(morse_s1g_op_class_has_channel(class, "TW", 165));
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "TW", 162));
	TEST_ASSERT_EQUAL(165, morse_s1g_op_class_first_chan(34));

	/* nothing above the TW channels is valid */
	TEST_ASSERT_FALSE(morse_s1g_op_class_has_channel(class, "TW", S1G_CHAN_MAX + 1));

	/* channel + width must resolve back to the TW class */
	class = morse_s1g_ch_to_op_class(1, "TW", 162, false);
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(32, class->s1g_op_class);
	class = morse_s1g_ch_to_op_class(2, "TW", 163, false);
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(33, class->s1g_op_class);
	class = morse_s1g_ch_to_op_class(4, "TW", 165, false);
	TEST_ASSERT_NOT_NULL(class);
	TEST_ASSERT_EQUAL(34, class->s1g_op_class);

	/* the TW classes do not resolve for other countries */
	TEST_ASSERT_NULL(morse_s1g_ch_to_op_class(1, "US", 162, false));
}

void test_morse_tw_primary_channel(void)
{
	TEST_ASSERT_EQUAL(162, morse_cc_get_primary_s1g_channel(4, 1, 165, 0, "TW"));
	TEST_ASSERT_EQUAL(164, morse_cc_get_primary_s1g_channel(4, 1, 165, 1, "TW"));
	TEST_ASSERT_EQUAL(166, morse_cc_get_primary_s1g_channel(4, 1, 165, 2, "TW"));
	TEST_ASSERT_EQUAL(168, morse_cc_get_primary_s1g_channel(4, 1, 165, 3, "TW"));
	TEST_ASSERT_EQUAL(163, morse_cc_get_primary_s1g_channel(4, 2, 165, 0, "TW"));
	TEST_ASSERT_EQUAL(167, morse_cc_get_primary_s1g_channel(4, 2, 165, 2, "TW"));
	TEST_ASSERT_EQUAL(162, morse_cc_get_primary_s1g_channel(2, 1, 163, 0, "TW"));
	TEST_ASSERT_EQUAL(164, morse_cc_get_primary_s1g_channel(2, 1, 163, 1, "TW"));
	TEST_ASSERT_EQUAL(166, morse_cc_get_primary_s1g_channel(2, 1, 167, 0, "TW"));
	TEST_ASSERT_EQUAL(168, morse_cc_get_primary_s1g_channel(2, 1, 167, 1, "TW"));
	TEST_ASSERT_EQUAL(162, morse_cc_get_primary_s1g_channel(1, 1, 162, 0, "TW"));
}

/* TW has its own start frequency, below every other regulatory */
void test_morse_tw_start_freq(void)
{
	TEST_ASSERT_EQUAL(840000, morse_s1g_get_start_freq_for_country("TW", 921000, 1));
	TEST_ASSERT_EQUAL(840000, morse_s1g_get_start_freq_for_country("TW", 921500, 2));
	TEST_ASSERT_EQUAL(840000, morse_s1g_get_start_freq_for_country("TW", 922500, 4));
	TEST_ASSERT_EQUAL(840000, morse_s1g_get_start_freq_for_country("TW", 924000, 1));
	TEST_ASSERT_EQUAL(921000, morse_s1g_get_first_center_freq_for_country("TW"));
}

int main(void)
{
	UNITY_BEGIN();

	RUN_TEST(test_morse_s1g_op_class_has_channel);

	/* Test the default channel map (US/CA etc)*/
	morse_set_channelization_scheme("US", CHANNELIZATION_SCHEME_IEEE80211_2020);
	RUN_TEST(verify_chan_pairs_default);
	RUN_TEST(test_morse_ht_chan_to_s1g_chan_default);
	RUN_TEST(test_morse_ht_freq_to_s1g_chan_default);
	RUN_TEST(test_morse_s1g_chan_to_ht_chan_default);
	RUN_TEST(test_morse_s1g_chan_to_bw_default);
	RUN_TEST(test_morse_s1g_oper_class_chan_to_freq_default);
	RUN_TEST(test_morse_s1g_op_class_ht_chan_to_s1g_freq_default);
	RUN_TEST(test_morse_s1g_op_class_ht_freq_to_s1g_freq_default);
	RUN_TEST(test_morse_cc_ht_freq_to_s1g_freq_default);
	RUN_TEST(test_morse_s1g_chan_to_ht20_prim_chan_default);
	RUN_TEST(test_morse_s1g_oper_ie_get_prim_ht_freq_default);

	/* Test the BR channel map */
	morse_set_s1g_ht_chan_pairs("BR");
	RUN_TEST(verify_chan_pairs_default);
	RUN_TEST(test_morse_ht_chan_to_s1g_chan_default);
	RUN_TEST(test_morse_ht_freq_to_s1g_chan_default);
	RUN_TEST(test_morse_s1g_chan_to_ht_chan_default);
	RUN_TEST(test_morse_s1g_chan_to_bw_default);
	RUN_TEST(test_morse_s1g_oper_class_chan_to_freq_default);
	RUN_TEST(test_morse_s1g_op_class_ht_chan_to_s1g_freq_default);
	RUN_TEST(test_morse_s1g_op_class_ht_freq_to_s1g_freq_default);
	RUN_TEST(test_morse_cc_ht_freq_to_s1g_freq_default);
	RUN_TEST(test_morse_s1g_chan_to_ht20_prim_chan_default);
	RUN_TEST(test_morse_s1g_chan_to_ht20_prim_chan_default);
	RUN_TEST(test_morse_s1g_country_to_global_op_class);

	/* Test alternate channel map for JP */
	morse_set_s1g_ht_chan_pairs("JP");
	RUN_TEST(verify_chan_pairs_jp);
	RUN_TEST(test_morse_ht_freq_to_s1g_chan_jp);
	RUN_TEST(test_morse_s1g_chan_to_ht_chan_jp);
	RUN_TEST(test_morse_s1g_chan_to_bw_jp);
	RUN_TEST(test_morse_s1g_oper_class_chan_to_freq_jp);
	RUN_TEST(test_morse_s1g_op_class_ht_chan_to_s1g_freq_jp);
	RUN_TEST(test_morse_s1g_op_class_ht_freq_to_s1g_freq_jp);
	RUN_TEST(test_morse_cc_ht_freq_to_s1g_freq_jp);
	RUN_TEST(test_morse_s1g_chan_to_ht20_prim_chan_jp);
	RUN_TEST(test_morse_ht_chan_offset_jp);
	RUN_TEST(test_morse_s1g_oper_ie_get_prim_ht_freq_jp);

	/* Test alternate channel map for KR */
	morse_set_s1g_ht_chan_pairs("KR");
	RUN_TEST(verify_chan_pairs_kr);
	RUN_TEST(test_morse_s1g_op_class_ht_chan_to_s1g_freq_kr);
	RUN_TEST(test_morse_s1g_op_class_ht_freq_to_s1g_freq_kr);
	RUN_TEST(test_morse_cc_ht_freq_to_s1g_freq_kr);

	RUN_TEST(test_morse_ht_chan_to_ht_chan_center);
	RUN_TEST(test_morse_ht_center_chan_to_ht_chan);
	RUN_TEST(test_morse_s1g_oper_class_to_ch_width);
	RUN_TEST(test_morse_s1g_oper_class_to_country);
	RUN_TEST(test_morse_s1g_op_class_first_chan);
	RUN_TEST(test_morse_s1g_verify_oper_class_country);
	RUN_TEST(test_morse_s1g_verify_oper_class_country_channel);
	RUN_TEST(test_morse_cc_verify_get_primary_s1g_channel);
	RUN_TEST(test_morse_cc_get_sec_channel_offset);
	RUN_TEST(test_morse_s1g_get_start_freq_for_country);

	/* Test the AU channel map as per 802.11-REVmf channelization */
	morse_set_channelization_scheme("AU", CHANNELIZATION_SCHEME_IEEE80211_REVMF);
	RUN_TEST(verify_chan_pairs_au);
	RUN_TEST(test_morse_ht_chan_to_s1g_chan_au);
	RUN_TEST(test_morse_ht_freq_to_s1g_chan_au);
	RUN_TEST(test_morse_s1g_chan_to_ht_chan_au);
	RUN_TEST(test_morse_s1g_chan_to_bw_au);
	RUN_TEST(test_morse_s1g_oper_class_chan_to_freq_au);
	RUN_TEST(test_morse_s1g_op_class_ht_chan_to_s1g_freq_au);
	RUN_TEST(test_morse_s1g_op_class_ht_freq_to_s1g_freq_au);
	RUN_TEST(test_morse_cc_ht_freq_to_s1g_freq_au);
	RUN_TEST(test_morse_s1g_chan_to_ht20_prim_chan_au);
	RUN_TEST(test_morse_ht_chan_offset_au);
	RUN_TEST(test_morse_s1g_oper_ie_get_prim_ht_freq_au);

	RUN_TEST(test_morse_s1g_oper_ie_get_prim_ht_freq_errors);

	/* Test AU 2020 channelization (IEEE Std 802.11-2020).
	 * Distinct from REVmf: odd-numbered 1 MHz channels (27-51),
	 * no AU disambiguation offset (always returns 0 for 2020 scheme),
	 * and the default HT channel table is used.
	 */
	morse_set_channelization_scheme("AU", CHANNELIZATION_SCHEME_IEEE80211_2020);
	RUN_TEST(test_morse_s1g_oper_ie_get_prim_ht_freq_au_2020);

	RUN_TEST(test_morse_s1g_conf_get_prim_ht_freq_null);
	RUN_TEST(test_morse_s1g_conf_get_prim_ht_freq_1mhz_primary_us);
	RUN_TEST(test_morse_s1g_conf_get_prim_ht_freq_2mhz_primary_us);
	RUN_TEST(test_morse_s1g_conf_get_prim_ht_freq_jp);

	/* JP850, configured the way an AP would */
	morse_ap_configure_channelization("JP", 195);
	RUN_TEST(test_morse_jp850_channel_mapping);
	RUN_TEST(test_morse_jp850_op_classes);
	RUN_TEST(test_morse_jp850_primary_channel);
	RUN_TEST(test_morse_jp850_start_freq);
	RUN_TEST(test_morse_s1g_op_class_requires_morse_vendor_ie);

	/* TW, configured the way an AP would */
	morse_ap_configure_channelization("TW", 32);
	RUN_TEST(verify_chan_pairs_tw);
	RUN_TEST(test_morse_tw_channel_mapping);
	RUN_TEST(test_morse_tw_op_classes);
	RUN_TEST(test_morse_tw_primary_channel);
	RUN_TEST(test_morse_tw_start_freq);

	RUN_TEST(test_int_array_del_middle);
	RUN_TEST(test_int_array_del_only_element);
	RUN_TEST(test_int_array_del_absent);
	RUN_TEST(test_int_array_del_null);
	RUN_TEST(test_int_array_del_first_and_last);

	return UNITY_END();
}
