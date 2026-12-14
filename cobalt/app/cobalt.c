/* FuelLog on Palm OS Cobalt 6.1: the calls cobalt/shim/PalmOS.h maps the
 * shared code onto. Compiled with Cobalt's own Data Manager calls. */
#define FUELLOG_COBALT_NATIVE 1
#include <PalmOS.h>
#include <stddef.h>
#include "prefs.h"

/* The database FuelLog's forms, alerts and menus come from: its own .prc.
 * Asked for each time, so it is right in every launch, sub-launches too. */
DmOpenRef FuelLogAppDB(void)
{
    DmOpenRef db = NULL;
    SysGetModuleDatabase(SysGetRefNum(), NULL, &db);
    return db;
}

status_t FuelLogGetAppInfo(DatabaseID id, MemHandle *h)
{
    DmDatabaseInfoType info;
    MemSet(&info, sizeof info, 0);
    info.size = sizeof info;
    *h = NULL;
    info.pAppInfoHandle = h;
    return DmDatabaseInfo(id, &info);
}

status_t FuelLogSetAppInfo(DatabaseID id, MemHandle h)
{
    DmDatabaseInfoType info;
    MemSet(&info, sizeof info, 0);
    info.size = sizeof info;
    info.pAppInfoHandle = &h;
    return DmSetDatabaseInfo(id, &info);
}

/* ---- preferences ----
 * The 68K FuelLog (also under PACE on Cobalt) saves FuelPrefs as its bytes
 * in memory: big-endian. ARM is little-endian, and the struct's layout is
 * otherwise the same (checked below), so the 16 and 32-bit fields are
 * swapped on the way in and out and the stored preferences stay the 68K
 * app's. Other creators' preferences pass through untouched. */

typedef char CheckPrefsSize[sizeof(FuelPrefs) == 56 && sizeof(FuelPrefsV2) == 40 ? 1 : -1];

static void Swap16(uint8_t *p) { uint8_t t = p[0]; p[0] = p[1]; p[1] = t; }
static void Swap32(uint8_t *p) { uint8_t t = p[0]; p[0] = p[3]; p[3] = t; t = p[1]; p[1] = p[2]; p[2] = t; }

#define F16(S, f) { offsetof(S, f), 2 }
#define F32(S, f) { offsetof(S, f), 4 }
typedef struct { uint8_t off, size; } Field;
static const Field kV3[] = {
    F16(FuelPrefs, version), F32(FuelPrefs, fxRate[0]), F32(FuelPrefs, fxRate[1]), F32(FuelPrefs, fxRate[2]),
    F32(FuelPrefs, fxRate[3]), F32(FuelPrefs, fxRate[4]), F32(FuelPrefs, fxRate[5]), F32(FuelPrefs, fxRate[6]),
    F32(FuelPrefs, fxRate[7]), F16(FuelPrefs, lastBackupDate), F16(FuelPrefs, lastFormId),
    F16(FuelPrefs, lastScrollRow), F32(FuelPrefs, nextAlarm),
};
static const Field kV2[] = {
    F16(FuelPrefsV2, version), F32(FuelPrefsV2, fxRate[0]), F32(FuelPrefsV2, fxRate[1]), F32(FuelPrefsV2, fxRate[2]),
    F32(FuelPrefsV2, fxRate[3]), F16(FuelPrefsV2, lastBackupDate), F16(FuelPrefsV2, lastFormId),
    F16(FuelPrefsV2, lastScrollRow), F32(FuelPrefsV2, nextAlarm),
};

static void SwapPrefs(uint8_t *p, uint32_t size, int16_t version)
{
    const Field *f = version >= 3 ? kV3 : kV2;
    unsigned n = version >= 3 ? sizeof kV3 / sizeof kV3[0] : sizeof kV2 / sizeof kV2[0], i;
    for (i = 0; i < n; i++) {
        if (f[i].off + f[i].size > size) continue;
        if (f[i].size == 2) Swap16(p + f[i].off); else Swap32(p + f[i].off);
    }
}

static Boolean Ours(uint32_t creator, uint16_t id) { return creator == 'ZFlg' && id == prefsAppPrefId; }

int16_t FuelLogGetAppPrefs(uint32_t creator, uint16_t id, void *prefs, uint16_t *size, Boolean saved)
{
    uint32_t n = *size;
    int16_t version = PrefGetAppPreferences(creator, id, prefs, &n, saved);
    if (version != noPreferenceFound && Ours(creator, id) && prefs)
        SwapPrefs((uint8_t *)prefs, n < *size ? n : *size, version);
    *size = (uint16_t)(n > 0xFFFF ? 0xFFFF : n);
    return version;
}

void FuelLogSetAppPrefs(uint32_t creator, uint16_t id, int16_t version, const void *prefs, uint16_t size, Boolean saved)
{
    if (Ours(creator, id) && prefs && size <= sizeof(FuelPrefs)) {
        FuelPrefs copy;
        MemMove(&copy, prefs, size);
        SwapPrefs((uint8_t *)&copy, size, version);
        PrefSetAppPreferences(creator, id, version, &copy, size, saved);
    } else {
        PrefSetAppPreferences(creator, id, version, prefs, size, saved);
    }
}

/* ---- the window and the input area ---- */

void FuelLogDisplayExtent(Coord *w, Coord *h)
{
    FormType *form = FrmGetActiveForm();
    RectangleType r;
    if (!form) { WinGetDisplayExtent(w, h); return; }
    WinGetBounds(FrmGetWindowHandle(form), &r);
    *w = r.extent.x;
    *h = r.extent.y;
}

void FuelLogGetEvent(EventType *event, int32_t timeout)
{
    FormType *form;
    EvtGetEvent(event, timeout);
    if (event->eType != winResizedEvent || !(form = FrmGetActiveForm())) return;
    if (event->data.winResized.window != FrmGetWindowHandle(form)) return;
    /* As Expense does, the Form Manager first, then FuelLog's own layout. */
    FrmHandleEvent(form, event);
    event->eType = reservedEventCode3;     /* winDisplayChangedEvent in the shared code */
}
