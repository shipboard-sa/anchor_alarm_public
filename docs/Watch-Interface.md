<!--
Purpose: The contract between the anchor box firmware and an anchor watch implementation - what goes in, what comes out.
Version: v1 (2026-12-15)
Scope: PRODUCTION - reference doc of the public edition.
Architecture: Describes main/anchorwatch.h; the stub main/anchorwatch.c is the smallest valid implementation.
Invocation: n/a (reference doc)
-->

# Writing the anchor watch

This edition of the anchor box firmware ships **without an anchor watch**. `main/anchorwatch.c` is a stub: ARM
is answered with "no anchor watch installed", the state stays OFF, nothing alarms. **A box running the stub does not
guard your anchor.** Everything else works: the clock, alerts and acknowledgement, the engine link, tank fills,
hot water, boat mode, the monitoring-host watch, the status page.

To get a watch, replace `main/anchorwatch.c` with your own implementation of `main/anchorwatch.h` and keep
`test_host/test_stub.c`-style host tests for it. The design of a working watch (fit the swing, lock a circle, alarm
outside it) is described in the anchor watch paper; nothing here depends on how you do it.

## In

| Call | Meaning |
|---|---|
| `aw_arm(w, t, rode_ft, ev)` | The crew armed it. `rode_ft <= 0` = rode unknown. |
| `aw_update(w, t, lat, lon, heading, ev)` | One GPS fix, about 1 Hz. Heading degrees true; negative / NaN = none. |
| `aw_tick(w, t, ev)` | About once a second, with or without a fix (use it to notice a stale GPS). |
| `aw_wind`, `aw_water`, `aw_attitude` | Optional context: apparent wind, speed through water, pitch / roll. May be ignored. |
| `aw_disarm`, `aw_restore` | Disarm; restore after a power cut from the snapshot you gave out. |

Time is whatever monotonic seconds the caller passes; the implementation reads no clock and allocates nothing.

## Out

* `w->state`: `AW_OFF`, `AW_ACQUIRING`, `AW_LOCKED`, `AW_CONSERVATIVE`, `AW_ALARM`. **`AW_ALARM` drives the relay output
  (DO0) and the full-screen alarm.** Anything else must not.
* Public fields of `aw_t`: distance, alarm radius, rode, stale / drag flags, the reason there is no lock yet. A number
  that does not exist is `have_* = false` - never a zero.
* Events returned by each call (at most `AW_MAX_EVENTS`): `STATE` on a change, `WARN` / `DRAG` wake the screen,
  `INFO` is log only. Distances in event text are feet (`aw_ft`).
* `aw_snapshot` / `aw_restore`: the firmware stores your blob in flash while armed and hands it back at power-up, so
  a power cut does not lose the anchor point.
* `aw_centre_latlon`: the anchor point for the plot screen, if you have one.

## Rules an implementation should keep

1. Never show a wrong number: unknown is "n/a".
2. A power cut must not silently re-start the watch with a new circle.
3. Test on a PC first against recorded tracks; only then put it on a boat, and keep a second anchor alarm running
   until you trust it.
