<!--
Purpose: Design wiki page of the anchor box (public edition).
Scope: generated from the private wiki by tools/publish - do not hand-edit.
Invocation: n/a (reference doc)
-->

# Build, test, update

> Public edition: the anchor watch itself is not included. Where this page says what the watch does, it describes the private watch; this code ships a stub (see [the interface](../docs/Watch-Interface.md)).

## Tests (run before every release)

```
cd reference
.venv\Scripts\python -m pytest                      # offline
cd ..
test_host\run.bat                                   # C ports vs the reference: 9 host test programs (inventory below)
```

`run.bat` regenerates the vectors from `reference/` (`tools/make_c_vectors.py`,
`make_hostwatch_vectors.py`) and compiles `main/boattime.c`, `hostwatch.c`, `nightwatch.c` and
`alerts.c` on the PC with zig cc (pip package `ziglang` in the venv).
New venv: `python -m venv .venv; .venv\Scripts\python -m pip install -r requirements.txt`.

### Test inventory (v0.13.0)

| Suite | Command | What it pins |
|---|---|---|
| Reference pytest | `python -m pytest` in `reference` | boat time vs IANA tz + astral, the host watch |
| boattime | `test_host\test_boattime.exe` (via run.bat) | 14,372 checks: zones, DST, nautical, steadiness, pin, GPS time acceptance, sun / night vs the Python |
| stub | `test_stub.exe` | the watch stub refuses ARM and never alarms |
| hostwatch | `test_hostwatch.exe` | 11 SignalK reply parse cases + 32 scenarios / 46,970 observations vs `hostwatch.py` |
| nightwatch | `test_nightwatch.exe` | 30 fixed cases: /night-watch reply parsing, bar faces, `nw_bar_shown` (night only unless ARMED / nudging) |
| alerts | `test_alerts.exe` | 66 fixed cases: /alerts reply parsing (escapes, braces in text, truncation, missing keys, `rst`), take-over / release / tap / footer / CLOCK + WATCH lines (panel-LED model), which alert gets RESET (ANC-46) |
| fill | `test_fill.exe` | 57 fixed cases: /fill reply parsing, FILL page rows / tab / tap rules (ANC-41) |
| hotwater | `test_hotwater.exe` | 29 fixed cases: /hot-water reply + 409 parsing, HOT WATER button / notice, tap rule (ANC-43) |
| boatmode | `test_boatmode.exe` | 32 fixed cases: /mode reply + 403 parsing, DOCK / LEAVE rules, AT DOCK lines (ANC-44) |
| restock | `test_restock.exe` | 66 fixed cases: /restock reply + 409 parsing, which box is asked, take-over / release / tap rules, words, POST body (ANC-45) |
| wkeep | `test_wkeep.exe` | 32 fixed cases (a live /watch reply as fixture): /watch reply parsing, when the check-in shows, stage words, tap rule, POST body (ANC-47) |

Not covered by any automated test: the UI layout (ui_*.c), net.c / OTA, n2k.c decoding, board drivers - these are
proven only on the box.

## Release and update (normal path - signed OTA over Wi-Fi)

ESP-IDF v6.0.3. For a compile check without your real key, make a throwaway RSA-3072 key outside the repository, point `CONFIG_SECURE_BOOT_SIGNING_KEY` at it in an overlay file, and delete the generated `sdkconfig` afterwards.

1. Commit, then tag (`git tag -a v0.N.0 -m "..."`) - the box shows `git describe` as its version.
2. Build: load the ESP-IDF environment (`export.ps1`), then
   `idf.py --no-ccache "-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.secrets" build`
   (signed automatically with `keys/anchorbox_signing_key.pem`).
3. With Lee's go-ahead and the watch DISARMED (the box refuses otherwise):
   `python tools\ota_push.py --host 192.168.50.242`.
4. Check `--status`: `running` changed slot, version right, clock / watch lines sane. A build that dies within 30 s
   rolls back by itself; after 30 s it is marked good.

What the box accepts: only images signed by our key (`ESP_ERR_OTA_VALIDATE_FAILED` / "signature bad" otherwise -
tested 10-02 with an unsigned image, which was refused with no restart).

## From a blank Windows PC

| Need | Version / place | Notes |
|---|---|---|
| ESP-IDF | **v6.0.3** (dependencies.lock pins `idf 6.0.3`) | run its `export.ps1` before building |
| Components | `lvgl/lvgl` 9.2.2, `espressif/mdns` 1.14.0 | fetched by the IDF component manager into `managed_components/` on the first build, pinned by `dependencies.lock` (hashes in the file) |
| git | any | clone this repository |
| Python for the reference model | 3.14 (reference/README.md) in `reference\.venv` | `python -m venv .venv; .venv\Scripts\python -m pip install -r requirements.txt` -> pytest >= 9, websockets >= 15, tzdata, astral >= 3, ziglang (the host C compiler for test_host) |
| Private files (not in git) | `keys/anchorbox_signing_key.pem`, `sdkconfig.secrets` | you make your own |
| USB driver | none - the ESP32-S3's native USB shows as a COM port (Espressif VID 303A) | |

`sdkconfig.secrets` holds exactly three lines, values never written down here:
`CONFIG_ANCHORBOX_WIFI_SSID`, `CONFIG_ANCHORBOX_WIFI_PASSWORD`,
`CONFIG_ANCHORBOX_NIGHT_WATCH_TOKEN` (= the engine's NIGHT_WATCH_TOKEN). Delete `sdkconfig` after editing it.

Check the setup: `test_host\run.bat` passes, then the release build ends with a signed `build\anchor_box.bin`.
Builds that segfault in the compiler (seen on esp_lcd_panel_rgb.c, 10-02) go through with `--no-ccache`.

## The signing key

* **What:** an RSA-3072 private key (Secure Boot V2 scheme, `CONFIG_SECURE_SIGNED_APPS_RSA_SCHEME`) at
  `keys/anchorbox_signing_key.pem`. Every build signs the app with it (`SECURE_BOOT_BUILD_SIGNED_BINARIES`). The box
  takes an OTA image only if it verifies against the key of the app it is running.
* **No eFuses are burnt** (`..._NO_SECURE_BOOT`): USB can always reflash the board, with any key or none.
* **Making a new one** (only when the old one is lost, or deliberately rotated): ESP-IDF's
  `espsecure.py generate_signing_key --version 2 --scheme rsa3072 keys\anchorbox_signing_key.pem`.  A new key means the next install must be by USB at
  the boat (the running image only accepts the old key); after that, OTA works again with the new key.
* **Rotating the key over OTA** (e.g. an image signed with both keys) has never been tried on this box - treat any
  key change as a USB job.

## First flash of a NEW board (replacement box)

At the boat with Lee, USB-C to the laptop. The board as bought runs Waveshare's demo or someone else's firmware.

1. Back up whatever is on it: `python -m esptool --chip esp32s3 -p COM6 -b 921600 read-flash 0 0x1000000 backup.bin`
   then `verify-flash 0 backup.bin`.
2. Erase: `python -m esptool --chip esp32s3 -p COM6 erase-flash` (clears any previous firmware's settings).
3. Release build (commit + tag first), then
   `idf.py --no-ccache "-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.secrets" -p COM6 -b 921600 flash`
   (writes bootloader 0x0, partition table 0x8000, otadata, app -> ota_0).
4. Watch the log once: `idf.py -p COM6 monitor` - expect `ch422g: sys ... io ... oc 0xf` (outputs OFF),
   `gt911: product id '911'`, `n2k: listen-only on GPIO 15/16 at 250000 bit/s: ESP_OK`, `net: Wi-Fi up: 192.168.50.x`.
5. Router: give the new MAC a DHCP reservation - a new board has a new MAC; update
   Ship's Automation spec/04-Interfaces/network.md. Reboot the box.
6. Checks with Lee (panel muted, his yes for each): touch axes, `--status` lines, the wiring test build for DO0 /
   DO1 (sdkconfig.outtest, Outputs-and-Alarm), then the release build back.
7. Re-pin the zone if it was pinned; the Cerbo table refills from address claims (or stays empty until one is heard).

From then on: signed OTA only.

## Release checklist (every update)

1. Behaviour change in `reference/` first, tests green: `reference\.venv\Scripts\python -m pytest`.
2. `test_host\run.bat` green (C ports vs the reference).
3. Update the docs that change (CHECKPOINT, the wiki page, Design-Decisions row, file headers' Version).
4. `git commit`, `git tag -a v0.N.0 -m "..."` - the box reports `git describe`; a dirty tree shows `-dirty`.
5. Release build (no bench / test overlay): `idf.py --no-ccache "-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.secrets" build`.
   After a Kconfig edit: `reconfigure` first and grep the generated `sdkconfig` for the new option.
6. **Lee's go-ahead**, watch DISARMED: `python tools\ota_push.py --host 192.168.50.242`. Exit codes: 0 installed and
   answering, 1 box not reachable, 2 refused (409 armed / 400 bad image or signature), 3 no answer after the restart.
7. `--status`: `running` changed slot, `version` = the tag, `clock` / `watch` sane, `pi OK`, `cerbo OK`,
   `night watch ... link ok, token set`, `alerts ... link ok | ack token set`, RAM free vs the last release.
   Wait past 30 s (the image is then final - Operations).
8. Push the commit + tag to GitHub (`git status` first: no keys / secrets / backup / build).

## Bench and test builds - never left on the box

| Build | Overlay | What it adds |
|---|---|---|
| bench | `sdkconfig.bench` | made-up time from 12:34, DO0 / DO1 toggles on WATCH |
| output test | `sdkconfig.outtest` | `POST /test/output?do=0&s=10` - pulses an output, max 15 s, then OFF |
| monitor test | `sdkconfig.hwtest` | `POST /test/hostwatch?pi=down\|ok&router=down\|up&cerbo=silent&bus=silent` - fakes the monitor inputs for 10 min (real thresholds) to prove DO1 -> AL-13 (ANQ-23) |

Build each in its own dir, e.g. `idf.py --no-ccache -B build-outtest "-DSDKCONFIG=build-outtest/sdkconfig"
"-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.secrets;sdkconfig.outtest" build`, push with
`--bin build-outtest\anchor_box.bin`, and push the normal `build\anchor_box.bin` straight back after the test.
Any output test needs Lee's yes for that test.

**After editing `main/Kconfig.projbuild`** run `idf.py ... reconfigure` (same `-B` / `-DSDKCONFIG*` arguments) before
building: on 10-03 a plain `build` did not pick up a new option, and nothing warned. Check the generated
`sdkconfig` has the option before trusting the image.

## USB (layout change, recovery) - at the boat, with Lee

The box shows up as COM6 (Espressif USB, VID 303A). Logs come over the same cable.

* Backup first: `python -m esptool --chip esp32s3 -p COM6 -b 921600 read-flash 0 0x1000000 backup.bin`, then
  `verify-flash 0 backup.bin`.
* Full flash: `idf.py --no-ccache "-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.secrets" -p COM6 -b 921600 flash`.

## What the first flash found (2026-10-02)

* Chip: ESP32-S3 rev 0.2, 16 MB flash, 8 MB octal PSRAM.
* Touch works (`gt911: product id '911'`, axes right).
* Memory lessons: Wi-Fi + 2 x 40-line draw buffers did not fit the internal RAM - the display now starts first with
  2 x 20 lines, Wi-Fi buffers live in PSRAM, and a Wi-Fi failure is never fatal. The RSA signature check needs a
  12 KB HTTP task stack (4 KB crashed).
