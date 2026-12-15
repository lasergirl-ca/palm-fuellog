# Releases

Built .prc files, one per tagged release. Copy the file to `/PALM/Launcher/` on the SD card
and tap it in the Launcher's card view, or install it with `pilot-xfer -i`.

From rc12 each release also has a Pocket PC build for Windows Mobile 5 and 6,
`FuelLog-<version>-PocketPC.zip`: `FuelLog.exe` and `Install.txt` (copy the .exe to the device
and tap it; there is no CAB yet). It is made by `ppc/dev.sh build` then `make -C ppc dist`.

From rc14 there is also a native build for Palm OS Cobalt 6.1, `FuelLog-<version>-Cobalt.prc`
(`make -C cobalt`, see `cobalt/README.md`). It is a separate app (creator `zflg`) on the same
data as the Palm build. A native Cobalt program goes into the Cobalt image's store; HotSync
does not install it. So far it has run only in an emulator.

| File | Tag | Notes |
|---|---|---|
| FuelLog-1.0rc14-Cobalt.prc | v1.0-rc14 | First native Palm OS Cobalt 6.1 build: the whole app on the shared code, the new round icon, forms that follow the input area to the full height. Reads and writes the Palm build's log, settings, sync files and backups. Run in an emulator only. |
| FuelLog-1.0rc14-PocketPC.zip | v1.0-rc14 | Tab and Shift-Tab move between the boxes of a form. Built-in ECB rates refreshed. |
| FuelLog-1.0rc14.prc | v1.0-rc14 | Tab and Shift-Tab on an IR keyboard (and the Graffiti next and previous field strokes) move between fields, scrolling the form and selecting the text. Built-in ECB rates of 2026-12-15. There is no rc13. Not yet checked on a device. |
| FuelLog-1.0rc12-PocketPC.zip | v1.0-rc12 | First Pocket PC bundle: slices P1 to P9 (everything the Palm has except beaming; sync with a Palm goes through a `.fuel` file). P1 to P3b checked on WM5 and WM6 devices; P4 to P9 not yet. |
| FuelLog-1.0rc12.prc | v1.0-rc12 | A sync received while FuelLog is open is applied after the beam finishes, not inside it (the cause of resets on Send back). Vehicles have a plate, VIN and note, service types a note; noted rows are marked in the lists. History, PDF writes the vehicle's service log. Upgrade every Palm and the Pocket PC before syncing. Not yet checked on a device. |
| FuelLog-1.0rc11.prc | v1.0-rc11 | XLSX exports with accented text (café, Montréal, €) open in Excel again. Import no longer writes a row its preview listed as "odometer lower than line N", and a file with a KB Points column no longer overruns its preview text. Built-in ECB rates refreshed. |
| FuelLog-1.0rc10.prc | v1.0-rc10 | The economy graph names its unit and has a popup to change it (L/100 km, km/L, MPG US, MPG Imp); it sets the Prefs economy unit, so Stats and the list follow. Built-in ECB rates refreshed. |
| FuelLog-1.0rc9.prc | v1.0-rc9 | Auto-apply adds only programmes in the fill's currency. Each fill and visit carries the clock shift its date was established under, so a restore or sync onto a DateFix Palm never moves a real old record and the migration only touches unmarked ones. |
| FuelLog-1.0rc8.prc | v1.0-rc8 | The fill form's price label reads "Price c/gal:" with gallons, so it no longer runs into its field. |
| FuelLog-1.0rc7.prc | v1.0-rc7 | Merge treats a record with a known uid as already present, so a Log bundle between synced Palms adds no duplicate; the fill list header no longer runs Total into MPG (reported by a LifeDrive user). |
| FuelLog-1.0rc6.prc | v1.0-rc6 | Sync between Palms (Beam, Bluetooth or a file on the card): edits and deletions travel both ways. Upgrade every Palm before syncing; do not restore an rc6 backup onto an older build. Also Beam in the send chooser. |
| FuelLog-1.0rc5.prc | v1.0-rc5 | British pound as a sixth currency (£, Exchange rates row, exports); built-in ECB rates of 2026-10-27. |
| FuelLog-1.0rc4.prc | v1.0-rc4 | Real dates on a Palm whose clock is set back 28 years, with DateFix (its offset is read) or by hand (detected); the date pickers, service alarm and existing records follow. |
| FuelLog-1.0rc3.prc | v1.0-rc3 | New Zealand dollar; built-in ECB exchange rates fetched at build time; Palm-style launcher icon; the 76 preset earns 2 KickBack points per US gallon on any payment. |
| FuelLog-1.0rc2.prc | v1.0-rc2 | rc1 plus the Export form fix: rows under the Done button are hidden until scrolled to. |
| FuelLog-1.0rc1.prc | v1.0-rc1 | First build with every milestone's code; M5 to M8 checked on the host only. Device checklist at the end of docs/M8.md. |
