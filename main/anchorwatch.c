/**
 * Purpose: STUB anchor watch - satisfies main/anchorwatch.h and never arms, so the firmware builds and runs
 *   (clock, alerts, fill, hot water, boat mode, engine link) without a watch. Replace this file with your own.
 * Version: v1 (2026-12-15)
 * Scope: PRODUCTION - placeholder in the public edition. THIS BOX DOES NOT WATCH THE ANCHOR until you implement
 *   the interface; ARM answers "no anchor watch installed" and the state stays OFF.
 * Architecture: anchor-box firmware, pure C. Called by watch_ctl.c; touches nothing else.
 * Invocation: compiled by main/CMakeLists.txt and test_host/run.bat.
 */
#include "anchorwatch.h"

#include <string.h>

static int say(aw_t *w, double t, aw_ev_kind_t kind, const char *msg, aw_event_t *ev)
{
    ev[0].t = t;
    ev[0].kind = kind;
    ev[0].state = w->state;
    strncpy(ev[0].msg, msg, sizeof(ev[0].msg) - 1);
    ev[0].msg[sizeof(ev[0].msg) - 1] = 0;
    return 1;
}

void aw_init(aw_t *w, const void *cfg)
{
    (void)cfg;
    memset(w, 0, sizeof(*w));
    w->state = AW_OFF;
}

int aw_arm(aw_t *w, double t, double rode_ft, aw_event_t *ev)
{
    (void)rode_ft;
    w->state = AW_OFF;
    strncpy(w->no_lock_reason, "no anchor watch installed", sizeof(w->no_lock_reason) - 1);
    return say(w, t, AW_EV_INFO, "ARM ignored: no anchor watch installed (stub)", ev);
}

int aw_disarm(aw_t *w, double t, aw_event_t *ev)
{
    (void)t; (void)ev;
    w->state = AW_OFF;
    w->no_lock_reason[0] = 0;
    return 0;
}

int aw_update(aw_t *w, double t, double lat, double lon, double heading_deg, aw_event_t *ev)
{
    (void)w; (void)t; (void)lat; (void)lon; (void)heading_deg; (void)ev;
    return 0;
}

int aw_tick(aw_t *w, double t, aw_event_t *ev) { (void)w; (void)t; (void)ev; return 0; }
void aw_wind(aw_t *w, double t, double wind_mps, double awa_deg) { (void)w; (void)t; (void)wind_mps; (void)awa_deg; }
void aw_water(aw_t *w, double t, double stw_mps) { (void)w; (void)t; (void)stw_mps; }
void aw_attitude(aw_t *w, double t, double pitch_deg, double roll_deg) { (void)w; (void)t; (void)pitch_deg; (void)roll_deg; }

bool aw_snapshot(const aw_t *w, aw_snapshot_t *s) { (void)w; (void)s; return false; }
int aw_restore(aw_t *w, double t, const aw_snapshot_t *s, aw_event_t *ev)
{
    (void)s;
    w->state = AW_OFF;
    return say(w, t, AW_EV_INFO, "saved circle ignored: no anchor watch installed (stub)", ev);
}

const char *aw_state_name(aw_state_t s)
{
    switch (s) {
    case AW_OFF: return "OFF";
    case AW_ACQUIRING: return "ACQUIRING";
    case AW_LOCKED: return "LOCKED";
    case AW_CONSERVATIVE: return "CONSERVATIVE";
    case AW_ALARM: return "ALARM";
    }
    return "?";
}

const char *aw_compass(double bearing_deg)
{
    static const char *n[] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };
    double b = bearing_deg;
    while (b < 0) b += 360.0;
    while (b >= 360.0) b -= 360.0;
    return n[((int)((b + 22.5) / 45.0)) % 8];
}

bool aw_centre_latlon(const aw_t *w, double *lat, double *lon, double *radius)
{
    (void)w; (void)lat; (void)lon; (void)radius;
    return false;
}

void aw_drift(const aw_t *w, double now, aw_drift_t *out) { (void)w; (void)now; memset(out, 0, sizeof(*out)); }
void aw_swing(const aw_t *w, aw_swing_t *out) { (void)w; memset(out, 0, sizeof(*out)); }
bool aw_motion(const aw_t *w, double *pitch, double *pitch_pp, double *roll, double *roll_pp)
{
    (void)w; (void)pitch; (void)pitch_pp; (void)roll; (void)roll_pp;
    return false;
}
