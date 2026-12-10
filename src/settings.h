/* Preferences window. Runs as `sniplite-trans.exe --settings` so its DLLs (comctl32,
 * COM, shell) never load into the background process. */
#pragma once
#include "common.h"

/* Window properties that mark the two dialogs for ipc_find_dialog. */
#define SETTINGS_WM_REC_PREFS (WM_APP + 31) /* the recording bar saved its defaults */
#define SETTINGS_MARK L"sniplite-trans.settings"
#define SHORTCUTS_MARK L"sniplite-trans.shortcuts"

int settings_main(HINSTANCE inst, const WCHAR *page); /* `sniplite-trans.exe --settings [update|ocr]` */
/* main.c, in the background program: open that window; page: NULL, "update" or "ocr". */
bool settings_open(const WCHAR *page);
/* the Start menu shortcut: on for a fresh copy, and what the checkbox reads */
bool autostart_set(bool on);
bool autostart_on(void);
bool autostart_repair(void); /* re-point it here if the folder moved */
int shortcuts_main(HINSTANCE inst); /* `sniplite-trans.exe --shortcuts`: the short shortcut list */
