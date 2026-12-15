FuelLog 1.0 rc14: Tab between fields, and a first native Palm OS Cobalt build

**Download:** https://github.com/lasergirl-ca/palm-fuellog/releases/tag/v1.0-rc14

**Source:** https://github.com/lasergirl-ca/palm-fuellog

Install `FuelLog-1.0rc14.prc` over any earlier build; your fills, vehicles and settings carry over. There is no rc13.

## What's new

- **Tab moves between fields.** With an IR or other keyboard, Tab goes to the next field down the form and Shift-Tab to the one above, wrapping at the ends. The Graffiti next-field and previous-field strokes do the same. The field's text is selected, so typing replaces it, and on the long forms (Fill, Vehicle, Programme, Service, Preferences, Export) the form scrolls to show it.
- **The Pocket PC build** has Tab and Shift-Tab between the boxes of each form too.
- **Exchange rates** built into the app are refreshed to the ECB table of 2026-12-15.

## New: FuelLog for Palm OS Cobalt

`FuelLog-1.0rc14-Cobalt.prc` is a native ARM build for Palm OS Cobalt 6.1, made from the same code as the Palm and Pocket PC builds. It has the whole app and a new round icon, and its forms grow to the full screen when the input area is down.

It is a separate app on the same data: it opens the log, the vehicles and the settings of the Palm OS 5 FuelLog, and the two read each other's sync files and backups.

A native Cobalt app is not installed by HotSync; it goes into the Cobalt image's built-in store. So far it has run in an emulator only, not on a device.

## Where it stands

rc14 passes all the tests on the Mac, but I have not had it on a device yet. If you try it, these are the things I would most like to hear about:

- Tab and Shift-Tab with an IR keyboard on the Fill, Vehicle and Preferences forms.
- Tab on the Pocket PC.

Bugs and screenshots go to the GitHub issues, or reply here.

Credits: Zoë Leto and Andrew Culwell. Licence: GNU GPLv3.
