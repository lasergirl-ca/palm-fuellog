/* Shared application state and small UI helpers (device only). */
#ifndef APP_H
#define APP_H
#include <PalmOS.h>
#include "prefs.h"
#include "records.h"

extern FuelPrefs gPrefs;
extern char gThousands, gPoint;    /* from the Formats panel */

void   AppSetFieldText(FormType *form, UInt16 fieldId, const char *text);
const char *AppGetFieldText(FormType *form, UInt16 fieldId);
void   AppSetLabel(FormType *form, UInt16 labelId, const char *text);
UInt16 AppToday(void);                           /* days since 1904, corrected for a clock set 28 years back */
UInt16 AppDeviceToday(void);                     /* what the clock itself says */
void   AppClockInit(void);                       /* once at launch: DateFix's epoch, else the 28-year heuristic */
UInt16 AppClockShift(void);                      /* days added to the clock's date, 0 when the clock is right */
UInt16 AppPlausibleFrom(void);                   /* the first day a record of this app can really be dated: 14 years before the build year */
Boolean AppClockIsDateFix(void);                 /* the shift is DateFix's epoch (its picker speaks internal years) */
Boolean AppSelectDay(UInt16 *days, const char *title);   /* the date picker on a real date, in and out */
UInt32 AppAlarmSeconds(UInt16 days, UInt8 hour); /* device seconds for a real date, for AlmSetAlarm */
UInt16 AppNowMinutes(void);                      /* minutes since midnight */
void   AppTimeText(char *buf, UInt16 minutes);   /* per the Formats panel, buf >= timeStringLength */
void   AppSetupDIA(FormType *form);              /* custom policy, 160 to 225 rows */
void   AppFitForm(FormType *form, const UInt16 *bottomIds, UInt16 n);  /* resize and pin controls */
/* The ID of the selected push button in a group (FrmGetControlGroupSelection
 * returns the object index, which every form here once compared to an ID). */
UInt16 AppGroupSelection(FormType *form, UInt8 group);
/* Show the listed objects that sit inside the scrolling area and hide those
 * that have scrolled under the title or the pinned buttons. Pass only objects
 * the form itself wants visible. */
void   AppShowByPosition(FormType *form, const UInt16 *ids, UInt16 n);
Coord  AppFormHeight(FormType *form);
/* A scrollbar pinned at the right edge of a scrolling form: size and hide or
 * show it after layout or a scroll, and feed it page keys and drags. */
void    AppScrollBarUpdate(FormType *form, UInt16 sbId, const UInt16 *pinnedIds, UInt16 n);
/* Tab and Shift-Tab (and Graffiti's next/previous field): +1, -1 or 0. */
Int16   AppTabDirection(const EventType *event);
/* Focus the next field down the form (dir +1) or up (-1), wrapping, with its
 * text selected; its ID, or 0 when the form has no field to focus. */
UInt16  AppFocusMove(FormType *form, Int16 dir);
/* From the event loop: Tab on a form that does not scroll (scrolling forms
 * get it in AppScrollEvent, which also brings the field into view). */
Boolean AppTabEvent(const EventType *event);
Boolean AppScrollEvent(FormType *form, const EventType *event, const UInt16 *pinnedIds, UInt16 n, UInt16 sbId);
/* A scrollbar beside a hand-drawn list: spans top..bottom, hidden when max <= 0. */
void    AppListScrollBar(FormType *form, UInt16 sbId, Int16 value, Int16 max, Int16 page, Coord top, Coord bottom);
/* True for a scrollbar event, with the new position in *value. */
Boolean AppListScrollEvent(const EventType *event, Int16 *value);
/* -1 up, +1 down, 0 for any other key. Page keys set *page; the 5-way pad does not. */
Int16   AppScrollDirection(const EventType *event, Boolean *page);
/* 5-way row selection for the drawn lists: rocker up/down moves a highlight (scrolling when it
 * leaves the window), centre opens it. Returns 0 (not a rocker key), 1 (moved: redraw) or 2 (open *sel). */
Int16   AppRowKey(const EventType *event, Int16 *sel, UInt16 *first, UInt16 count, UInt16 visible);
void    AppRowHighlight(const RectangleType *r);   /* fill r in the selection colours; text drawn next lands on it */
void    AppRowPlain(void);                         /* back to the form colours */
/* The modal lined note over the current form; edits notes (fillMaxNotes bytes) in place. */
void   AppNoteDialog(char *notes);
void   AppNoteMark(Coord y);      /* the has-a-note mark in the left margin of a list row at y */
extern UInt16 gDisplayChanges;          /* winDisplayChangedEvents seen, for the About diagnostics */

/* Form scrolling. Palm forms do not scroll, so the content objects move
 * under the pinned ones (the bottom buttons and anything in the title bar).
 * Call AppScrollReset in frmOpenEvent before laying out; AppScrollKey from
 * keyDownEvent for the page keys and the 5-way; AppScrollToField from
 * fldEnterEvent so a field behind the keyboard comes into view. */
void    AppScrollReset(void);
Int16   gScrollYPublic(void);   /* current offset, for a form that must unscroll before refitting */
Boolean AppScrollKey(FormType *form, const EventType *event, const UInt16 *pinnedIds, UInt16 n);
void    AppScrollToField(FormType *form, UInt16 fieldId, const UInt16 *pinnedIds, UInt16 n);
/* Shift every unpinned object by dy (negative = content moves up) and redraw. */
void    AppScrollBy(FormType *form, Int16 dy, const UInt16 *pinnedIds, UInt16 n);

/* Which fill the fill form edits: dmMaxRecordIndex for a new one. */
extern UInt16 gEditIndex;

#endif
