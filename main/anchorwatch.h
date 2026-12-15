/**
 * Purpose: THE PLUG-IN INTERFACE for an anchor watch. The rest of the firmware (watch_ctl.c, the screens, the status
 *   page) talks to the watch only through this header. The published repository ships a STUB (anchorwatch.c) that
 *   never arms; write your own anchorwatch.c against this header to get a real watch.
 * Version: v1 (2026-12-15) - first public interface, cut from the private firmware's call surface.
 * Scope: PRODUCTION - interface of the anchor-box firmware (public edition).
 * Architecture: anchor-box firmware, pure C (no ESP-IDF, no clock, no allocation): the caller passes every timestamp
 *   in seconds, so an implementation can be host-tested on a PC. INPUTS: position + heading (aw_update), apparent wind
 *   (aw_wind), water speed (aw_water), pitch / roll (aw_attitude), a once-a-second tick (aw_tick), ARM / DISARM.
 *   OUTPUTS: the state and the public fields of aw_t, events (aw_event_t), a snapshot that survives a power cut.
 *   See docs/Watch-Interface.md for the contract in words.
 * Invocation: included by watch_ctl.c, boatclock.c, ui_watch.c; implemented by main/anchorwatch.c.
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum { AW_OFF = 0, AW_ACQUIRING, AW_LOCKED, AW_CONSERVATIVE, AW_ALARM } aw_state_t;
/* STATE = the state changed; WARN / DRAG = a person should look (wake the screen); INFO = log line only;
 * DRIFT / SWING = optional diagnostics a watch may raise (a warning AND its clearing); never alarm by themselves. */
typedef enum { AW_EV_STATE = 0, AW_EV_WARN, AW_EV_DRAG, AW_EV_INFO, AW_EV_DRIFT, AW_EV_SWING } aw_ev_kind_t;

typedef struct {
    double t;
    aw_ev_kind_t kind;
    aw_state_t state;      /* state after the event */
    char msg[192];         /* one line a person can read; distances in feet (use aw_ft) */
} aw_event_t;

#define AW_MAX_EVENTS 4    /* a call may return at most this many events */

/* The watch object. The firmware allocates it once (PSRAM) and READS the public fields below; only the
 * implementation writes them. Add your own private fields after `impl`. */
typedef struct {
    /* ---- public: read by the firmware ---- */
    aw_state_t state;
    double armed_at;             /* timestamp passed to aw_arm */
    bool drag_suspected;         /* "DRAG?" flag for the status page */
    bool stale;                  /* position fixes stopped arriving */
    bool have_reach;             /* the rode is known */
    double rode_ft;
    bool have_distance;          /* distance is a real number (otherwise shown as n/a, never 0) */
    double distance;             /* metres from the anchor point (or the provisional centre) */
    bool have_alarm_radius;
    double alarm_radius;         /* metres */
    char no_lock_reason[160];    /* why there is no lock yet, for the status page; "" = none */
    /* ---- private to the implementation ---- */
    void *impl;
} aw_t;

void aw_init(aw_t *w, const void *cfg);     /* cfg NULL = defaults; the type of cfg is up to the implementation */
int aw_arm(aw_t *w, double t, double rode_ft, aw_event_t *ev);       /* rode_ft <= 0 = none; returns #events */
int aw_disarm(aw_t *w, double t, aw_event_t *ev);
/* One position fix, ~1 Hz: latitude / longitude degrees, heading degrees true (negative or NaN = no heading). */
int aw_update(aw_t *w, double t, double lat, double lon, double heading_deg, aw_event_t *ev);
int aw_tick(aw_t *w, double t, aw_event_t *ev);                     /* call about once a second even without a fix */
/* Optional context inputs. An implementation may ignore any of them. */
void aw_wind(aw_t *w, double t, double wind_mps, double awa_deg);   /* apparent wind: speed m/s, angle off the bow deg */
void aw_water(aw_t *w, double t, double stw_mps);                   /* speed through the water m/s (zero says nothing) */
void aw_attitude(aw_t *w, double t, double pitch_deg, double roll_deg);   /* + bow up, + starboard */

/* Power cut: the firmware stores this blob in flash while the watch is armed and hands it back at power-up. */
typedef struct {
    uint8_t version;          /* AW_SNAP_VERSION - a blob with another version is discarded */
    uint8_t state;            /* aw_state_t */
    uint8_t has_centre, locked;
    double lat, lon;          /* the anchor point / centre, if there is one */
    double radius, alarm_radius, rode_ft;
} aw_snapshot_t;
#define AW_SNAP_VERSION 1

bool aw_snapshot(const aw_t *w, aw_snapshot_t *s);             /* false while OFF / ACQUIRING (nothing to keep) */
int aw_restore(aw_t *w, double t, const aw_snapshot_t *s, aw_event_t *ev);

/* ---- reporting ---- */
const char *aw_state_name(aw_state_t s);
/* Metres -> feet, for every distance a person reads. */
static inline double aw_ft(double m) { return m / 0.3048; }
const char *aw_compass(double bearing_deg);                  /* N NE E SE S SW W NW */
bool aw_centre_latlon(const aw_t *w, double *lat, double *lon, double *radius);   /* the anchor point, if known */

/* Optional diagnostics for the status page. A watch with none leaves have = false. */
typedef struct {
    bool have, have_dir, warn, have_age;
    double m, dir_deg, age_s;
} aw_drift_t;
void aw_drift(const aw_t *w, double now, aw_drift_t *out);
typedef struct {
    bool have_point, have, measured, warn;
    int tight, blocks;
    double m, base_m;
} aw_swing_t;
void aw_swing(const aw_t *w, aw_swing_t *out);
/* pitch / roll over the last 10 min: mean and peak-to-peak, deg. false = none received */
bool aw_motion(const aw_t *w, double *pitch, double *pitch_pp, double *roll, double *roll_pp);
