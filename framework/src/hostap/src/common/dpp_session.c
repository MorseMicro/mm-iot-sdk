/*
 * DPP session outcome tracking
 * Copyright (c) 2026, Morse Micro
 *
 * This software may be distributed under the terms of the BSD license.
 * See README for more details.
 */

#include "includes.h"

#include "common.h"
#include "common/wpa_ctrl.h"
#include "common/ieee802_11_common.h"
#include "utils/morse.h"
#include "dpp.h"
#include "dpp_session.h"

#ifdef CONFIG_DPP

struct dpp_name_entry {
	const char *slug;
	const char *txt;
};

static const struct dpp_name_entry dpp_method_names[] = {
	[DPP_METHOD_UNKNOWN] = { "unknown", "DPP" },
	[DPP_METHOD_PUSH_BUTTON] = { "push-button", "Push-button" },
	[DPP_METHOD_QR_CODE] = { "qr-code", "QR-code" },
	[DPP_METHOD_NFC] = { "nfc", "NFC" },
	[DPP_METHOD_PKEX] = { "pkex", "PKEX" },
	[DPP_METHOD_CHIRP] = { "chirp", "Presence-announcement" },
	[DPP_METHOD_RECONFIG] = { "reconfig", "Reconfiguration" },
	[DPP_METHOD_TCP] = { "tcp", "Controller" },
};

static const struct dpp_name_entry dpp_role_names[] = {
	[DPP_ROLE_ENROLLEE] = { "enrollee", "enrolment" },
	[DPP_ROLE_CONFIGURATOR] = { "configurator", "configuration" },
};

static const struct dpp_name_entry dpp_stage_names[] = {
	[DPP_STAGE_IDLE] = { "idle", "nothing started" },
	[DPP_STAGE_PB_ANNOUNCE] = { "pb-announce",
				    "push button announcement" },
	[DPP_STAGE_PB_PEER_FOUND] = { "pb-peer-found",
				      "push button peer discovered" },
	[DPP_STAGE_PKEX_EXCHANGE] = { "pkex-exchange", "PKEX exchange" },
	[DPP_STAGE_PKEX_CR] = { "pkex-commit-reveal", "PKEX commit-reveal" },
	[DPP_STAGE_PKEX_DONE] = { "pkex-done", "PKEX completed" },
	[DPP_STAGE_AUTH_REQ] = { "auth-req", "authentication request" },
	[DPP_STAGE_AUTH_RESP] = { "auth-resp", "authentication response" },
	[DPP_STAGE_AUTH_DONE] = { "auth-done", "authenticated" },
	[DPP_STAGE_CONF_REQ] = { "conf-req", "configuration request" },
	[DPP_STAGE_CONF_DONE] = { "conf-done", "configuration exchanged" },
	[DPP_STAGE_NET_INTRO] = { "net-intro", "network introduction" },
};

static const struct dpp_name_entry dpp_result_names[] = {
	[DPP_RESULT_SUCCESS] = { "success", "dpp complete" },
	[DPP_RESULT_PB_NO_CONFIGURATOR] = {
		"pb-no-configurator",
		"no configurator answered the push button announcements" },
	[DPP_RESULT_PB_NO_PKEX_REQUEST] = {
		"pb-no-pkex-request",
		"configurator was discovered but never started PKEX" },
	[DPP_RESULT_PB_NO_ENROLLEE] = {
		"pb-no-enrollee",
		"no enrollee announced itself while push button was active" },
	[DPP_RESULT_PB_ENROLLEE_SEEN_NO_PKEX] = {
		"pb-enrollee-seen-no-pkex",
		"enrollee was seen but PKEX never completed" },
	[DPP_RESULT_PB_SESSION_OVERLAP] = {
		"pb-session-overlap",
		"more than one push button session was active nearby" },
	[DPP_RESULT_CHIRP_NO_CONFIGURATOR] = {
		"chirp-no-configurator",
		"no configurator answered the presence announcements" },
	[DPP_RESULT_PKEX_CODE_MISMATCH] = {
		"pkex-code-mismatch", "PKEX code mismatch" },
	[DPP_RESULT_PKEX_NO_RESPONSE] = {
		"pkex-no-response", "no response from the PKEX peer" },
	[DPP_RESULT_PKEX_TIMEOUT] = {
		"pkex-timeout", "PKEX started but did not complete" },
	[DPP_RESULT_AUTH_NO_RESPONSE] = {
		"auth-no-response",
		"peer acknowledged the authentication request but never responded" },
	[DPP_RESULT_AUTH_INIT_FAILED] = {
		"auth-init-failed",
		"authentication request was never acknowledged" },
	[DPP_RESULT_AUTH_NO_CONFIRM] = {
		"auth-no-confirm", "no authentication confirm received" },
	[DPP_RESULT_AUTH_ROLE_MISMATCH] = {
		"auth-role-mismatch", "peer requested an incompatible role" },
	[DPP_RESULT_AUTH_DECRYPT_FAILED] = {
		"auth-decrypt-failed",
		"authentication frame could not be decrypted or validated" },
	[DPP_RESULT_CONF_TIMEOUT] = {
		"conf-timeout", "no configuration response received" },
	[DPP_RESULT_CONF_RESULT_TIMEOUT] = {
		"conf-result-timeout", "no configuration result received" },
	[DPP_RESULT_CONF_STATUS_ERROR] = {
		"conf-status-error",
		"configurator reported a configuration error" },
	[DPP_RESULT_CONF_NO_MATCHING_CONFIG] = {
		"conf-no-matching-config",
		"no configuration available for the enrollee" },
	[DPP_RESULT_CONF_REJECTED] = {
		"conf-rejected",
		"the enrollee could not apply the configuration" },
	[DPP_RESULT_CONF_SEND_FAILED] = {
		"conf-send-failed", "configuration could not be delivered" },
	[DPP_RESULT_NET_INTRO_FAILED] = {
		"net-intro-failed", "network introduction failed" },
	[DPP_RESULT_COULD_NOT_CONNECT] = {
		"could-not-connect",
		"configuration was applied but the network could not be joined" },
	[DPP_RESULT_FRAME_BUILD_FAILED] = {
		"frame-build-failed", "a frame could not be constructed" },
	[DPP_RESULT_FRAME_TX_FAILED] = {
		"frame-tx-failed", "a frame could not be transmitted" },
	[DPP_RESULT_ABORTED] = { "aborted", "session was stopped" },
	[DPP_RESULT_REPLACED_BY_AUTH] = {
		"replaced-by-auth",
		"replaced by a new authentication attempt" },
	[DPP_RESULT_REPLACED_BY_PKEX] = {
		"replaced-by-pkex", "replaced by a new PKEX" },
	[DPP_RESULT_REPLACED_BY_PB] = {
		"replaced-by-push-button",
		"replaced by a new push button session" },
	[DPP_RESULT_PKEX_CODE_REMOVED] = {
		"pkex-code-removed", "the PKEX code was removed" },
	[DPP_RESULT_IFACE_DEINIT] = {
		"iface-deinit", "the interface was deinitialised" },
	[DPP_RESULT_SUPERSEDED] = {
		"superseded", "session was displaced by a new one" },
	[DPP_RESULT_INTERNAL_ERROR] = { "internal-error", "internal error" },
};

/* Catch a new enumerator being added without a matching table entry. */
_Static_assert(ARRAY_SIZE(dpp_method_names) == NUM_DPP_SESSION_METHODS,
	       "dpp_method_names is out of sync with enum dpp_session_method");
_Static_assert(ARRAY_SIZE(dpp_role_names) == NUM_DPP_SESSION_ROLES,
	       "dpp_role_names is out of sync with enum dpp_session_role");
_Static_assert(ARRAY_SIZE(dpp_stage_names) == NUM_DPP_STAGES,
	       "dpp_stage_names is out of sync with enum dpp_stage");
_Static_assert(ARRAY_SIZE(dpp_result_names) == NUM_DPP_RESULTS,
	       "dpp_result_names is out of sync with enum dpp_result");


static const char * lookup_slug(const struct dpp_name_entry *table,
			       size_t count, unsigned int idx)
{
	if (idx >= count || !table[idx].slug)
		return "invalid";
	return table[idx].slug;
}


static const char * lookup_txt(const struct dpp_name_entry *table,
			       size_t count, unsigned int idx)
{
	if (idx >= count || !table[idx].txt)
		return "invalid";
	return table[idx].txt;
}


const char * dpp_method_slug(enum dpp_session_method m)
{
	return lookup_slug(dpp_method_names, ARRAY_SIZE(dpp_method_names), m);
}


const char * dpp_method_txt(enum dpp_session_method m)
{
	return lookup_txt(dpp_method_names, ARRAY_SIZE(dpp_method_names), m);
}


const char * dpp_role_slug(enum dpp_session_role r)
{
	return lookup_slug(dpp_role_names, ARRAY_SIZE(dpp_role_names), r);
}


static const char * dpp_role_txt(enum dpp_session_role r)
{
	return lookup_txt(dpp_role_names, ARRAY_SIZE(dpp_role_names), r);
}


const char * dpp_stage_slug(enum dpp_stage s)
{
	return lookup_slug(dpp_stage_names, ARRAY_SIZE(dpp_stage_names), s);
}


const char * dpp_stage_txt(enum dpp_stage s)
{
	return lookup_txt(dpp_stage_names, ARRAY_SIZE(dpp_stage_names), s);
}


const char * dpp_result_slug(enum dpp_result r)
{
	return lookup_slug(dpp_result_names,
			   ARRAY_SIZE(dpp_result_names), r);
}


const char * dpp_result_txt(enum dpp_result r)
{
	return lookup_txt(dpp_result_names,
			  ARRAY_SIZE(dpp_result_names), r);
}


void dpp_session_end_if_engaged(void *msg_ctx, struct dpp_session *s,
				enum dpp_result result)
{
	if (!s || !s->active)
		return;
	if (s->rx)
		dpp_session_end(msg_ctx, s, result);
	else
		s->active = false;
}


enum dpp_result dpp_session_stall_reason(const struct dpp_session *s)
{
	bool enrollee;

	if (!s)
		return DPP_RESULT_INTERNAL_ERROR;

	enrollee = s->role == DPP_ROLE_ENROLLEE;

	switch (s->stage) {
	case DPP_STAGE_IDLE:
	case DPP_STAGE_PB_ANNOUNCE:
		if (s->method == DPP_METHOD_PUSH_BUTTON)
			return enrollee ? DPP_RESULT_PB_NO_CONFIGURATOR :
				DPP_RESULT_PB_NO_ENROLLEE;
		if (s->method == DPP_METHOD_CHIRP)
			return DPP_RESULT_CHIRP_NO_CONFIGURATOR;
		return DPP_RESULT_AUTH_INIT_FAILED;
	case DPP_STAGE_PB_PEER_FOUND:
		return enrollee ? DPP_RESULT_PB_NO_PKEX_REQUEST :
			DPP_RESULT_PB_ENROLLEE_SEEN_NO_PKEX;
	case DPP_STAGE_PKEX_EXCHANGE:
	case DPP_STAGE_PKEX_CR:
		return DPP_RESULT_PKEX_TIMEOUT;
	case DPP_STAGE_PKEX_DONE:
	case DPP_STAGE_AUTH_REQ:
		return DPP_RESULT_AUTH_NO_RESPONSE;
	case DPP_STAGE_AUTH_RESP:
		return DPP_RESULT_AUTH_NO_CONFIRM;
	case DPP_STAGE_AUTH_DONE:
	case DPP_STAGE_CONF_REQ:
		return enrollee ? DPP_RESULT_CONF_TIMEOUT :
			DPP_RESULT_CONF_SEND_FAILED;
	case DPP_STAGE_CONF_DONE:
		return DPP_RESULT_CONF_RESULT_TIMEOUT;
	case DPP_STAGE_NET_INTRO:
		return DPP_RESULT_NET_INTRO_FAILED;
	default:
		return DPP_RESULT_INTERNAL_ERROR;
	}
}


void dpp_session_begin(void *msg_ctx, struct dpp_session *s,
		       enum dpp_session_method m, enum dpp_session_role r)
{
	static unsigned int next_id = 1;

	if (!s)
		return;
	dpp_session_end(msg_ctx, s, DPP_RESULT_SUPERSEDED);
	os_memset(s, 0, sizeof(*s));
	s->active = true;
	s->id = next_id++;
	s->own_bi_id = -1;
	s->peer_bi_id = -1;
	s->method = m;
	s->role = r;
	s->stage = DPP_STAGE_IDLE;
	os_get_reltime(&s->start);
	wpa_printf(MSG_DEBUG, "DPP: Session %u started (method=%s role=%s)",
		   s->id, dpp_method_slug(m), dpp_role_slug(r));
}


/* True only for an active session that has already been bound to this peer.
 */
static bool dpp_session_matches_peer(const struct dpp_session *s,
				     const u8 *peer)
{
	if (!s || !s->active || !s->have_peer)
		return false;
	return peer && !is_broadcast_ether_addr(peer) &&
		ether_addr_equal(peer, s->peer);
}


/* True for an active session that has not learnt its peer yet (an
 * announcement that nobody has answered).
 */
static bool dpp_session_unbound(const struct dpp_session *s)
{
	return s && s->active && !s->have_peer;
}


bool dpp_session_adopt(void *msg_ctx, struct dpp_session *dst,
		       struct dpp_session *src, const u8 *peer)
{
	if (!dst || !src || !src->active || src->reported)
		return false;
	if (peer && !is_zero_ether_addr(peer) && !dpp_session_unbound(src) &&
	    !dpp_session_matches_peer(src, peer))
		return false;
	dpp_session_end(msg_ctx, dst, DPP_RESULT_SUPERSEDED);
	os_memcpy(dst, src, sizeof(*dst));
	src->reported = true;
	src->active = false;
	wpa_printf(MSG_DEBUG, "DPP: Session %u adopted at stage %s",
		   dst->id, dpp_stage_slug(dst->stage));
	return true;
}


void dpp_session_progress(struct dpp_session *s, enum dpp_stage stage)
{
	if (!s || !s->active || stage <= s->stage)
		return;
	s->stage = stage;
}


void dpp_session_note_peer(struct dpp_session *s, const u8 *peer)
{
	if (!s || !s->active || !peer || is_zero_ether_addr(peer) ||
	    is_broadcast_ether_addr(peer))
		return;
	os_memcpy(s->peer, peer, ETH_ALEN);
	s->have_peer = true;
}


void dpp_session_note_bootstrap_id_own(struct dpp_session *s, int id)
{
	if (!s || !s->active)
		return;
	s->own_bi_id = id;
}


void dpp_session_note_bootstrap_id_peer(struct dpp_session *s, int id)
{
	if (!s || !s->active)
		return;
	s->peer_bi_id = id;
}


static void dpp_session_note_country(struct dpp_session *s,
				     const char *country)
{
	if (country)
		os_memcpy(s->country, country, sizeof(s->country));
}


void dpp_session_note_tx(struct dpp_session *s, const u8 *dst,
			  unsigned int freq_khz, enum dpp_tx_status status,
			  const char *country)
{
	if (!s || !s->active)
		return;
	if (dst && is_multicast_ether_addr(dst))
		s->tx_multicast++;
	else if (status < NUM_DPP_TX_STATUS)
		s->tx_unicast[status]++;
	if (freq_khz)
		s->last_tx_freq_khz = freq_khz;
	dpp_session_note_country(s, country);
}


void dpp_session_note_rx(struct dpp_session *s, unsigned int freq_khz,
			 int rssi, const char *country)
{
	if (!s || !s->active)
		return;
	s->rx++;
	if (freq_khz)
		s->last_rx_freq_khz = freq_khz;
	if (rssi) {
		s->rssi_samples++;
		s->mean_rssi_mbm += (rssi * 100 - s->mean_rssi_mbm) /
			(int) s->rssi_samples;
	}
	dpp_session_note_country(s, country);
}


static enum dpp_stage dpp_frame_stage(u8 pa_type)
{
	switch (pa_type) {
	case DPP_PA_PB_PRESENCE_ANNOUNCEMENT:
		return DPP_STAGE_PB_ANNOUNCE;
	case DPP_PA_PB_PRESENCE_ANNOUNCEMENT_RESP:
		return DPP_STAGE_PB_PEER_FOUND;
	case DPP_PA_PKEX_V1_EXCHANGE_REQ:
	case DPP_PA_PKEX_EXCHANGE_REQ:
	case DPP_PA_PKEX_EXCHANGE_RESP:
		return DPP_STAGE_PKEX_EXCHANGE;
	case DPP_PA_PKEX_COMMIT_REVEAL_REQ:
		return DPP_STAGE_PKEX_CR;
	case DPP_PA_PKEX_COMMIT_REVEAL_RESP:
		return DPP_STAGE_PKEX_DONE;
	case DPP_PA_AUTHENTICATION_REQ:
	case DPP_PA_RECONFIG_AUTH_REQ:
		return DPP_STAGE_AUTH_REQ;
	case DPP_PA_AUTHENTICATION_RESP:
	case DPP_PA_RECONFIG_AUTH_RESP:
		return DPP_STAGE_AUTH_RESP;
	case DPP_PA_AUTHENTICATION_CONF:
	case DPP_PA_RECONFIG_AUTH_CONF:
		return DPP_STAGE_AUTH_DONE;
	case DPP_PA_CONFIGURATION_RESULT:
		return DPP_STAGE_CONF_DONE;
	case DPP_PA_CONNECTION_STATUS_RESULT:
	case DPP_PA_PEER_DISCOVERY_REQ:
	case DPP_PA_PEER_DISCOVERY_RESP:
		return DPP_STAGE_NET_INTRO;
	default:
		return DPP_STAGE_IDLE;
	}
}


static bool dpp_session_method_matches_frame(enum dpp_session_method m,
					     u8 pa_type)
{
	switch (dpp_frame_stage(pa_type)) {
	case DPP_STAGE_PB_ANNOUNCE:
	case DPP_STAGE_PB_PEER_FOUND:
		return m == DPP_METHOD_PUSH_BUTTON;
	case DPP_STAGE_PKEX_EXCHANGE:
	case DPP_STAGE_PKEX_CR:
	case DPP_STAGE_PKEX_DONE:
		return m == DPP_METHOD_PKEX || m == DPP_METHOD_PUSH_BUTTON;
	default:
		return true;
	}
}


void dpp_session_note_frame_rx(struct dpp_session *s, u8 pa_type,
			       unsigned int freq_khz, int rssi,
			       const char *country)
{
	if (!s || !s->active)
		return;
	dpp_session_note_rx(s, freq_khz, rssi, country);
	dpp_session_progress(s, dpp_frame_stage(pa_type));
}


struct dpp_session *
dpp_session_resolve_frame(struct dpp_session *sessions[], unsigned int n,
			 const u8 *peer, u8 pa_type)
{
	struct dpp_session *unbound_match = NULL;
	unsigned int i, unbound_matches = 0;

	for (i = 0; i < n; i++)
		if (dpp_session_matches_peer(sessions[i], peer))
			return sessions[i];
	for (i = 0; i < n; i++) {
		if (!dpp_session_unbound(sessions[i]) ||
		    !dpp_session_method_matches_frame(sessions[i]->method,
						      pa_type))
			continue;
		unbound_matches++;
		if (!unbound_match)
			unbound_match = sessions[i];
	}
	if (unbound_matches > 1)
		wpa_printf(MSG_DEBUG,
			   "DPP: %u unbound sessions could own a pa_type=%u frame -- guessing %s",
			   unbound_matches, pa_type,
			   dpp_method_slug(unbound_match->method));
	else if (unbound_matches == 0)
		wpa_printf(MSG_DEBUG,
			   "DPP: No session claims this pa_type=%u frame",
			   pa_type);
	return unbound_match;
}


#ifdef CONFIG_DPP3
static const char * legacy_pb_str(enum dpp_result result)
{
	switch (result) {
	case DPP_RESULT_SUCCESS:
		return "success";
	case DPP_RESULT_PB_SESSION_OVERLAP:
		return "session-overlap";
	case DPP_RESULT_CONF_NO_MATCHING_CONFIG:
	case DPP_RESULT_CONF_REJECTED:
		return "no-configuration-available";
	case DPP_RESULT_CONF_SEND_FAILED:
	case DPP_RESULT_COULD_NOT_CONNECT:
		return "could-not-connect";
	default:
		return "failed";
	}
}


#ifdef MM_IOT_DPP_EVENTS
static enum morse_dpp_pb_result legacy_pb_result(enum dpp_result result)
{
	switch (result) {
	case DPP_RESULT_SUCCESS:
		return MORSE_DPP_PB_RESULT_SUCCESS;
	case DPP_RESULT_PB_SESSION_OVERLAP:
		return MORSE_DPP_PB_RESULT_SESSION_OVERLAP;
	case DPP_RESULT_CONF_NO_MATCHING_CONFIG:
	case DPP_RESULT_CONF_REJECTED:
		return MORSE_DPP_PB_RESULT_NO_CONFIG;
	case DPP_RESULT_CONF_SEND_FAILED:
	case DPP_RESULT_COULD_NOT_CONNECT:
		return MORSE_DPP_PB_RESULT_COULD_NOT_CONNECT;
	default:
		return MORSE_DPP_PB_RESULT_FAILED;
	}
}
#endif /* MM_IOT_DPP_EVENTS */
#endif /* CONFIG_DPP3 */


static int dpp_session_freq_to_chan(unsigned int freq_khz, const char *country)
{
	unsigned int freq_mhz = freq_khz / 1000;
	u8 channel;

	if (!freq_khz)
		return -1;

#ifdef CONFIG_MORSE_5GHZ_MAPPED
	{
		int chan = morse_ht_freq_to_s1g_chan(freq_mhz, (char *) country);

		if (chan != MORSE_S1G_RETURN_ERROR)
			return chan;
	}
#endif /* CONFIG_MORSE_5GHZ_MAPPED */

	if (ieee80211_freq_to_chan(freq_mhz, &channel) != NUM_HOSTAPD_MODES)
		return channel;

	return -1;
}


void dpp_session_end(void *msg_ctx, struct dpp_session *s,
		     enum dpp_result result)
{
	char peer[20];
	struct os_reltime age;
	unsigned int ms;
	int tx_chan, rx_chan, mean_rssi;

	if (!s || !s->active || s->reported)
		return;
	s->reported = true;
	s->active = false;

	if (s->have_peer)
		os_snprintf(peer, sizeof(peer), MACSTR, MAC2STR(s->peer));
	else
		os_strlcpy(peer, "unknown", sizeof(peer));

	os_reltime_age(&s->start, &age);
	ms = age.sec * 1000 + age.usec / 1000;

	tx_chan = dpp_session_freq_to_chan(s->last_tx_freq_khz, s->country);
	rx_chan = dpp_session_freq_to_chan(s->last_rx_freq_khz, s->country);

	if (s->rssi_samples)
		mean_rssi = (s->mean_rssi_mbm +
			     (s->mean_rssi_mbm >= 0 ? 50 : -50)) / 100;
	else
		mean_rssi = 0;

	if (result != DPP_RESULT_SUCCESS)
		wpa_printf(MSG_WARNING,
			   "DPP: %s %s failed after %u.%us - %s (peer %s, reached: %s, mean_rssi=%d)",
			   dpp_method_txt(s->method), dpp_role_txt(s->role),
			   ms / 1000, (ms % 1000) / 100,
			   dpp_result_txt(result), peer,
			   dpp_stage_txt(s->stage), mean_rssi);

	wpa_msg(msg_ctx, MSG_INFO, DPP_EVENT_RESULT
		"id=%u own_bi=%d peer_bi=%d"
		" result=%s method=%s role=%s stage=%s dur=%u peer=%s"
		" tx_freq=%u tx_freq_offset=%u tx_chan=%d"
		" tx_multicast=%u tx_unicast_acked=%u"
		" tx_unicast_noacked=%u tx_unicast_failed=%u"
		" rx_freq=%u rx_freq_offset=%u rx_chan=%d"
		" rx=%u mean_rssi=%d",
		s->id, s->own_bi_id, s->peer_bi_id,
		dpp_result_slug(result), dpp_method_slug(s->method),
		dpp_role_slug(s->role), dpp_stage_slug(s->stage), ms, peer,
		s->last_tx_freq_khz / 1000, s->last_tx_freq_khz % 1000, tx_chan,
		s->tx_multicast, s->tx_unicast[DPP_TX_ACKED],
		s->tx_unicast[DPP_TX_NO_ACK], s->tx_unicast[DPP_TX_FAILED],
		s->last_rx_freq_khz / 1000, s->last_rx_freq_khz % 1000, rx_chan,
		s->rx, mean_rssi);

	if (result == DPP_RESULT_SUPERSEDED)
		wpa_printf(MSG_ERROR,
			   "DPP: BUG: session %u ended without clearly reporting outcome",
			   s->id);

	MORSE_DPP_EVT_CALL(MORSE_DPP_EVT_RESULT, result,
			   .method = s->method, .role = s->role,
			   .result = result, .stage = s->stage);

#ifdef CONFIG_DPP3
	/* Backwards compatibility */
	if (s->method == DPP_METHOD_PUSH_BUTTON) {
		wpa_msg(msg_ctx, MSG_INFO, DPP_EVENT_PB_RESULT "%s",
			legacy_pb_str(result));
		MORSE_DPP_EVT_CALL(MORSE_DPP_EVT_PB_RESULT, pb_result,
				   .result = legacy_pb_result(result));
	}
#endif /* CONFIG_DPP3 */
}

#endif /* CONFIG_DPP */
