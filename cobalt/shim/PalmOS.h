/* FuelLog on Palm OS Cobalt 6.1: the SDK's PalmOS.h, then the Palm OS 5 calls
 * the shared src/ code makes, mapped onto Cobalt's.
 *
 * cobalt/Makefile puts this folder ahead of the SDK headers, so every
 * #include <PalmOS.h> in src/ lands here and src/ stays one source for the
 * 68K build and this one. Most of the mapping is the SDK's own: its
 * *Compatibility.h headers keep the card-number Data Manager, Memory Manager
 * and VFS calls (the V50 and V40 entry points). What they do not cover:
 *   - forms and alerts name the database their resources are in;
 *   - the alarm and current-app calls lost their card number;
 *   - the Palm OS 5 dynamic input area calls, which Cobalt replaced with
 *     window constraints. Each main form has a frmb (tools/cobaltui.py) that
 *     lets its window follow the input area, up to 160 x 226 on the T|X. The
 *     Palm OS 5 code already lays every form out for the height of the
 *     display; here the "display" is the active form's window, and Cobalt's
 *     winResizedEvent reaches the forms as winDisplayChangedEvent;
 *   - the program's own creator, which the Cobalt store wants in lower case.
 *     The databases and the preferences keep 'ZFlg', the 68K app's. */
#ifndef FUELLOG_COBALT_PALMOS_H
#define FUELLOG_COBALT_PALMOS_H

#include "../build/sdk/headers/PalmOS.h"
#include <PalmTypesCompatibility.h>
#include <VFSMgr.h>
#include <PenInputMgr.h>

/* cobalt/app/cobalt.c, which implements what follows, uses Cobalt's own calls. */
#ifndef FUELLOG_COBALT_NATIVE
#include <DataMgrCompatibility.h>
#include <MemoryMgrCompatibility.h>
#endif

/* The program's creator (cobalt/Makefile's CREATOR). */
#define FuelLogProgramCreator           'zflg'

/* ---- cobalt/app/cobalt.c ---- */

/* The FuelLog resource database. */
DmOpenRef FuelLogAppDB(void);
/* A database's AppInfo block as a handle (Cobalt has no local IDs). */
status_t FuelLogGetAppInfo(DatabaseID id, MemHandle *h);
status_t FuelLogSetAppInfo(DatabaseID id, MemHandle h);
/* FuelLog's preferences in the 68K app's byte order, so the native app and
 * the 68K one under PACE read each other's; the size is 16 bits, as on Palm OS 5. */
int16_t FuelLogGetAppPrefs(uint32_t creator, uint16_t id, void *prefs, uint16_t *size, Boolean saved);
void FuelLogSetAppPrefs(uint32_t creator, uint16_t id, int16_t version, const void *prefs, uint16_t size, Boolean saved);
/* The active form's window size, which is the room FuelLog may lay out in. */
void FuelLogDisplayExtent(Coord *w, Coord *h);
/* EvtGetEvent, with a resize of the active form's window turned into a
 * winDisplayChangedEvent after the Form Manager has seen it. */
void FuelLogGetEvent(EventType *event, int32_t timeout);

#ifndef FUELLOG_COBALT_NATIVE

#define FrmInitForm(id)                 FrmInitForm(FuelLogAppDB(), (id))
#define FrmGotoForm(id)                 FrmGotoForm(FuelLogAppDB(), (id))
#define FrmPopupForm(id)                FrmPopupForm(FuelLogAppDB(), (id))
#define FrmAlert(id)                    FrmAlert(FuelLogAppDB(), (id))
#define FrmCustomAlert(id, a, b, c)     FrmCustomAlert(FuelLogAppDB(), (id), (a), (b), (c))
#define FrmHelp(id)                     FrmHelp(FuelLogAppDB(), (id))

/* The Data Manager's sort callback. */
typedef DmSortRecordInfoPtr SortRecordInfoPtr;

#define PrefGetAppPreferences(c, i, p, s, v)    FuelLogGetAppPrefs((c), (i), (p), (s), (v))
#define PrefSetAppPreferences(c, i, n, p, s, v) FuelLogSetAppPrefs((c), (i), (n), (p), (s), (v))

/* No card numbers. */
#define SysCurAppDatabase(cardP, idP)   ((void)(cardP), SysCurAppDatabase(idP))
#define AlmSetAlarm(card, id, ref, secs, quiet) AlmSetAlarm((id), (ref), (secs), (quiet))
#define VFSImportDatabaseFromFile       VFSImportDatabaseFromFileV40
#define VFSExportDatabaseToFile         VFSExportDatabaseToFileV40

/* Exchange reaches the program by its own creator. */
#define ExgRegisterDatatype(c, id, t, d, f) ExgRegisterDatatype(FuelLogProgramCreator, (id), (t), (d), (f))

/* The input area: the window follows it (see the top). */
#define winDisplayChangedEvent          reservedEventCode3
#define EvtGetEvent(e, t)               FuelLogGetEvent((e), (t))
#define WinGetDisplayExtent(w, h)       FuelLogDisplayExtent((w), (h))
#define WinSetBounds(win, r)            ((void)(win), (void)(r))
#define frmDIAPolicyCustom              1
#define pinInputTriggerEnabled          0
/* Palm OS 5's "as the user left it" has no Cobalt value: asking for it changes nothing. */
#define pinInputAreaUser                0xFFFF
#define PINSetInputAreaState(s)         ((s) == pinInputAreaUser ? errNone : PINSetInputAreaState(s))
#define FrmSetDIAPolicyAttr(form, p)    ((void)(form))
#define PINSetInputTriggerState(s)      ((void)0)
#define WinSetConstraintsSize(w, a, b, c, d, e, f) ((void)(w))

#endif /* FUELLOG_COBALT_NATIVE */
#endif
