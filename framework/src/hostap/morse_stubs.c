#include "utils/morse.h"
#include "mmosal.h"

int morse_sta_configure_channelization(struct wpa_supplicant *wpa_s, char *country)
{
    (void)wpa_s;
    (void)country;
    return 0;
}

int morse_ap_configure_channelization(char *country, u8 op_class)
{
    (void)country;
    (void)op_class;
    return 0;
}

bool morse_s1g_op_class_requires_morse_vendor_ie(u8 op_class)
{
    return op_class == MORSE_JP850_1MHZ_OP_CLASS || op_class == MORSE_JP850_2MHZ_OP_CLASS;
}
