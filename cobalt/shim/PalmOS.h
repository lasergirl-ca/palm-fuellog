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
 *     window constraints: here they do nothing and the forms keep their
 *     160 x 160 layout (the tall layout is slice C7). */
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
#define SysCurAppDatabase(cardP, idP)   (*(cardP) = 0, SysCurAppDatabase(idP))
#define AlmSetAlarm(card, id, ref, secs, quiet) AlmSetAlarm((id), (ref), (secs), (quiet))
#define VFSImportDatabaseFromFile       VFSImportDatabaseFromFileV40
#define VFSExportDatabaseToFile         VFSExportDatabaseToFileV40

/* The dynamic input area: kept open, forms at 160 x 160. */
#define winDisplayChangedEvent          reservedEventCode3
#define frmDIAPolicyCustom              1
#define pinInputTriggerEnabled          0
#define pinInputAreaUser                pinInputAreaOpen
#define FrmSetDIAPolicyAttr(form, p)    ((void)(form))
#define PINSetInputTriggerState(s)      ((void)0)
#define WinSetConstraintsSize(w, a, b, c, d, e, f) ((void)(w))

#endif /* FUELLOG_COBALT_NATIVE */
#endif
