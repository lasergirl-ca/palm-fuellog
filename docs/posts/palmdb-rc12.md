FuelLog 1.0 rc12: notes, plate and VIN, a service log PDF, and a sync reset fix

**Download:** https://github.com/lasergirl-ca/palm-fuellog/releases/tag/v1.0-rc12

**Source:** https://github.com/lasergirl-ca/palm-fuellog

Install `FuelLog-1.0rc12.prc` over any earlier build; your fills, vehicles and settings carry over.

**If you sync between Palms, upgrade every one of them before the next sync.** Older builds can read the new fields, but they drop them when they save a vehicle or service type.

## What's new

- **Sync no longer resets the receiving Palm.** If FuelLog was open on the fill list, Export or Service when a sync arrived, the whole sync, its summary and a Send back all ran inside the beam receive, and that could reset the Palm. The sync is now applied once the beam has finished.
- **Plate and VIN** fields on Edit Vehicle.
- **Notes on vehicles and service types**, to go with the notes fills and visits already had. Any row with a note gets a small bar at its left edge in the fill list, Vehicles, Service and History, so you can see at a glance which ones have something written. Notes, plates and VINs travel with sync, beams and backups.
- **Service log PDF.** History has a new **PDF** button that writes the vehicle's service log to the card as `FuelLog-YYYYMMDD-service.pdf`. It lists the plate, VIN and odometer, each service type with its interval, when it was last done and when it is next due, and every visit with its services, shop, cost and notes, with the total at the end. Handy to hand over with the car.
- **Exchange rates** built into the app are refreshed to the ECB table of 2026-11-19.

## New: a Pocket PC build

FuelLog now has a Windows Mobile 5 and 6 version, on the same code and the same data files. Download `FuelLog-1.0rc12-PocketPC.zip` from the same release page, copy `FuelLog.exe` to the device and tap it; `Install.txt` in the zip has the details. Menu, Use Palm backup takes your Palm's log from its SD card, and after that the two stay in step with Sync through a `.fuel` file on the card. It has the fill list, points, vehicles, stats, reports, graphs, service with reminders, CSV/XLSX/PDF export, import and backups. Beaming to a Palm is not there yet, and there is no CAB installer yet.

The basics have run on a WM5 and a WM6 device; everything from Stats onward is new and untested on a device, so reports are very welcome.

## Where it stands

rc12 passes all the tests on the Mac, but I have not had it on a device yet. If you try it, these are the things I would most like to hear about:

- A sync between two Palms with FuelLog open on the receiving one, then **Send back**.
- The service log PDF opened on your computer.
- Plate, VIN and notes surviving a sync, a backup and a restore.

Bugs and screenshots go to the GitHub issues, or reply here.

Credits: Zoë Leto and Andrew Culwell. Licence: GNU GPLv3.
