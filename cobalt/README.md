# FuelLog for Palm OS Cobalt 6.1 (native ARM)

A native ARM build of FuelLog for Palm OS Cobalt 6.1, first for the Cobalt T|X (the
PalmTX-Cobalt project). The 68K `FuelLog.prc` already runs on Cobalt through PACE; this
build drops the emulation and the 68K limits (code sections, 32 KB of globals, 16-bit
`int`) and gets Zoë's Cobalt-style icon. Spike SP10 (`docs/spikes/SP10.md`) has the
toolchain and what the porting guide asks for.

## Where it stands

- **SP10, the core self-test**: `FuelLogCore.prc` builds; device run pending.
- **The app**: `FuelLog.prc` builds natively from the shared `src/` (rc14, Dec 1, 2026):
  every form, alert and menu of the Palm build, the Cobalt icon, 160 x 160 layout.
  Device run pending.

## Build

Needs Wine (`brew install --cask wine-stable`), and the Palm OS Developer Suite 1.2 and
the Palm OS Cobalt 6.1 SDK under `~/Code/PalmTX-Cobalt/reference/` (or `COBALT_REF=...`).

```
make docker             # at the top first: the PilRC resources in build/
make -C cobalt          # cobalt/build/out/FuelLog.prc, the app
make -C cobalt core     # cobalt/build/out/FuelLogCore.prc, the self-test
make -C cobalt icons    # icons/icon-*.bmp from icons/FuelLog.svg (uses the Mac's sips)
```

`./pods TOOL args` runs any PODS tool under Wine (`./pods pacc -help`).

## Layout

```
Makefile          the Release Device build, after the SDK's makefile-engine.mk
pods              runs a PODS tool under Wine
shim/PalmOS.h     the SDK's PalmOS.h plus the Palm OS 5 calls src/ makes, mapped to Cobalt's
app/              cobalt.c (what the shim calls), FuelLog.xrd (icon, stack), FuelLog.sld
coretest/         SP10: the host suites on the device (CoreTest.c, .xrd, .sld)
icons/            FuelLog.svg (the artwork) and the 16-bit launcher bitmaps
tools/mkicon.py   the bitmaps from a 1024 px rendering of the SVG
tools/binprc.py   PilRC's .bin files into a resource .prc for GenerateXRD
```

## How the shared code builds for Cobalt

`src/` is compiled unchanged apart from `#ifdef FUELLOG_COBALT` in two places: the
device halves of `prefs` and `sync`, and `db.c`'s AppInfo access (Cobalt has no local
IDs). Everything else goes through `shim/PalmOS.h`, which the Makefile puts ahead of
the SDK headers:

- the SDK's own `DataMgrCompatibility.h` and `MemoryMgrCompatibility.h` (the card-number
  Data Manager calls) and the VFS `V40` calls;
- forms and alerts get the app's resource database (`FrmGotoForm(gAppDB, id)`);
- `AlmSetAlarm` and `SysCurAppDatabase` lose the card number;
- the Palm OS 5 input area calls do nothing, so forms keep the 160 x 160 layout (C7);
- preferences go through `app/cobalt.c`, which swaps the 16 and 32-bit fields of
  `FuelPrefs`. The 68K app saves the struct big-endian; the layout is otherwise the
  same on ARM (checked at compile time), so both apps read each other's settings.

## Data between 68K FuelLog and the native app

Every record, AppInfo block, beam, `.fuel` sync file and backup `.pdb` is packed
byte by byte, big-endian (`src/records.c`, `beam.c`, `sync.c`), never as a raw struct.
The records suite checks each field at its byte offset, so a pass on the Cobalt T|X
proves the native app writes exactly what the 68K app writes. Both ways work:

- **Same device**: same creator `ZFlg` and database names. Installing the native app
  replaces the 68K one and opens its log and settings; going back works the same way.
- **Beam and Sync, between devices**: kind 1 Log and kind 3 Sync bundles, through IR,
  Bluetooth or a `.fuel` file. Not yet possible on the Cobalt T|X (no IR, Bluetooth
  or card there).
- **Backups**: a backup set from either restores on the other, through the card.
- **Today on the Cobalt T|X, HotSync**: the six databases carry the backup bit, so a
  HotSync copies `FuelLog-ZFlg.pdb`, `FuelVeh-ZFlg.pdb` and the rest to the desktop's
  Backup folder. Installing those `.pdb` files on the other device moves the whole log.


## Device checks (rc14, the Cobalt T|X)

1. With the 68K FuelLog and a log on the device, HotSync `FuelLog-1.0rc14-Cobalt.prc`.
   The Launcher shows one FuelLog, with the round pump icon; it opens the same log, the
   same units and currency, the same vehicle (the settings came through the byte swap).
2. About says "1.0 rc14 for Palm OS Cobalt".
3. Add, edit and delete a fill; Tab moves between fields on the IR keyboard; Stats,
   Reports and Graphs draw; a service with an alarm rings.
4. HotSync, then install the 68K `FuelLog-1.0rc14.prc` again: it opens the log with the
   native app's changes and settings.

## Plan

Each slice ends in a `.prc` Zoë can HotSync. Data stays the Palm's: same creator `ZFlg`,
same database names and record formats (`src/records.c` packs big-endian byte by byte),
so on a Cobalt device the native app replaces the 68K one and opens its log.

| Slice | What | Notes |
|---|---|---|
| SP10 | Toolchain, core self-test, icon | Built; device run pending |
| rc14 | C1 to C4 at once: the whole app through the shim | Built; device run pending |
| C1 | App shell: launch, prefs, the six databases, the fill list | Resources from `rsc/fuellog.rcp` through PilRC, GenerateXRD and PalmRc; `*_SEC` empty; the Cobalt calls (`FrmInitForm(gAppDB, …)`, no card numbers) behind a small shim header so `src/` stays shared |
| C2 | Fill form with points, vehicles, programmes, prefs, setup | Tab between fields comes from the shared `AppScrollEvent`; Cobalt also has form navigation resources |
| C3 | Stats, reports, graphs | Custom drawing: legacy windows first, `frmUpdateEvent` later |
| C4 | Service and its alarm | `AlmSetAlarm` without a card number; the reset relaunch |
| C5 | Export, import, backup on the card | Needs the Cobalt T|X's SD card (PalmTX-Cobalt storage work) |
| C6 | Sync and beaming | Needs IR or Bluetooth on the Cobalt T|X; the `.fuel` file through the card first |
| C7 | 320x480 layout, release bundle | `FuelLog-<version>-Cobalt.prc` beside the `.prc` and the Pocket PC zip |
