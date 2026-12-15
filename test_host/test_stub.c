/**
 * Purpose: Host test of the stub anchor watch - the contract every implementation must keep (ARM never leaves a
 *   state the firmware cannot show; outputs are n/a, never 0). Extend it with your own scenarios.
 * Version: v1 (2026-12-15)
 * Scope: STANDALONE UTILITY - test tooling (public edition).
 * Architecture: compiled with main/anchorwatch.c by test_host/run.bat.
 * Invocation: test_host\run.bat; exit code 0 = pass.
 */
#include <stdio.h>
#include <string.h>
#include "../main/anchorwatch.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

int main(void)
{
    static aw_t w;
    aw_event_t ev[AW_MAX_EVENTS];
    aw_init(&w, NULL);
    CHECK(w.state == AW_OFF);
    CHECK(aw_arm(&w, 0, 200, ev) >= 1 && w.state == AW_OFF);
    CHECK(aw_update(&w, 1, 30.0, -87.0, 90.0, ev) == 0);
    CHECK(aw_tick(&w, 2, ev) == 0);
    aw_snapshot_t s;
    CHECK(!aw_snapshot(&w, &s));
    double la, lo, r;
    CHECK(!aw_centre_latlon(&w, &la, &lo, &r));
    aw_drift_t d; aw_drift(&w, 3, &d); CHECK(!d.have);
    aw_swing_t sw; aw_swing(&w, &sw); CHECK(!sw.have);
    CHECK(strcmp(aw_state_name(AW_ALARM), "ALARM") == 0);
    CHECK(strcmp(aw_compass(359.0), "N") == 0 && strcmp(aw_compass(90.0), "E") == 0);
    CHECK(aw_disarm(&w, 4, ev) == 0 && w.state == AW_OFF);
    if (!fails) printf("stub watch: all checks pass\n");
    return fails ? 1 : 0;
}
