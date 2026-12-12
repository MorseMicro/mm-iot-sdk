/*
 * DPP session outcome tracking
 * Copyright (c) 2026, Morse Micro
 *
 * This software may be distributed under the terms of the BSD license.
 * See README for more details.
 */

#ifndef DPP_SESSION_H
#define DPP_SESSION_H

/**
 * DPP session outcome tracking
 *
 * A DPP session runs through several phases (push button discovery, PKEX,
 * authentication, configuration, network introduction) and can give up in any
 * of them. This provides a sidecar struct which tracks the state and
 * allows a single comprehensive terminal log/event.
 *
 * Note that because theoretically multiple DPP interactions can be
 * running simultaneously, this is more fiddly than you would expect.
 * The ownership of the struct has to be passed around in different
 * phases (see dpp_session_adopt()).
 */

enum dpp_session_method {
	DPP_METHOD_UNKNOWN,
	DPP_METHOD_PUSH_BUTTON,
	DPP_METHOD_QR_CODE,
	DPP_METHOD_NFC,
	DPP_METHOD_PKEX,
	DPP_METHOD_CHIRP,
	DPP_METHOD_RECONFIG,
	DPP_METHOD_TCP,
	NUM_DPP_SESSION_METHODS
};

/* Outcome of a unicast DPP frame transmission. Not meaningful for multicast/
 * broadcast frames (chirp, PBC announce, PKEX exchange), which are not
 * acked.
 */
enum dpp_tx_status {
	DPP_TX_ACKED,
	DPP_TX_NO_ACK,
	DPP_TX_FAILED,
	NUM_DPP_TX_STATUS
};

enum dpp_session_role {
	DPP_ROLE_ENROLLEE,
	DPP_ROLE_CONFIGURATOR,
	NUM_DPP_SESSION_ROLES
};

/* These stages should always advance (i.e. never
 * return to a previous stage).
 */
enum dpp_stage {
	DPP_STAGE_IDLE,
	DPP_STAGE_PB_ANNOUNCE,
	DPP_STAGE_PB_PEER_FOUND,
	DPP_STAGE_PKEX_EXCHANGE,
	DPP_STAGE_PKEX_CR,		/* Commit-Reveal */
	DPP_STAGE_PKEX_DONE,
	DPP_STAGE_AUTH_REQ,
	DPP_STAGE_AUTH_RESP,
	DPP_STAGE_AUTH_DONE,
	DPP_STAGE_CONF_REQ,
	DPP_STAGE_CONF_DONE,
	DPP_STAGE_NET_INTRO,
	NUM_DPP_STAGES
};

enum dpp_result {
	DPP_RESULT_SUCCESS,
	DPP_RESULT_PB_NO_CONFIGURATOR,
	DPP_RESULT_PB_NO_PKEX_REQUEST,
	DPP_RESULT_PB_NO_ENROLLEE,
	DPP_RESULT_PB_ENROLLEE_SEEN_NO_PKEX,
	DPP_RESULT_PB_SESSION_OVERLAP,
	DPP_RESULT_CHIRP_NO_CONFIGURATOR,
	DPP_RESULT_PKEX_CODE_MISMATCH,
	DPP_RESULT_PKEX_NO_RESPONSE,
	DPP_RESULT_PKEX_TIMEOUT,
	DPP_RESULT_AUTH_NO_RESPONSE,
	DPP_RESULT_AUTH_INIT_FAILED,
	DPP_RESULT_AUTH_NO_CONFIRM,
	DPP_RESULT_AUTH_ROLE_MISMATCH,
	DPP_RESULT_AUTH_DECRYPT_FAILED,
	DPP_RESULT_CONF_TIMEOUT,
	DPP_RESULT_CONF_RESULT_TIMEOUT,
	DPP_RESULT_CONF_STATUS_ERROR,
	DPP_RESULT_CONF_NO_MATCHING_CONFIG,
	DPP_RESULT_CONF_REJECTED,
	DPP_RESULT_CONF_SEND_FAILED,
	DPP_RESULT_NET_INTRO_FAILED,
	DPP_RESULT_COULD_NOT_CONNECT,
	DPP_RESULT_FRAME_BUILD_FAILED,
	DPP_RESULT_FRAME_TX_FAILED,
	/* Deliberately given up on, in favour of something else. */
	DPP_RESULT_ABORTED,
	DPP_RESULT_REPLACED_BY_AUTH,
	DPP_RESULT_REPLACED_BY_PKEX,
	DPP_RESULT_REPLACED_BY_PB,
	DPP_RESULT_PKEX_CODE_REMOVED,
	DPP_RESULT_IFACE_DEINIT,
	/* A session ended without anyone reporting an outcome for it: always
	 * a bug in this code, not something the peer or the radio did.
	 */
	DPP_RESULT_SUPERSEDED,
	DPP_RESULT_INTERNAL_ERROR,
	NUM_DPP_RESULTS
};

struct dpp_session {
	bool active;
	bool reported;
	unsigned int id;
	enum dpp_session_method method;
	enum dpp_session_role role;
	enum dpp_stage stage;
	u8 peer[ETH_ALEN];
	bool have_peer;
	/* Bootstrapping info id (struct dpp_bootstrap_info::id), or -1 if not
	 * yet known.
	 */
	int own_bi_id;
	int peer_bi_id;
	/* Last channel transmitted on / received on. */
	unsigned int last_tx_freq_khz;
	unsigned int last_rx_freq_khz;
	/* Country code in effect as of the most recent note_tx()/note_rx(),
	 * used to resolve last_tx/rx_freq_khz to a channel number. First two
	 * octets only; not necessarily nul terminated.
	 */
	char country[2];
	unsigned int tx_multicast;
	unsigned int tx_unicast[NUM_DPP_TX_STATUS];
	unsigned int rx;
	int mean_rssi_mbm;
	unsigned int rssi_samples;
	struct os_reltime start;
};

/* Start a session in a slot. If the slot still holds a session that engaged a
 * peer, it is reported as superseded.
 */
void dpp_session_begin(void *msg_ctx, struct dpp_session *s,
		       enum dpp_session_method m, enum dpp_session_role r);

/* Move a session across a phase transition (push button slot -> pkex ->
 * handover slot -> auth). Copies the state into dst and marks src reported so
 * that it cannot emit an outcome of its own.
 *
 * Fails (returns false, dst untouched) if src is already bound to a peer
 * other than peer -- this stops an unrelated peer's still-active session
 * from being misattributed to the caller's. Pass NULL (or an all-zero
 * address) if the caller does not yet know which peer it is adopting for.
 */
bool dpp_session_adopt(void *msg_ctx, struct dpp_session *dst,
		       struct dpp_session *src, const u8 *peer);

/* Determine which of the possible sessions a frame belongs to.
 */
struct dpp_session *
dpp_session_resolve_frame(struct dpp_session *sessions[], unsigned int n,
			 const u8 *peer, u8 pa_type);

void dpp_session_progress(struct dpp_session *s, enum dpp_stage stage);
void dpp_session_note_peer(struct dpp_session *s, const u8 *peer);
void dpp_session_note_bootstrap_id_own(struct dpp_session *s, int id);
void dpp_session_note_bootstrap_id_peer(struct dpp_session *s, int id);
void dpp_session_note_tx(struct dpp_session *s, const u8 *dst,
			  unsigned int freq_khz, enum dpp_tx_status status,
			  const char *country);
void dpp_session_note_rx(struct dpp_session *s, unsigned int freq_khz,
			 int rssi, const char *country);
void dpp_session_note_frame_rx(struct dpp_session *s, u8 pa_type,
			       unsigned int freq_khz, int rssi,
			       const char *country);

/* End the session. If session has already been ended or isn't active,
 * does nothing. Safe to call with a NULL msg_ctx from teardown paths.
 */
void dpp_session_end(void *msg_ctx, struct dpp_session *s,
		     enum dpp_result result);

/* End a session but ignore ones that never engaged a peer.
 * This allows our chirp cases to NOT report a failure.
 */
void dpp_session_end_if_engaged(void *msg_ctx, struct dpp_session *s,
				enum dpp_result result);

/* Determine failure reason if a session appears stalled.
 */
enum dpp_result dpp_session_stall_reason(const struct dpp_session *s);

const char * dpp_result_slug(enum dpp_result r);
const char * dpp_result_txt(enum dpp_result r);
const char * dpp_stage_slug(enum dpp_stage s);
const char * dpp_stage_txt(enum dpp_stage s);
const char * dpp_method_slug(enum dpp_session_method m);
const char * dpp_method_txt(enum dpp_session_method m);
const char * dpp_role_slug(enum dpp_session_role r);

#endif /* DPP_SESSION_H */
