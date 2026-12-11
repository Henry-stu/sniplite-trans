/* The same row layout serves every page. Children and their input state survive
 * navigation. Coordinates in this file are 96-DPI units apart from measured text. */
enum {
    P_HEADING = 3500,
    P_GESTURE = 3700,
    P_LABEL = 3800,
    P_GLOBAL_LABEL = 3900,
    P_SAVE_LABEL = 3930,
    P_FORMAT_LABEL = 3940, P_FPS_LABEL
};
enum { ROW_TITLE, ROW_HEAD, ROW_TEXT, ROW_ACTION, ROW_CHECK, ROW_RADIO, ROW_EDIT, ROW_COMBO, ROW_KEY, ROW_PROGRESS };
_Static_assert(P_GLOBAL_LABEL + HK_COUNT < P_SAVE_LABEL, "global shortcut label IDs");
static const int global_labels[HK_COUNT] = {
    [HK_CAPTURE] = S_H_CAPTURE, [HK_COPY] = S_H_COPY,    [HK_QUICK] = S_H_QUICK,   [HK_PIN] = S_H_PIN,
    [HK_TOGGLE] = S_H_TOGGLE,   [HK_PICK] = S_H_PICK,    [HK_OCR] = S_H_OCR,
    [HK_OCRCOPY] = S_H_OCRCOPY, [HK_WINDOW] = S_H_WINDOW, [HK_LONG] = S_H_LONG};
static const int builtin_labels[] = {
#define B(action, key, mod, vk, label) S_##label,
#include "bindings.def"
#undef B
};
typedef struct {
    HWND page;
    int x, y, w, gap, serial, which, card_top;
    bool create;
    HDC measure_dc;
} Flow;
static HWND widget(Flow *f, int id, int kind, const WCHAR *text, int x, int y, int width, int height)
{
    HWND h = GetDlgItem(f->page, id);
    bool fresh = !h && f->create;
    int outer_height = height + (kind == ROW_COMBO ? dip(f->page, 220) : 0);
    if (fresh) {
        const WCHAR *cls = L"Static";
        DWORD flags = WS_CHILD | WS_VISIBLE;
        switch (kind) {
        case ROW_ACTION:
        case ROW_CHECK:
        case ROW_RADIO:
            cls = L"Button";
            flags |= WS_TABSTOP | (kind == ROW_ACTION  ? BS_OWNERDRAW
                                   : kind == ROW_RADIO ? BS_AUTORADIOBUTTON
                                                       : BS_AUTOCHECKBOX);
            break;
        case ROW_EDIT:
            cls = L"Edit";
            flags |= WS_TABSTOP | ES_AUTOHSCROLL;
            break;
        case ROW_COMBO:
            cls = L"ComboBox";
            flags |= WS_TABSTOP | WS_CLIPCHILDREN | CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_VSCROLL;
            break;
        case ROW_KEY:
            cls = L"sniplite-trans.hotkey";
            flags |= WS_TABSTOP;
            break;
        case ROW_PROGRESS:
            cls = PROGRESS_CLASSW;
            break;
        default:
            flags |= SS_NOPREFIX;
            if (id == IDC_INI_PATH || id == IDC_SAVE_LABEL)
                flags |= SS_PATHELLIPSIS | SS_NOTIFY;
            break;
        }
        h = CreateWindowExW(0, cls, text, flags, x, y, MAXI(1, width), outer_height, f->page, (HMENU)(INT_PTR)id,
                            S.inst, NULL);
        if (h && S.subclass) {
            S.subclass(h, scroll_control, 1, kind != ROW_COMBO && kind != ROW_PROGRESS);
            if (kind == ROW_COMBO) {
                S.subclass(h, pref_combo_proc, 3, 0);
                HWND cover = CreateWindowW(L"Static", NULL, WS_CHILD | WS_VISIBLE | WS_DISABLED,
                                           0, 0, 0, 0, h, (HMENU)PREF_COMBO_COVER, S.inst, NULL);
                if (cover) {
                    if (S.subclass(cover, combo_cover_proc, 4, 0))
                        fit_combo_cover(h, cover);
                    else
                        DestroyWindow(cover);
                }
            }
            if (kind == ROW_CHECK || kind == ROW_RADIO || kind == ROW_ACTION)
                S.subclass(h, pref_button_proc, 2, 0);
        }
        if (kind == ROW_EDIT)
            SendMessageW(h, EM_SETLIMITTEXT, id == PREF_APPS_EDIT ? 255 : MAX_PATH - 1, 0);
    }
    if (!h)
        return NULL;
    if (fresh && f->card_top >= 0)
        SetPropW(h, kPrefCard, (HANDLE)1);
    SendMessageW(h, WM_SETFONT,
                 (WPARAM)(kind == ROW_TITLE  ? style.title
                          : kind == ROW_HEAD ? style.heading
                                             : style.body),
                 FALSE);
    if (kind == ROW_EDIT)   /* after the font: EM_SETFONT resets these margins */
        SendMessageW(h, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                     MAKELPARAM(dip(h, 10), dip(h, 10)));
    if (kind == ROW_COMBO) {
        SendMessageW(h, CB_SETITEMHEIGHT, 0, dip(h, 26));
        SendMessageW(h, CB_SETITEMHEIGHT, (WPARAM)-1, MAXI(dip(h, 22), height - 6));
    }
    if (!fresh)
        SetWindowPos(h, NULL, x, y, MAXI(1, width), outer_height, SWP_NOZORDER | SWP_NOACTIVATE);
    return h;
}
static int measured(Flow *f, const WCHAR *text, int width, HFONT font)
{
    if (!text || !*text)
        return dip(f->page, 19);
    HDC dc = f->measure_dc ? f->measure_dc : GetDC(f->page);
    HGDIOBJ old = SelectObject(dc, font);
    RECT r = {0, 0, MAXI(1, width), 0};
    DrawTextW(dc, text, -1, &r, DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT);
    SelectObject(dc, old);
    if (!f->measure_dc)
        ReleaseDC(f->page, dc);
    return r.bottom;
}
static void full(Flow *f, int id, int kind, const WCHAR *text, int minheight)
{
    HWND p = f->page;
    if (!id)
        id = P_HEADING + f->serial++;
    int inside = kind == ROW_RADIO || kind == ROW_CHECK ? button_text_inset(p, true)
               : kind == ROW_ACTION ? button_text_inset(p, false) : 0;
    int span = kind == ROW_ACTION ? MINI(f->w, dip(p, 230)) : f->w;
    HFONT font = kind == ROW_TITLE ? style.title
                 : kind == ROW_ACTION && primary_action(id) ? style.heading : style.body;
    int height = MAXI(dip(p, minheight),
                      measured(f, text, span - inside, font) + dip(p, kind == ROW_ACTION ? 8 : 3));
    widget(f, id, kind, text, f->x, f->y, span, height);
    f->y += height + f->gap;
}
static void begin_card(Flow *f)
{
    int inset = dip(f->page, 14);
    f->card_top = f->y;
    f->x += inset;
    f->w = MAXI(1, f->w - 2 * inset);
    f->y += dip(f->page, 9);
}
static void end_card(Flow *f)
{
    if (f->card_top < 0)
        return;
    int inset = dip(f->page, 14);
    f->x -= inset;
    f->w += 2 * inset;
    int bottom = f->y + dip(f->page, 8) - f->gap;
    int i = S.groups[f->which].count;
    if (i < COUNTOF(S.groups[f->which].card)) {
        S.groups[f->which].card[i] = (RECT){f->x, f->card_top, f->x + f->w, bottom};
        S.groups[f->which].count++;
    }
    f->card_top = -1;
    f->y = bottom + dip(f->page, 15);
}
static void head(Flow *f, const WCHAR *text)
{
    end_card(f);
    full(f, 0, ROW_HEAD, text, 20);
    begin_card(f);
}
static int text_width(Flow *f, const WCHAR *text, HFONT font)
{
    SIZE extent = {0};
    HGDIOBJ old = SelectObject(f->measure_dc, font);
    bool ok = GetTextExtentPoint32W(f->measure_dc, text, lstrlenW(text), &extent);
    SelectObject(f->measure_dc, old);
    return ok ? extent.cx : f->w;
}

/* Measure the same localized label and font we paint. Keep a separate hit
 * target for the icon so requesting help cannot toggle the setting. */
static void full_help(Flow *f, int id, int kind, const WCHAR *label, int height, int hint)
{
    HWND p = f->page;
    HFONT font = kind == ROW_HEAD ? style.heading : style.body;
    int side = dip(p, 24), inset = kind == ROW_CHECK ? button_text_inset(p, true) : 0;
    int gap = kind == ROW_CHECK ? 0 : dip(p, 2);
    int width = MAXI(1, MINI(text_width(f, label, font) + inset + 1, f->w - side - gap));
    int lines = measured(f, label, MAXI(1, width - inset), font);
    int row = MAXI(dip(p, height), lines + dip(p, 4));
    int box = kind == ROW_CHECK ? row : lines + 1;
    widget(f, id ? id : P_HEADING + f->serial++, kind, label, f->x, f->y + (row - box) / 2, width, box);
    widget(f, PREF_HELP + hint, ROW_ACTION, g_tr[hint], f->x + width + gap, f->y + (row - side) / 2, side, side);
    f->y += row + f->gap;
}
static void head_help(Flow *f, const WCHAR *label, int hint)
{
    end_card(f);
    full_help(f, 0, ROW_HEAD, label, 22, hint);
    begin_card(f);
}
/* Labels and controls use one grid. Long translations can wrap without
 * pushing a shortcut's value onto a different row. */
static int field_column(Flow *f)
{
    return MINI(f->w * 46 / 100, dip(f->page, 230));
}
static void pair_row(Flow *f, int label, int label_kind, const WCHAR *text, int id, int kind, const WCHAR *value)
{
    HWND p = f->page;
    int gap = dip(p, 12), split = field_column(f);
    int inset = label_kind == ROW_CHECK ? button_text_inset(p, true) : 0;
    int h = MAXI(dip(p, 31), measured(f, text, MAXI(1, split - gap - inset), style.body) + dip(p, 6));
    int field = kind == ROW_KEY ? MINI(f->w - split, dip(p, 220)) : f->w - split;
    int pad = kind == ROW_EDIT ? dip(p, 3) : 0;   /* its text sits centred, not at the top */
    widget(f, label, label_kind, text, f->x, f->y + (label_kind == ROW_TEXT ? dip(p, 4) : 0), split - gap, h);
    widget(f, id, kind, value, f->x + split, f->y + pad, field, h - pad * 2);
    f->y += h + f->gap;
}
static void pair(Flow *f, int label, const WCHAR *text, int id, int kind, const WCHAR *value)
{
    pair_row(f, label, ROW_TEXT, text, id, kind, value);
}
static int action_width(Flow *f, int id, const WCHAR *label)
{
    int width = text_width(f, label, style.body);
    if (primary_action(id))
        width = MAXI(width, text_width(f, label, style.heading));
    return MAXI(dip(f->page, 64), width + button_text_inset(f->page, false) + dip(f->page, 6));
}
static void path_row(Flow *f, int label, const WCHAR *caption, int field, int apply, int browse)
{
    HWND p = f->page;
    int x = f->x, w = f->w, g = dip(p, 7), h = dip(p, 30);
    int a = action_width(f, apply, T(P_APPLY)), b = action_width(f, browse, T(C_CHANGE));
    if (caption) {
        int label_width = text_width(f, caption, style.body);
        if (w >= label_width + a + b + 3 * g + dip(p, 106)) {
            widget(f, label, ROW_TEXT, caption, x, f->y + dip(p, 4), label_width, h);
            x += label_width + g;
            w -= label_width + g;
        } else
            full(f, label, ROW_TEXT, caption, 22);
    }
    bool stacked = w < a + b + 2 * g + dip(p, 100);
    int input = stacked ? w : w - a - b - 2 * g;
    widget(f, field, ROW_EDIT, NULL, x, f->y + dip(p, 3), input, h - dip(p, 5));
    if (stacked)
        f->y += h + f->gap;
    else
        x += input + g;
    widget(f, apply, ROW_ACTION, T(P_APPLY), x, f->y, a, h);
    widget(f, browse, ROW_ACTION, T(C_CHANGE), x + a + g, f->y, b, h);
    f->y += h + f->gap;
}
static void action_pair(Flow *f, int first, const WCHAR *one, const WCHAR *alternate, int second, const WCHAR *two)
{
    HWND p = f->page;
    int a = action_width(f, first, one), b = action_width(f, second, two), gap = dip(p, 8), h = dip(p, 31);
    if (alternate)
        a = MAXI(a, action_width(f, first, alternate));
    if (a + b + gap > f->w) {
        a = MINI(a, f->w);
        HFONT font = primary_action(first) ? style.heading : style.body;
        int inside = button_text_inset(p, false);
        int lines = measured(f, one, a - inside, font);
        if (alternate)
            lines = MAXI(lines, measured(f, alternate, a - inside, font));
        h = MAXI(h, lines + dip(p, 8));
        widget(f, first, ROW_ACTION, one, f->x, f->y, a, h);
        f->y += h + f->gap;
        full(f, second, ROW_ACTION, two, 30);
        return;
    }
    widget(f, first, ROW_ACTION, one, f->x, f->y, a, h);
    widget(f, second, ROW_ACTION, two, f->x + a + gap, f->y, b, h);
    f->y += h + f->gap;
}
static void choices(Flow *f, int first, const WCHAR *left, int second, const WCHAR *right)
{
    int a = action_width(f, 0, left) + dip(f->page, 30), b = action_width(f, 0, right) + dip(f->page, 30);
    int gap = dip(f->page, 10), h = dip(f->page, 32);
    if (a + b + gap > f->w) {
        full(f, first, ROW_RADIO, left, 32);
        full(f, second, ROW_RADIO, right, 32);
        return;
    }
    widget(f, first, ROW_RADIO, left, f->x, f->y, a, h);
    widget(f, second, ROW_RADIO, right, f->x + a + gap, f->y, b, h);
    f->y += h + f->gap;
}
static int compose_page(int which, int width, bool create)
{
    HWND p = S.page[which];
    int pad = dip(p, width < dip(p, 370) ? 14 : 25);
    int body = MAXI(1, MINI(width - 2 * pad, dip(p, 760)));
    S.groups[which].count = 0;
    Flow flow = {p, (width - body) / 2, dip(p, 18), body, dip(p, 5), 0, which, -1, create, GetDC(p)},
         *f = &flow;
    full(f, PREF_TITLE, ROW_TITLE, g_tr[kTabLabels[which]], 41);
    f->y += dip(p, 5);
    switch (which) {
    case PG_GENERAL:
        head(f, T(P_INTERFACE));
        pair(f, IDC_LANG_LABEL, T(G_LANG), IDC_LANG, ROW_COMBO, NULL);
        pair(f, IDC_THEME_LABEL, T(G_THEME), IDC_THEME, ROW_COMBO, NULL);
        head(f, T(G_STARTUP_GROUP));
        full_help(f, IDC_TRAY, ROW_CHECK, T(G_TRAY), 32, S_G_TRAY_HIDDEN);
        full(f, IDC_AUTOSTART, ROW_CHECK, T(G_AUTOSTART), 32);
        full_help(f, IDC_OPEN_CAPTURE, ROW_CHECK, T(G_OPEN_CAPTURE), 32, S_G_OPEN_CAPTURE_NOTE);
        head_help(f, T(G_INI_GROUP), S_P_CONFIG_LOCATION);
        {
            int button = action_width(f, PREF_CONFIG_DIR, T(C_CHANGE)), h = dip(p, 30);
            widget(f, IDC_INI_PATH, ROW_TEXT, S.ini_path, f->x, f->y + dip(p, 5), f->w - button - f->gap, h);
            widget(f, PREF_CONFIG_DIR, ROW_ACTION, T(C_CHANGE), f->x + f->w - button, f->y, button, h);
            f->y += h + f->gap;
        }
        action_pair(f, IDC_OPEN_DIR, T(G_OPEN_DIR), NULL, IDC_OPEN_INI, T(G_OPEN_INI));
        break;
    case PG_CAPTURE:
        begin_card(f);
        path_row(f, P_SAVE_LABEL, T(C_SAVE_DIR), IDC_SAVE_DIR, PREF_SCREEN_APPLY, IDC_SAVE_PICK);
        full(f, IDC_ALSO_SAVE, ROW_CHECK, T(C_ALSO_SAVE), 32);
        head(f, T(C_FILES_GROUP));
        pair(f, IDC_NAME_LABEL, T(C_NAME), IDC_NAME, ROW_COMBO, NULL);
        pair_row(f, IDC_APP_NAME, ROW_CHECK, T(C_APP_NAME), IDC_APP_TITLE, ROW_COMBO, NULL);
        head(f, T(TAB_CAPTURE));
        pair(f, IDC_EXIT_ASK_LABEL, T(C_EXIT_ASK), IDC_EXIT_ASK, ROW_COMBO, NULL);
        pair(f, IDC_DETECT_LABEL, T(C_DETECT), IDC_DETECT, ROW_COMBO, NULL);
        full(f, PREF_ROTATE, ROW_CHECK, T(P_ROTATE), 32);
        full(f, PREF_REMEMBER_TOOLS, ROW_CHECK, T(P_REMEMBER_TOOLS), 32);
        head_help(f, T(C_MODE), S_P_MODE_HINT);
        choices(f, IDC_DXGI, T(C_DXGI), IDC_GDI, T(C_GDI));
        break;
    case PG_PIN:
        begin_card(f);
        full(f, IDC_PIN_TOP, ROW_CHECK, T(G_PIN_TOP), 34);
        full(f, IDC_PIN_TEXT, ROW_CHECK, T(G_PIN_TEXT), 34);
        break;
    case PG_PICKER:
        head_help(f, T(P_FORMAT), S_P_PICK_HINT);
        choices(f, PREF_PICK_FMT, L"HEX   #3A4651", PREF_PICK_FMT + 60, L"RGB   58, 70, 81");
        full(f, PREF_LIVE, ROW_CHECK, T(P_PICK_LIVE), 32);
        full(f, PREF_PICK_KEYS, ROW_ACTION, T(P_PICK_KEYS), 32);
        break;
    case PG_AI: {
        head_help(f, T(AI_GROUP), S_AI_NOTE);
        pair(f, PREF_AI_URL_LABEL, T(AI_URL_LABEL), PREF_AI_URL, ROW_EDIT, NULL);
        pair(f, PREF_AI_MODEL_LABEL, T(AI_MODEL_LABEL), PREF_AI_MODEL, ROW_EDIT, NULL);
        pair(f, PREF_AI_KEY_LABEL, T(AI_KEY_LABEL), PREF_AI_KEY, ROW_EDIT, NULL);
        int h = dip(p, 32);
        int button = MINI(f->w, action_width(f, PREF_AI_APPLY, T(P_APPLY)));
        int status_width = f->w - button - dip(p, 12);
        bool stack = status_width < dip(p, 180);
        if (stack)
            status_width = f->w;
        int text_height = MAXI(measured(f, T(AI_STATUS_NONE), status_width, style.body),
                               measured(f, T(AI_STATUS_OK), status_width, style.body)) + dip(p, 2);
        int row = MAXI(h, text_height);
        widget(f, PREF_AI_STATUS, ROW_TEXT, T(AI_STATUS_NONE), f->x,
               f->y + (stack ? 0 : (row - text_height) / 2), status_width, text_height);
        if (stack)
            f->y += text_height + f->gap;
        widget(f, PREF_AI_APPLY, ROW_ACTION, T(P_APPLY), f->x + f->w - button,
               f->y + (stack ? 0 : (row - h) / 2), button, h);
        f->y += (stack ? h : row) + f->gap;
        end_card(f);
        full(f, PREF_AI_NOTE, ROW_TEXT, T(AI_NOTE), 20);
        break;
    }
    case PG_HOTKEYS:
        head_help(f, T(P_GLOBAL), S_H_HINT);
        for (int i = 1; i < HK_COUNT; i++)
            pair(f, P_GLOBAL_LABEL + i, g_tr[global_labels[i]], IDC_HK_FIELD1 + i - 1, ROW_KEY, NULL);
        head_help(f, T(P_BUILTIN), S_P_BUILTIN_HINT);
        for (int i = 0; i < BK_COUNT; i++) {
            WCHAR label[128];
            lstrcpynW(label, g_tr[builtin_labels[i]], COUNTOF(label));
            WCHAR *cut = wcsstr(label, L"  ");
            if (cut)
                *cut = 0;
            pair(f, P_LABEL + i, label, PREF_BIND + i, ROW_KEY, NULL);
        }
        full(f, IDC_HK_FULLSCREEN, ROW_CHECK, T(H_FULLSCREEN), 32);
        head_help(f, T(H_APPS), S_P_APPS_HINT);
        full(f, PREF_APPS_EDIT, ROW_EDIT, NULL, 30);
        full(f, PREF_APPS_APPLY, ROW_ACTION, T(P_APPLY), 30);
        head(f, T(P_GESTURES));
        for (int i = 0; i < COUNTOF(gestures); i++) {
            const Gesture *row = &gestures[i];
            pair(f, P_GESTURE + i, g_tr[row->action], P_GESTURE + 40 + i, ROW_TEXT,
                 row->translated_keys ? g_tr[row->translated_keys] : row->keys);
        }
        break;
    case PG_OCR:
        begin_card(f);
        full_help(f, IDC_O_STATE, ROW_TEXT, S.ocr_state, 28, SNIPLITE_PORTABLE ? S_P_OCR_PORTABLE : S_O_HINT);
        if (SNIPLITE_PORTABLE) {
            break;
        }
        action_pair(f, IDC_O_INSTALL, T(O_INSTALL_BTN), T(O_CANCEL_BTN), IDC_O_REMOVE, T(O_REMOVE_BTN));
        full(f, IDC_O_BAR, ROW_PROGRESS, NULL, 12);
        full(f, IDC_O_STATUS, ROW_TEXT, NULL, 30);
        break;
    case PG_UPDATE: {
        begin_card(f);
        WCHAR version[128];
        wsprintfW(version, T(U_VERSION), SNIPLITE_VERSION);
        full_help(f, IDC_U_VERSION, ROW_TEXT, version, 28, SNIPLITE_PORTABLE ? S_P_UPDATE_PORTABLE : S_U_HINT);
        if (SNIPLITE_PORTABLE) {
            break;
        }
        action_pair(f, IDC_U_CHECK, T(U_CHECK_BTN), NULL, IDC_U_INSTALL, T(U_INSTALL_BTN));
        full(f, IDC_U_STATUS, ROW_TEXT, NULL, 44);
        full(f, IDC_U_AUTO, ROW_CHECK, T(U_AUTO), 32);
        break;
    }
    case PG_ABOUT:
        begin_card(f);
        full_help(f, IDC_VERSION, ROW_TEXT,
                  SNIPLITE_PORTABLE ? SNIPLITE_PRODUCT L" " SNIPLITE_VERSION L" portable"
                                    : SNIPLITE_PRODUCT L" " SNIPLITE_VERSION,
                  30, S_P_AUTHORS);
        full(f, IDC_TAGLINE, ROW_TEXT, T(TAGLINE), 25);
        full(f, IDC_LICENSE, ROW_TEXT, T(A_LICENSE), 25);
        full(f, IDC_PROJECT, ROW_ACTION, T(P_GITHUB), 32);
        break;
    }
    end_card(f);
    if (which != PG_ABOUT && which != PG_OCR && !(which == PG_UPDATE && SNIPLITE_PORTABLE)) {
        int w = MINI(f->w, action_width(f, IDC_DEFAULTS, T(DEFAULTS))), h = dip(p, 28);
        widget(f, IDC_DEFAULTS, ROW_ACTION, T(DEFAULTS), f->x + f->w - w, f->y, w, h);
        f->y += h;
    }
    if (f->measure_dc)
        ReleaseDC(p, f->measure_dc);
    return f->y + dip(p, 12);
}
