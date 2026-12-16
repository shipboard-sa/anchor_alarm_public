<!--
Purpose: Design wiki page of the anchor box (public edition).
Scope: generated from the private wiki by tools/publish - do not hand-edit.
Invocation: n/a (reference doc)
-->

# Anchor box - design wiki

> Public edition: the anchor watch itself is not included. Where this page says what the watch does, it describes the private watch; this code ships a stub (see [the interface](../docs/Watch-Interface.md)).

The anchor box is the touch screen at the nav station (foot of the companionway ladder - Lee 10-06) that watches the anchor. It runs a **clean-room firmware**
 built on Lee's own design. Between alarms the screen is a large red 24-hour clock in
boat time (ANC-05). **Live on the box since 2026-10-02**,
updated by signed OTA over Wi-Fi; its alarm reaches the CAMS panel's Anchor Drag (AL-12) through DO0. Besides the
anchor watch it lights the panel's Automation lamp (AL-13) through DO1 when the Pi or the Cerbo goes quiet, is the
night-watch switch, shows (and acks) the rules engine's P1 / P2 alarms, starts / stops tank-fill sessions (FILL button on WATCH) starts a one-off hot-water run (HOT WATER button on WATCH), arms the slip fence (DOCK / LEAVE), asks the engine's cold-box 'EXPECTED?' question (YES / NO), offers RESET on an engine alarm the engine says may be reset, and shows the underway WATCH CHECK-IN (tap = I'M UP). It shows immediate-action events only (ANC-48).

It is a **separate project** (ANC-14; its own repository), not part of Ship's Automation. Ship's Automation reads the
box's wired alarm contact, and serves the box night-watch state, alerts, tank-fill sessions, the hot-water run, boat mode (DOCK / LEAVE), the cold-box question, crew RESET and the watchkeeper timer over the LAN ([Interfaces](Interfaces.md)).

## Where things are

| Path | What |
|---|---|
| `../README.md` | Overview, update procedure, file map |
| `../main/` | ESP32 firmware (ESP-IDF v6.0.3 + LVGL 9.2) |
| `../reference/` | Python reference model + tests (the C ports must pass the same cases) |
| `../test_host/`, `../tools/` | PC tests of the C ports; OTA push + vector generators |
| `../docs/mockups/` | Clock mock-ups |

## Pages

| Page | Covers |
|---|---|
| [Architecture](Architecture.md) | Layers, files, data in / out, Wi-Fi, NVS, the boundary with Ship's Automation and CAMS |
| [Interfaces](Interfaces.md) | Every contract: HTTP served (status page line by line, OTA, test endpoints), SignalK + rules-engine calls with shapes / timeouts / errors, N2K PGNs decoded, wired outputs |
| [Data-and-Config](Data-and-Config.md) | Flash partitions, NVS keys + blob layouts, sdkconfig layers and every Kconfig option, secrets by name, RAM and tasks |
| [Operations](Operations.md) | Checking the box, failure modes with what still works, OTA slots + rollback, bricked-OTA / lost-key recovery |
| [Display-and-UI](Display-and-UI.md) | CLOCK, WATCH, ALERT (engine alarms, tap to ack), buttons by state, ARM / DISARM / RE-ARM / ZONE / PLOT, ALARM banner, night-watch bar, FILL page, HOT WATER button, EXPECTED? screen, RESET on ALERT, WATCH CHECK-IN |
| [Time-and-Zones](Time-and-Zones.md) | GPS time acceptance, zone table + US DST, pin, night |
| [Monitoring-Hosts](Monitoring-Hosts.md) | DO1 -> panel AL-13: the Pi (SignalK) and Cerbo (N2K) watch, attribution, release, tests |
| [Outputs-and-Alarm](Outputs-and-Alarm.md) | DO0 to the panel, the circuit, power-up safety, the wiring test |
| [Hardware](Hardware.md) | The board, every pin / net / chip fact and its source; power and terminals as installed |
| [Build-Flash-Test](Build-Flash-Test.md) | Tests, release + OTA, bench / test builds, USB, what the first flash found |
