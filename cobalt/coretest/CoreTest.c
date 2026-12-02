/* FuelLog core self-test for Palm OS Cobalt 6.1, native ARM (spike SP10).
 *
 * Runs the Palm build's host test suites, compiled with PalmSource's pacc for
 * ARM, one after another, and shows the OS version, the screen, one line per
 * suite with its checks, and any failing check in a scrolling field. Zero
 * failures means the record formats, the maths, the dates, the reports and
 * the sync rules behave on Cobalt exactly as on the Palm, the Pocket PC and
 * the Mac. */
#include <PalmOS.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "ct.h"
#include "CoreTestRsc.h"
#undef printf

static DmOpenRef gAppDB;
static char gOut[65536];        /* everything the suites printed */
static unsigned gLen;
static char gText[8000];        /* what the field shows */

int ct_printf(const char *fmt, ...)
{
    va_list ap;
    int n;
    if (gLen >= sizeof gOut - 1) return 0;
    va_start(ap, fmt);
    n = vsnprintf(gOut + gLen, sizeof gOut - 1 - gLen, fmt, ap);
    va_end(ap);
    if (n < 0 || (unsigned)n > sizeof gOut - 1 - gLen) n = (int)(sizeof gOut - 1 - gLen);
    gLen += (unsigned)n;
    gOut[gLen] = 0;
    return n;
}

#define SUITE(name) int suite_##name(void);
SUITE(calc) SUITE(records) SUITE(units) SUITE(prefs) SUITE(text) SUITE(date)
SUITE(stats) SUITE(service) SUITE(report) SUITE(points) SUITE(sync) SUITE(csv)
#undef SUITE
static const struct { const char *name; int (*run)(void); } kSuites[] = {
    { "calc", suite_calc }, { "records", suite_records }, { "units", suite_units }, { "prefs", suite_prefs },
    { "text", suite_text }, { "date", suite_date }, { "stats", suite_stats }, { "service", suite_service },
    { "report", suite_report }, { "points", suite_points }, { "sync", suite_sync }, { "csv", suite_csv },
};
#define kSuiteCount (sizeof kSuites / sizeof kSuites[0])

static void Add(const char *fmt, ...)
{
    size_t len = strlen(gText);
    va_list ap;
    if (len >= sizeof gText - 1) return;
    va_start(ap, fmt);
    vsnprintf(gText + len, sizeof gText - len, fmt, ap);
    va_end(ap);
}

/* Counts the "ok" and "FAIL" lines a suite printed from start on, and copies
 * its failing lines (at most ten in all) into the field's text. */
static void Tally(unsigned start, unsigned *ok, unsigned *bad, unsigned *shown)
{
    const char *p = gOut + start;
    *ok = *bad = 0;
    while (*p) {
        const char *e = strchr(p, '\n');
        size_t n = e ? (size_t)(e - p) : strlen(p);
        if (n >= 2 && p[0] == 'o' && p[1] == 'k') (*ok)++;
        else if (n >= 4 && strncmp(p, "FAIL", 4) == 0) {
            (*bad)++;
            if (*shown < 10) { Add("  %.*s\n", (int)(n > 70 ? 70 : n), p); (*shown)++; }
        }
        p += n + (e ? 1 : 0);
    }
}

static void RunSuites(void)
{
    uint32_t rom = 0;
    Coord w = 0, h = 0;
    unsigned i, passed = 0, checks = 0, failures = 0, shown = 0;

    FtrGet(sysFtrCreator, sysFtrNumROMVersion, &rom);
    WinGetDisplayExtent(&w, &h);
    Add("Palm OS %lu.%lu.%lu, screen %d x %d\n\n", (unsigned long)sysGetROMVerMajor(rom),
        (unsigned long)sysGetROMVerMinor(rom), (unsigned long)sysGetROMVerFix(rom), (int)w, (int)h);
    for (i = 0; i < kSuiteCount; i++) {
        unsigned start = gLen, ok, bad;
        int r;
        ct_printf("== %s\n", kSuites[i].name);
        r = kSuites[i].run();
        Tally(start, &ok, &bad, &shown);
        Add("%s: %s, %u checks\n", kSuites[i].name, (r || bad) ? "FAILED" : "ok", ok + bad);
        if (!r && !bad) passed++;
        checks += ok + bad;
        failures += bad;
    }
    Add("\n%u of %u suites passed, %u checks, %u failure(s)\n", passed, (unsigned)kSuiteCount, checks, failures);
}

static FieldType *Field(FormType *form)
{
    return (FieldType *)FrmGetObjectPtr(form, FrmGetObjectIndex(form, MainField));
}

static void UpdateScrollBar(FormType *form)
{
    uint32_t pos, height, visible;
    int32_t max;
    FldGetScrollValues(Field(form), &pos, &height, &visible);
    max = (int32_t)height - (int32_t)visible;
    if (max < 0) max = 0;
    SclSetScrollBar((ScrollBarType *)FrmGetObjectPtr(form, FrmGetObjectIndex(form, MainScrollBar)),
        (int16_t)pos, 0, (int16_t)max, (int16_t)(visible > 1 ? visible - 1 : 1));
}

static void Scroll(FormType *form, int16_t lines)
{
    FieldType *f = Field(form);
    if (lines < 0) FldScrollField(f, (uint16_t)-lines, winUp);
    else if (lines > 0) FldScrollField(f, (uint16_t)lines, winDown);
    UpdateScrollBar(form);
}

static Boolean MainFormHandleEvent(EventType *event)
{
    FormType *form = FrmGetFormPtr(MainForm);
    switch (event->eType) {
    case frmOpenEvent:
        if (gText[0] == 0) RunSuites();
        FldSetTextPtr(Field(form), gText);
        FldRecalculateField(Field(form), false);
        UpdateScrollBar(form);
        WinInvalidateWindow(FrmGetWindowHandle(form));
        return true;
    case sclRepeatEvent:
        Scroll(form, (int16_t)(event->data.sclRepeat.newValue - event->data.sclRepeat.value));
        return false;
    case keyDownEvent:
        if (event->data.keyDown.chr == vchrPageUp) { Scroll(form, -10); return true; }
        if (event->data.keyDown.chr == vchrPageDown) { Scroll(form, 10); return true; }
        return false;
    case frmCloseEvent:
        FldSetTextPtr(Field(form), NULL);
        return false;
    default:
        return false;
    }
}

static Boolean AppHandleEvent(EventType *event)
{
    if (event->eType == frmLoadEvent) {
        FormType *form = FrmInitForm(gAppDB, event->data.frmLoad.formID);
        FrmSetActiveForm(form);
        FrmSetEventHandler(form, MainFormHandleEvent);
        return true;
    }
    return false;
}

static void AppEventLoop(void)
{
    status_t error;
    EventType event;
    do {
        EvtGetEvent(&event, evtWaitForever);
        if (SysHandleEvent(&event)) continue;
        if (MenuHandleEvent(0, &event, &error)) continue;
        if (AppHandleEvent(&event)) continue;
        FrmDispatchEvent(&event);
    } while (event.eType != appStopEvent);
}

uint32_t PilotMain(uint16_t cmd, MemPtr cmdPBP, uint16_t launchFlags)
{
    status_t error;
    (void)cmdPBP; (void)launchFlags;
    if ((error = SysGetModuleDatabase(SysGetRefNum(), NULL, &gAppDB)) < errNone) return (uint32_t)error;
    if (cmd == sysAppLaunchCmdNormalLaunch) {
        FrmGotoForm(gAppDB, MainForm);
        AppEventLoop();
        FrmCloseAllForms();
    }
    return errNone;
}
