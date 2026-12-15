# FuelLog for Palm OS Cobalt 6.1 (native ARM)

A native ARM build of FuelLog for Palm OS Cobalt 6.1, first for the Cobalt T|X (the
PalmTX-Cobalt project). The 68K `FuelLog.prc` already runs on Cobalt through PACE; this
build drops the emulation and the 68K limits (code sections, 32 KB of globals, 16-bit
`int`) and gets Zoë's Cobalt-style icon. Spike SP10 (`docs/spikes/SP10.md`) has the
toolchain and what the porting guide asks for.

It follows the PalmTX-Cobalt project's rules for native programs,
`~/Code/PalmTX-Cobalt/docs/building-cobalt-apps.md`. The one that shapes everything here:
**a native program reaches the T|X in Cobalt's store, inside the ROM image the card
loads, never by HotSync.** The project's packer places it there (`cobaltpack.py
--store-program FuelLog.prc@+`), as the emulator runs below do. HotSync installs only
68K programs, and those are gone at the next start.

**FuelLog stays a separate app for now** (Zoë, Dec 15, 2026): it is not part of the
PalmTX-Cobalt card build and is not handed to Packager. It ships as its own
`FuelLog-<version>-Cobalt.prc`. How a separate native app gets onto a T|X is open: the
guide lists a native program loaded from outside the store as not tried.

## Where it stands

- **SP10, the core self-test**: `FuelLogCore.prc` builds; not run.
- **The app**: `FuelLog.prc` builds natively from the shared `src/` with no compiler
  warnings: every form, alert and menu of the Palm build, the Cobalt icon, forms that
  follow the input area up to 160 x 226. **It runs in the emulator from the store**
  (Dec 14, 2026; below). Not on the device yet.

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
app/              cobalt.c (what the shim calls), FuelLog.xrd (icons, launch prefs), FuelLog.sld
coretest/         SP10: the host suites on the device (CoreTest.c, .xrd, .sld)
icons/            FuelLog.svg (the artwork) and the 16-bit launcher bitmaps
tools/mkicon.py   the bitmaps from a 1024 px rendering of the SVG
tools/binprc.py   PilRC's .bin files into a resource .prc for GenerateXRD
tools/cobaltui.py the decompiled screens for Cobalt: a frmb per form, the About line
```

## What the program is

| | | Why |
|---|---|---|
| Creator | `zflg` | The store refuses a creator whose place in its directory depends on letter case. |
| Database name | `FuelLogCobalt` | Not `FuelLog`, the 68K app's name, which HotSync may put beside it. The launcher shows "FuelLog". |
| Data | `ZFlg`, as the 68K app | `FuelLog-ZFlg` and the other five databases, the inbox, and the preferences keep the 68K app's creator and names, so both apps use one log. |
| Launch prefs | `alpf`, reset launch on | The reset launch sets the service alarm again. |
| Windows | a `frmb` per form | Main forms start at 160 x 160 and grow with the input area to 160 x 226; the two modal forms keep their size. |
| About | "FuelLog 1.0 rc14, a fuel log for Palm OS Cobalt on the T\|X." | The guide's first line, with FuelLog's own credit and licence after it. |
| Module data | 1.6 KB data, 31.9 KB bss | Fits the 68K build's 32 KB limit, so FuelLog's globals stay as they are. |

## How the shared code builds for Cobalt

`src/` is compiled unchanged apart from `#ifdef FUELLOG_COBALT` in three places: the
device halves of `prefs` and `sync`, `db.c`'s AppInfo access (Cobalt has no local IDs),
and `AppFormHeight`, which asks the window. Everything else goes through `shim/PalmOS.h`, which the Makefile puts ahead of
the SDK headers:

- the SDK's own `DataMgrCompatibility.h` and `MemoryMgrCompatibility.h` (the card-number
  Data Manager calls) and the VFS `V40` calls;
- forms and alerts get the app's resource database (`FrmGotoForm(gAppDB, id)`);
- `AlmSetAlarm` and `SysCurAppDatabase` lose the card number;
- the input area: the Palm OS 5 calls do nothing, and Cobalt sizes each form's window
  from its `frmb`. FuelLog's Palm OS 5 code already lays every form out for the height
  it is given (225 rows on a Palm T|X with the input area down), so the shim gives it the
  window's height as the display's, and Cobalt's `winResizedEvent` reaches the forms as
  the `winDisplayChangedEvent` they already handle, after the Form Manager has seen it;
- Exchange registers `.fuel` under the program's own creator, `zflg`;
- preferences go through `app/cobalt.c`, which swaps the 16 and 32-bit fields of
  `FuelPrefs`. The 68K app saves the struct big-endian; the layout is otherwise the
  same on ARM (checked at compile time), so both apps read each other's settings.

## Data between 68K FuelLog and the native app

Every record, AppInfo block, beam, `.fuel` sync file and backup `.pdb` is packed
byte by byte, big-endian (`src/records.c`, `beam.c`, `sync.c`), never as a raw struct.
The records suite checks each field at its byte offset, so a pass on the Cobalt T|X
proves the native app writes exactly what the 68K app writes. Both ways work:

- **Same device**: the native app (in the store) and a 68K FuelLog (HotSynced, until the
  next start) open the same `ZFlg` databases and settings, one at a time.
- **Beam and Sync, between devices**: kind 1 Log and kind 3 Sync bundles, through IR,
  Bluetooth or a `.fuel` file. Not yet possible on the Cobalt T|X (no IR, Bluetooth
  or card there).
- **Backups**: a backup set from either restores on the other, through the card.
- **Today on the Cobalt T|X, HotSync**: the six databases carry the backup bit, so a
  HotSync copies `FuelLog-ZFlg.pdb`, `FuelVeh-ZFlg.pdb` and the rest to the desktop's
  Backup folder. Installing those `.pdb` files on the other device moves the whole log.
  On the Cobalt T|X a HotSync install lasts until the next start, like any there; whether
  data a program writes there survives a start is a question for the PalmTX-Cobalt
  project.

## In the emulator (Dec 14, 2026)

PalmTX-Cobalt's `tools/uarm/own-run.sh NAME --binder-lock --store-program
.../cobalt/build/out/FuelLog.prc@+`, four runs, all with no debug break and no fault
from FuelLog (the RAM log's only fault is the Data Manager's `TranslationFault` at every
start, before any program runs). Seen on the screen:

- the launcher lists FuelLog with the round pump icon, among Cobalt's own;
- it opens on the Welcome form (no log in the image), laid out to the full 226 rows with
  Next and Skip at the bottom; choosing Graffiti 2 opens the input area and the buttons
  move up above it;
- Skip, the fill list, New (the fill form with its scroll bar), Stats, the menu, About.

Not tried there: entering a fill (no keyboard in the emulator), Graphs, Reports, Service
and its alarm, Tab on a keyboard, a log made by the 68K app.

## Device checks (once FuelLog can reach the device)

1. The launcher shows one FuelLog with the round pump icon; About says "FuelLog 1.0
   rc14, a fuel log for Palm OS Cobalt on the T|X."
2. Add, edit and delete a fill; Tab moves between fields on the IR keyboard; Stats,
   Reports and Graphs draw; a service with an alarm rings.
3. Close and open the input area on each form: the buttons stay at the bottom.
4. With a log from the 68K app (HotSync its `.pdb` backups in), the native app opens it,
   with the same units, currency and vehicle (the settings came through the byte swap).

## Plan

Data stays the Palm's: the `ZFlg` databases and record formats (`src/records.c` packs
big-endian byte by byte), so on a Cobalt device the native app opens the 68K app's log.

| Slice | What | Notes |
|---|---|---|
| SP10 | Toolchain, core self-test, icon | Built; device run pending |
| rc14 | C1 to C4 at once: the whole app through the shim; the rules of building-cobalt-apps.md | Runs in the emulator from the store; a separate app, not in the card build; not on the device |
| C1 | App shell: launch, prefs, the six databases, the fill list | Resources from `rsc/fuellog.rcp` through PilRC, GenerateXRD and PalmRc; `*_SEC` empty; the Cobalt calls (`FrmInitForm(gAppDB, …)`, no card numbers) behind a small shim header so `src/` stays shared |
| C2 | Fill form with points, vehicles, programmes, prefs, setup | Tab between fields comes from the shared `AppScrollEvent`; Cobalt also has form navigation resources |
| C3 | Stats, reports, graphs | Custom drawing: legacy windows first, `frmUpdateEvent` later |
| C4 | Service and its alarm | `AlmSetAlarm` without a card number; the reset relaunch |
| C5 | Export, import, backup on the card | Needs the Cobalt T|X's SD card (PalmTX-Cobalt storage work) |
| C6 | Sync and beaming | Needs IR or Bluetooth on the Cobalt T|X; the `.fuel` file through the card first |
| C7 | Full height (done in rc14), release bundle | `FuelLog-<version>-Cobalt.prc` beside the `.prc` and the Pocket PC zip |
