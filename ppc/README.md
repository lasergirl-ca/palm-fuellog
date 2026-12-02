# FuelLog for Pocket PC

A Windows Mobile 5 and 6 version of FuelLog, built on the Palm version's own core. The
record formats, the maths, the dates, stats, reports, service rules, points and sync rules
are the files in `../src`, compiled unchanged; this folder adds storage and the windows.

Status: **P7, Sync.** It does what the Palm version does with one log: the fill list, New
and Edit Fill with points, vehicles, rewards programmes, the service log and its reminder,
Preferences, Stats, Reports and Graphs, CSV, XLSX and PDF export, CSV, XLSX and XLS import,
backup sets either device can restore, and Sync with a Palm or another Pocket PC through a
`.fuel` file. P1 to P3b ran on a Windows Mobile 5 and a Windows Mobile 6 device (Nov 12,
2026); P4 onwards have not run on one yet, and are to be checked on the devices together.

## How it fits with the Palm version

- **Same data.** The Pocket PC keeps its log as the Palm's own `.pdb` files, in
  `\My Documents\FuelLog`: `FuelLog-ZFlg.pdb`, `FuelVeh-ZFlg.pdb`, `FuelPgm-ZFlg.pdb`,
  `FuelSvT-ZFlg.pdb`, `FuelSvL-ZFlg.pdb` and `FuelDel-ZFlg.pdb`. A backup set from a Palm
  opens here as it is, and a set written here restores on a Palm.
- **Same rules.** `store/db.c` gives the calls of the Palm's `src/db.h` over those files:
  sorted adds, the sync trailer (uid, modified, clock shift) stamped on every write,
  tombstones for deletions. `app/fillview.c` is the Palm fill list's logic and
  `app/filledit.c` the Palm fill form's (`src/fill_form.c`), both without a window, so
  they are tested on the Mac.
- **Proved on the devices.** Twelve of the Palm build's host test suites run unchanged on a
  Windows Mobile 5 and a Windows Mobile 6 device (`docs/spikes/SP9.md`).

## Build

```
ppc/dev.sh image          # once: the build box
ppc/dev.sh build          # ppc/build/out/FuelLog.exe (and hello.exe, coretest.exe)
make -C ppc dist          # ppc/build/out/FuelLog-<version>-PocketPC.zip, on the Mac
make -C ppc host-test     # the store, the list and the fill form's rules, on the Mac
```

The version is the Palm build's (`VERSION` in `rsc/fuellog.rcp`) and shows in Menu, About.
`dist` zips `FuelLog.exe` with `bundle/Install.txt`; every release attaches that zip beside the
`.prc` and copies it into `releases/`.

The compiler is CeGCC's `arm-mingw32ce` (GCC 9.3.0) in a Docker volume; see `dev.sh` and
`docs/spikes/SP9.md` for where it comes from. `make test` at the top runs the host tests too.

## Install and try

1. Copy `FuelLog.exe` to the device (ActiveSync, or a storage card) and tap it in File
   Explorer. There is no installer yet. Released builds come as
   `FuelLog-<version>-PocketPC.zip` on the GitHub releases page.
2. With no log on the device it says "No fills yet". To bring the Palm's log across: on the
   Palm, Export, Back up now; put the Palm's card in the Pocket PC; Menu, Use Palm backup.
   It takes the newest set under `\<card>\PALM\Programs\FuelLog\Backup`. Without a card
   slot that fits, copy the `.pdb` files of a set into `\My Documents\FuelLog` instead.
   Or start a log here: New on an empty log makes a first vehicle, "My car".
3. The list shows Date, Odo, volume, Total and economy, newest first; the picker at the top
   chooses a vehicle or All vehicles; the footer shows the average and this month's spend.
   Menu, About counts the records.
4. **New** (left soft key) opens New Fill; a tap on a row opens that fill. Any two of
   volume, price and total give the third, and the hint beside Price says which was worked
   out. A blank odometer is taken from the trip. **Save** is the left soft key; Menu holds
   Cancel and, for a fill already in the log, Delete. Every save is written to the `.pdb`
   files at once.

5. **Menu, Preferences** sets the units (distance, volume, economy, price per litre or
   gallon, price in dollars or cents), the home currency and the currency a new fill
   starts in. They start at the Palm's defaults (km, litres, cents, CAD), because the
   Palm's own Prefs do not travel in a backup set, and are kept in the registry under
   `HKEY_CURRENT_USER\Software\FuelLog` with the vehicle the list shows and the last
   payment, currency and exchange rates.
6. **Menu, Vehicles** lists the vehicles with their fill count and last odometer; a tap
   opens one, New makes one (sixteen at most), and Show archived brings back the hidden
   ones. A vehicle with fills can be archived but not deleted, as on the Palm.

7. **Menu, Programmes** lists the rewards programmes, most used first, with the balance
   and either what expires by the end of next month or the earn rule. A tap opens Edit
   Programme (the Palm's form: earn rule, payment, auto-apply, redemption, expiry,
   opening balance, import aliases); Menu there archives a programme with fills, restores
   an archived one, or deletes one no fill uses. A new, empty log starts with the Palm's
   six presets, as the Palm does.
8. **Points** on the fill form is a button: it opens the Points page for that fill, up to
   four programmes, each with earned and redeemed points and a hint ("auto: 10 pts/L x
   40.00 L", "redeem: $1.00 off"). OK keeps the rows and takes the redemptions off the
   total; Cancel puts them back as they were. A new fill starts with its auto-apply
   programmes for its payment and currency, as on the Palm.
9. **Menu, Stats, Reports, Graphs** are the Palm's three pages, each under the vehicle
   picker and each with Done and a Menu that moves between them. Stats is the Palm's list
   of figures (economy and spend in large type, then distance, fuel, prices, cost per
   100 km with and without service, points). Reports is the table by month, by year (twelve
   at a time) or for a date range, with < and > to step, the total, and the breakdowns by
   vehicle, payment and currency. Graphs plots economy per full-to-full segment, price per
   fill or spend per month, one line per vehicle under All vehicles; a tap names the
   nearest point, and the unit picker over the economy graph sets the Prefs unit.
10. **Menu, Service** is the Palm's Service screen for one vehicle: each service type with a
   green, yellow or red badge and when it is due (by distance at the vehicle's pace, or by
   months), most urgent first; Log (left soft key) records a visit, Menu has New service and
   History. A service with a visit opens its History (the gaps between visits, flagged when
   one ran past the interval); one without opens its Service Type. A vehicle's first visit
   to Service installs the Palm's presets. When a service is Soon or Overdue the fill list
   shows a banner line that opens Service, and a fill that tips a service over says so once.
   A service with Alarm when due ticked sets a Windows Mobile reminder for 9 am on its due
   date (a dialog and a sound, with FuelLog's icon to tap), replaced whenever anything changes.
11. **Menu, Export and backup** writes the Palm's CSV, XLSX (five sheets) or PDF report of
   all fills or one vehicle, one year or one programme's fills (Export, the left soft key).
   Save to is this device (`\My Documents\FuelLog\Export`) or a storage card, where the
   files go in the Palm's own folders (`\<card>\PALM\Programs\FuelLog\Export` and
   `Backup`), so a card carries them between a Palm and a Pocket PC. Menu, Back up now makes
   a set the Palm can restore; Menu, Restore lists the sets there, a Palm's included. With
   the weekly backup ticked, closing FuelLog makes a set when a week has passed, on the card
   when there is one; Sets kept prunes the oldest.
12. **Export and backup, Menu, Import a file** lists the CSV, XLSX and XLS files in the
   Import folder on the device (`\My Documents\FuelLog\Import`), on each card
   (`\PALM\Programs\FuelLog\Import`, where the Palm looks) and in My Documents. A tap reads
   the file and shows the Palm's preview: rows ready, those already in the log, new vehicles
   and programmes, and each error by line. Import (left soft key) adds the ready rows; a file
   with the paper form's KB Points column has a picker above the preview for the programme
   it counts for.
13. **Sync.** Export and backup, Menu, Sync to a file writes this device's whole log with
   its deletions as `FuelLog-YYYYMMDD.fuel` in the Sync folder (on the card, the Palm's
   `\PALM\Programs\FuelLog\Sync`). The Palm reads it with Export, Choose a file; a Palm's
   own (Export, Sync, Send to SD card) is listed here in Import or sync a file. Taking one
   applies the Palm's sync rules (the newer edit wins, deletions travel) and offers to
   write this side back beside it. Beaming to or from a Palm is not here: Windows Mobile's
   infrared speaks IrOBEX and the Palm's Exchange Manager beam is untested against it.

14. **Notes, plate and VIN.** A vehicle has Plate, VIN and Note rows; a service type has a
   Note row (fills and visits had theirs already). Any fill, vehicle, service type or visit
   with a note is marked by a short bar at the left edge of its row in the fill list,
   Vehicles, Service and History. The Palm keeps the same fields, and they travel in
   backups and sync files both ways.
15. **Service log PDF.** Service or History, Menu, Service log PDF writes the vehicle's whole
   service record as `FuelLog-YYYYMMDD-service.pdf` in Export (on the card when there is
   one): plate, VIN, odometer and note; each service type with its interval, when it was
   last done and when it is next due, and its note; then every visit with what was done,
   the shop, the cost and its note; and the total. The Palm writes the same file.

Two places where this form deliberately differs from the Palm's, both found while porting:
the previous odometer shown for an edited fill is that vehicle's fill before it (the Palm
takes the record before it, whichever vehicle that is), and emptying a quantity field to
retype it leaves it empty (the Palm refills it from the other two).

## Layout

```
dev.sh, Dockerfile   the build box
Makefile             ARM targets, and host-test for the Mac
store/pdbfile.c      a .pdb file read whole and written whole
store/db.c           FuelLog's six databases over those files
app/fillview.c       what the fill list shows (plain C, host-tested)
app/filledit.c       New and Edit Fill's rules (plain C, host-tested)
app/vehedit.c        the vehicle list's rows and Edit Vehicle's rules (host-tested)
app/pgmedit.c        programme balances, expiry, the list and Edit Programme's rules (host-tested)
app/statsview.c      Stats as lines of text (host-tested)
app/reportview.c     Reports as lines of text, and the report periods (host-tested)
app/graphview.c      the graphs' points, ranges and axis labels (host-tested)
app/svcview.c        what is due, the Service and History rows, Service Type and Log Service (host-tested)
app/exportfile.c     the Palm's CSV, XLSX and PDF exporters, ported over the store (host-tested)
app/backupfile.c     backup sets and restore (host-tested)
app/importfile.c     the Palm's CSV, XLSX and XLS import, ported over the store (host-tested)
app/syncfile.c       the Palm's sync bundle and its apply, ported over the store (host-tested)
store/dirs.c         folders and whole files, Windows CE and POSIX
app/settings.c       Prefs as the bytes kept in the registry (host-tested)
app/main.c           the window: its pages (list, fill, Points, Stats, Reports, Graphs, Service, Export, Preferences, vehicles, programmes)
app/app.rc           the icon, and the hi-res flag for VGA devices
app/FuelLog.ico      the Palm's icon, built by tools/mkicon.py
tests/test_store.c   host tests against the fixture set tools/mkpdb writes
tests/test_filledit.c  host tests of the fill form's rules on a copy of that set
tests/test_vehedit.c   host tests of the Prefs bytes and the vehicle rules
tests/test_pgmedit.c   host tests of the programme rules and the presets
tests/test_views.c     host tests of Stats, Reports and Graphs (VIEWS_DUMP=1 prints the lines)
tests/test_service.c   host tests of the service model
tests/test_files.c     host tests of export, backup and restore; check_export.py reads the XLSX
tests/test_import.c    host tests of import: the exporter's CSV and XLSX read back, errors, KB Points, XLS
tests/test_syncfile.c  host tests of sync files: two logs synced both ways, an empty log, bad files
hello/, coretest/    the SP9 spike programmes
tools/mkicon.py      the icon from rsc/icons/icon44x44x8.bmp (standard-library Python)
```

## Plan

| Slice | What | State |
|---|---|---|
| P1 | The .pdb store; the fill list; taking a Palm backup set | Works on both devices (Nov 12, 2026) |
| P2 | New and Edit Fill, with any two of volume, price and total giving the third; delete | Works on both devices (Nov 12, 2026) |
| P3 | Vehicles; Prefs (units, currency), kept in the registry | Works on both devices (Nov 12, 2026) |
| P3b | Programmes and the Points page on a fill | Works on both devices (Nov 12, 2026) |
| P4 | Stats, reports and graphs | Built; device check pending |
| P5 | Service types, visits, the due list and a reminder | Built; device check pending |
| P6a | CSV, XLSX and PDF export; backup and restore | Built; device check pending |
| P6b | CSV, XLSX and XLS import | Built; device check pending |
| P7 | Sync with a Palm or another Pocket PC through a `.fuel` file on a card; beaming if IrOBEX allows | Sync files built, device check pending; beaming not attempted |
| P8 | VGA and landscape pass, an icon, a CAB installer | Icon, rotation and landscape columns built, device check pending; no CAB (below) |
| P9 | Plate, VIN and notes on vehicles and service types; note marks on the lists; the service log PDF | Built; device check pending |

## What to check on the devices (Tab)

1. With a keyboard, Tab on a fill, vehicle, programme, service or Preferences form moves to
   the next box and Shift-Tab to the one before; an edit box's text is selected, so typing
   replaces it; the form scrolls to show the box.
2. Tab on the fill list or another list page does nothing unexpected.

## What to check on the devices (P9)

1. Menu, Vehicles, a vehicle: Plate, VIN and Note rows. Fill them, Save, open it again:
   they are back. The vehicle's row in Vehicles has a short bar at its left edge.
2. Service, a service type (or History, Menu, Intervals): a Note row; with a note its row in
   Service is marked. A visit with a note is marked in History, a fill with one in the list.
3. Service, Menu, Service log PDF: the file is in Export on the card (or
   `\My Documents\FuelLog\Export`); open it on a PC. Every visit, the notes under them,
   and the plate and VIN at the top.
4. Sync to a file, take it on the Palm (rc12 build): the vehicle's plate, VIN and note and
   the service type's note are there. The same the other way.

## What to check on the devices (P8)

1. File Explorer and the Start menu show FuelLog's red fuel can rather than a blank icon.
2. On a device that rotates (or with Settings, Screen, Landscape): the list, the forms and
   the graphs fill the turned screen, and the fill list's columns widen to use it.
3. On a VGA device: text and controls are the same size as on QVGA, not doubled or tiny.

### Why there is no CAB yet

A Windows Mobile 5 or 6 Pocket PC installs a CAB through a binary setup file that
Microsoft's Cabwiz (a Windows program) writes from an .inf file. The text alternative, a
`_setup.xml` provisioning document, relies on the FileOperation configuration service
provider, which Microsoft documents as "not available on Windows Mobile-based Pocket PC".
So FuelLog.exe is still copied over by hand; a CAB needs Cabwiz run on Windows (or a
reimplementation of its binary format checked on a device).

## What to check on the devices (P7)

1. On the Palm (rc10 or later): Export, Sync, Send to SD card. Card into the Pocket PC;
   Export and backup, Menu, Import or sync a file: the `.fuel` is listed under the card.
   Taking it says what was added, updated and deleted; Yes writes this side back.
2. Card back into the Palm: Export, Choose a file, the Pocket PC's `.fuel`: the Palm says
   0 added, 0 updated, 0 deleted when nothing changed in between.
3. Edit a fill on the Pocket PC, delete another, Sync to a file, take it on the Palm: the
   edit and the deletion arrive. The same the other way.

## What to check on the devices (P6b)

1. Export a CSV here, then Menu, Import a file: the CSV is listed under Import or the card.
   Tapping it says every row is already in the log; Cancel.
2. Copy a CSV or XLSX the Palm exported (or one from Excel) into My Documents by
   ActiveSync: it is listed under My Documents, and the preview counts its rows, new
   vehicles and programmes. Import adds them; the list shows them in date order.
3. A file with a bad row (a letter in an odometer) lists the line and skips just that row.
4. The paper form's CSV with a KB Points column shows the programme picker over the preview.

## What to check on the devices (P6a)

1. Menu on the list has Export and backup. With the Palm's card in, Save to names the card
   and the folder under it.
2. Export a CSV, an XLSX and a PDF. Each says its name and size. Copy them to a computer:
   the CSV and XLSX open in Excel with accented notes intact, the PDF has the summary, the
   log pages and the economy graph.
3. Export one vehicle, one year, and one programme's fills: each has only those rows.
4. Back up now, then put the card in the Palm: Export, Restore lists the set and restores
   it. Make a backup on the Palm and Restore it here: the log matches the Palm's.
5. Tick Back up each week on closing, close FuelLog with Menu, Exit: a set appears when a
   week has passed since the last (set the device date ahead to see it).

## What to check on the devices (P5)

1. Menu on the list has Service. Service shows the vehicle's services with the Palm's badges
   and dates; the header gives the odometer and pace, the bottom line the last visit.
2. Log: today's date, the odometer from the last fill ("Odo (last fill)"), one tick box per
   service. Tick one: the Next line names when it is due again. Save: the list follows.
3. Tick Other with a new name: Save asks whether to track it; Yes makes it a service type.
4. A row with a visit opens History; Menu, Intervals opens its Service Type; a tap on a
   visit opens Edit Visit with Delete in its Menu.
5. Service Type: the summary lines say when it is due and when the warning starts. A type
   with visits archives; one without deletes after asking.
6. A service due within its warning shows the banner over the fill list; tapping it opens
   Service.
7. Tick Alarm when due, save: Settings, Sounds & Notifications or the Notifications list
   shows FuelLog's reminder for 9 am on the due date. (To see it fire, set a short
   interval so the due date is tomorrow, then change the device date.)

## What to check on the devices (P4)

1. Menu on the list reads Stats, Reports, Graphs, then Vehicles, Programmes, Preferences.
2. Stats for each vehicle and for All vehicles: the same figures as the Palm's Stats for
   the same log and units. Scroll to the Points lines at the bottom.
3. Reports, Monthly: this year's months with fills, the Total, Distance and average price;
   < and > step a year. Yearly shows twelve years. Range shows two date pickers; picking a
   From after the To moves the To with it.
4. Under All vehicles, Reports adds By vehicle; By payment and By currency always show.
5. Graphs, Economy: a line of dots with the dashed mean, labels at the left, months along
   the bottom. Tap a dot: a box names its date and value; tap it again to clear.
6. Change the unit over the economy graph to MPG (US): the graph, Stats and the fill list
   all follow. One electric car shows "kWh/100 km" without a picker.
7. Price per fill and Spend per month plot; under All vehicles the price graph has a
   coloured line per vehicle and a legend.
8. Changing the vehicle picker on any of the three pages changes the other two and the list.

## What was checked on the devices (P3b, Nov 12, 2026: works on both)

1. Menu reads Vehicles, Programmes, Preferences, Use Palm backup, About, Exit.
2. Programmes: the Palm's programmes with the same balances as the Palm's Programmes
   list; soft keys Done and New. Swipe the list sideways to see the rule or expiry column.
3. A tap opens Edit Programme with the Palm's figures. Redeem None hides the Points and
   value rows; Per volume shows Per, Up to and Cap; Expires After months shows Months;
   Counts in Money relabels Earn and Opening.
4. Change a programme's earn rate, Save: the list's rule follows. Menu, Archive on one
   with fills: it moves to the bottom marked archived; Menu, Restore brings it back.
5. New Fill: the Points button names the auto-apply programme and its points, and follows
   the volume as it is typed (10 a litre for Petro-Points).
6. Tap Points: one row per programme with Earned, Redeemed and a hint. Type 1000 in
   Redeemed for Petro-Points: the hint reads "redeem: $1.00 off" and the line at the
   bottom "Total less $1.00 in points". OK: the fill's total is a dollar less and its hint
   reads "total less points". Save, and edit the fill again: the redemption is kept.
7. On the Points page, Add a programme, then set its Programme back to (none): the row
   goes. Cancel: the fill's points are as before the page opened.
8. A US-dollar fill starts without Petro-Points; a Card-only programme comes and goes
   with Cash and Card.

## What was checked on the devices (P3, Nov 12, 2026: works on both)

1. Menu now reads Vehicles, Preferences, Use Palm backup, About, Exit.
2. Preferences: seven pickers, soft keys Save and Cancel. Change Economy to MPG (US) and
   Distance to miles, Save: the list's Odo column and economy column follow, and the
   footer's average. Cancel changes nothing.
3. Close FuelLog and start it again: the units are still as set, and the vehicle picker
   is on the vehicle it showed.
4. Preferences, Price as Dollars: New Fill's price label reads "Price $/L:" and a typed
   1.789 gives the same total as 178.9 did in cents.
5. Vehicles: each vehicle with its type, fill count and last odometer; soft keys Done and
   New. A tap opens Edit Vehicle with its name, type, starting odometer and tank.
6. In Edit Vehicle, change Type to Electric: the tank row reads Battery kWh, the Fuel row
   goes and Home c/kWh appears. Plug-in hybrid shows both Fuel and Home c/kWh.
7. A vehicle with fills has no Delete in its Menu and says why at the bottom; tick
   Archived, Save: it leaves the list and the pickers, and Show archived brings it back.
8. New vehicle, Save: it is in the list page's picker and in New Fill's. Delete it from
   its Menu (it has no fills).
9. A saved fill's payment and currency are what the next New Fill starts with, even
   after closing and starting FuelLog.

## What was checked on the devices (P2, Nov 12, 2026: works on both)

1. The soft keys read New and Menu. A tap anywhere on a row opens Edit Fill with that
   fill's figures; Menu, Cancel goes back and the list is unchanged.
2. New: the title says New Fill, the keyboard comes up with the cursor in Odometer, and the
   hint beside it shows the vehicle's previous reading. With the keyboard up, the form
   scrolls and the field being typed in stays in view, down to Note.
3. Type a volume and a price: Total fills in and the hint says "total calculated". Type the
   total instead of one of them: the third follows. Points shows what the fill earns.
4. Leave Odometer blank and type a trip: the hint says "odo" and a reading, and Save stores
   that reading. Type an odometer that disagrees with the trip: Save asks which to keep.
5. Save: the list comes back with the new fill in date order, and its economy is filled in.
   Close FuelLog and start it again: the fill is still there.
6. Edit a fill, change the date with the date picker, Save: the row moves. Menu, Delete on
   a fill removes it after asking.
7. The date and time pickers work with the stylus; unticking the time stores no time.
8. Currency USD: a Rate row appears, the unit beside Volume changes to US gal, and the
   price label reads per gal. An electric car's form says Energy kWh, Where and Bill.
9. A set edited here still restores on the Palm (copy the six `.pdb` files into a new
   folder under `/PALM/Programs/FuelLog/Backup` on the card; on the Palm, Export,
   Restore, and pick that folder).

## What was checked on the devices (P1, Nov 12, 2026: works on both)

1. `FuelLog.exe` starts, the title bar says FuelLog, and the soft keys read About and Menu.
2. Menu, Use Palm backup finds the Palm's newest set and asks before using it.
3. The list matches the Palm's fill list for the same log: same rows, same figures. The
   economy column is km/L (KPL) whatever the Palm's Prefs say.
4. The vehicle picker narrows the list; an electric car's volume column reads kWh.
5. The footer's month total matches the Palm's for the same vehicle.
6. Opening the on-screen keyboard and closing it leaves the list laid out properly.
7. Starting FuelLog a second time brings the first window forward.
