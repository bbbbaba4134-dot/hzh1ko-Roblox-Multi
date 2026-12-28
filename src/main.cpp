#include <Windows.h>
#include <CommCtrl.h>
#include <Msimg32.h>
#include <ShlObj.h>
#include <string>
#include <thread>
#include <atomic>

#include "singleton_closer.h"
#include "process.h"
#include "lang.h"

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "msimg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

static constexpr int WINDOW_W = 520;
static constexpr int WINDOW_H = 580;
static constexpr int TIMER_REFRESH = 1;
static constexpr int TIMER_STATUS_CLEAR = 2;

static COLORREF BG_TOP       = RGB(25, 25, 35);
static COLORREF BG_BOTTOM    = RGB(15, 15, 22);
static COLORREF ACCENT        = RGB(88, 101, 242);
static COLORREF ACCENT_HOVER  = RGB(71, 82, 196);
static COLORREF TEXT_PRIMARY   = RGB(230, 230, 240);
static COLORREF TEXT_SECONDARY = RGB(140, 140, 160);
static COLORREF TEXT_SUCCESS   = RGB(87, 242, 135);
static COLORREF TEXT_ERROR     = RGB(237, 66, 69);
static COLORREF PANEL_BG      = RGB(32, 34, 37);
static COLORREF TAB_ACTIVE    = RGB(88, 101, 242);
static COLORREF TAB_INACTIVE  = RGB(47, 49, 54);

struct AppState {
    Language    currentLang   = LANG_TR;
    int         activeGames   = 0;
    std::wstring statusText;
    COLORREF    statusColor   = TEXT_PRIMARY;
    bool        isWorking     = false;
    bool        btnHover      = false;
    RECT        btnRect       = {0, 0, 0, 0};
    RECT        langTabRects[LANG_COUNT] = {};
};

static AppState g_state;
static HFONT g_fontTitle   = nullptr;
static HFONT g_fontBold    = nullptr;
static HFONT g_fontNormal  = nullptr;
static HFONT g_fontSmall   = nullptr;
static HFONT g_fontButton  = nullptr;

static void CreateFonts() {
    g_fontTitle  = CreateFontW(-24, 0, 0, 0, FW_BOLD,   0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fontBold   = CreateFontW(-16, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fontNormal = CreateFontW(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fontSmall  = CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fontButton = CreateFontW(-15, 0, 0, 0, FW_BOLD,   0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
}

static void DestroyFonts() {
    DeleteObject(g_fontTitle);
    DeleteObject(g_fontBold);
    DeleteObject(g_fontNormal);
    DeleteObject(g_fontSmall);
    DeleteObject(g_fontButton);
}

static void FillGradient(HDC hdc, const RECT& rc, COLORREF top, COLORREF bottom) {
    TRIVERTEX verts[2] = {};
    verts[0].x = rc.left;  verts[0].y = rc.top;
    verts[0].Red   = static_cast<COLOR16>(GetRValue(top) << 8);
    verts[0].Green = static_cast<COLOR16>(GetGValue(top) << 8);
    verts[0].Blue  = static_cast<COLOR16>(GetBValue(top) << 8);
    verts[0].Alpha = 0;

    verts[1].x = rc.right; verts[1].y = rc.bottom;
    verts[1].Red   = static_cast<COLOR16>(GetRValue(bottom) << 8);
    verts[1].Green = static_cast<COLOR16>(GetGValue(bottom) << 8);
    verts[1].Blue  = static_cast<COLOR16>(GetBValue(bottom) << 8);
    verts[1].Alpha = 0;

    GRADIENT_RECT gr = {0, 1};
    GradientFill(hdc, verts, 2, &gr, 1, GRADIENT_FILL_RECT_V);
}

static void FillRoundRect(HDC hdc, const RECT& rc, int radius, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    HRGN rgn = CreateRoundRectRgn(rc.left, rc.top, rc.right, rc.bottom, radius, radius);
    FillRgn(hdc, rgn, brush);
    DeleteObject(rgn);
    DeleteObject(brush);
}

static void DrawTextShadow(HDC hdc, const wchar_t* text, RECT rc, UINT fmt, COLORREF color) {
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, color);
    DrawTextW(hdc, text, -1, &rc, fmt);
}

static const LangStrings& L() {
    return g_Lang[g_state.currentLang];
}

static void PaintWindow(HWND hwnd, HDC hdc) {
    RECT clientRect;
    GetClientRect(hwnd, &clientRect);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, clientRect.right, clientRect.bottom);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDC, memBmp));

    FillGradient(memDC, clientRect, BG_TOP, BG_BOTTOM);

    int y = 20;

    SelectObject(memDC, g_fontTitle);
    RECT titleRect = {0, y, clientRect.right, y + 36};
    DrawTextShadow(memDC, L().title, titleRect, DT_CENTER | DT_SINGLELINE, TEXT_PRIMARY);
    y += 44;

    int tabW = (clientRect.right - 40) / LANG_COUNT;
    int tabX = 20;
    for (int i = 0; i < LANG_COUNT; i++) {
        RECT tabRect = {tabX, y, tabX + tabW - 2, y + 28};
        g_state.langTabRects[i] = tabRect;
        COLORREF tabColor = (i == g_state.currentLang) ? TAB_ACTIVE : TAB_INACTIVE;
        FillRoundRect(memDC, tabRect, 6, tabColor);

        SelectObject(memDC, g_fontSmall);
        DrawTextShadow(memDC, g_Lang[i].langName, tabRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE, TEXT_PRIMARY);
        tabX += tabW;
    }
    y += 40;

    COLORREF btnColor = g_state.btnHover ? ACCENT_HOVER : ACCENT;
    RECT btnRect = {60, y, clientRect.right - 60, y + 48};
    g_state.btnRect = btnRect;
    FillRoundRect(memDC, btnRect, 10, btnColor);

    SelectObject(memDC, g_fontButton);
    DrawTextShadow(memDC, L().launchButton, btnRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(255, 255, 255));
    y += 60;

    SelectObject(memDC, g_fontBold);
    std::wstring gameCountText = L().activeGames + std::wstring(L": ") + std::to_wstring(g_state.activeGames);
    RECT gameRect = {20, y, clientRect.right - 20, y + 24};
    DrawTextShadow(memDC, gameCountText.c_str(), gameRect, DT_CENTER | DT_SINGLELINE, TEXT_SECONDARY);
    y += 28;

    if (!g_state.statusText.empty()) {
        SelectObject(memDC, g_fontNormal);
        RECT statusRect = {20, y, clientRect.right - 20, y + 22};
        DrawTextShadow(memDC, g_state.statusText.c_str(), statusRect, DT_CENTER | DT_SINGLELINE, g_state.statusColor);
        y += 26;
    } else {
        y += 4;
    }
    y += 8;

    RECT panelRect = {16, y, clientRect.right - 16, clientRect.bottom - 60};
    FillRoundRect(memDC, panelRect, 10, PANEL_BG);

    int panelY = y + 14;
    SelectObject(memDC, g_fontBold);
    RECT howRect = {30, panelY, clientRect.right - 30, panelY + 22};
    DrawTextShadow(memDC, L().howToUse, howRect, DT_LEFT | DT_SINGLELINE, ACCENT);
    panelY += 30;

    SelectObject(memDC, g_fontNormal);
    const wchar_t* steps[] = { L().step1, L().step2, L().step3, L().step4, L().step5, L().goodGames };
    for (int i = 0; i < 6; i++) {
        RECT stepRect = {30, panelY, clientRect.right - 30, panelY + 50};
        DrawTextW(memDC, steps[i], -1, &stepRect, DT_LEFT | DT_WORDBREAK | DT_CALCRECT);
        int h = stepRect.bottom - stepRect.top;
        stepRect = {30, panelY, clientRect.right - 30, panelY + h};
        COLORREF stepColor = (i == 5) ? TEXT_SUCCESS : TEXT_PRIMARY;
        DrawTextShadow(memDC, steps[i], stepRect, DT_LEFT | DT_WORDBREAK, stepColor);
        panelY += h + 6;
    }

    int footerY = clientRect.bottom - 50;
    SelectObject(memDC, g_fontSmall);

    RECT freeRect = {20, footerY, clientRect.right - 20, footerY + 16};
    DrawTextShadow(memDC, L().freeNotice, freeRect, DT_CENTER | DT_SINGLELINE, TEXT_SECONDARY);
    footerY += 18;

    std::wstring contactLine = std::wstring(L().contactUs) + L" \u2014 Discord: hzh1ko";
    RECT contactRect = {20, footerY, clientRect.right - 20, footerY + 16};
    DrawTextShadow(memDC, contactLine.c_str(), contactRect, DT_CENTER | DT_SINGLELINE, TEXT_SECONDARY);

    BitBlt(hdc, 0, 0, clientRect.right, clientRect.bottom, memDC, 0, 0, SRCCOPY);

    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

static void DoLaunch(HWND hwnd) {
    if (g_state.isWorking)
        return;

    g_state.isWorking = true;
    g_state.statusText = L().clearingLocks;
    g_state.statusColor = TEXT_SECONDARY;
    InvalidateRect(hwnd, nullptr, FALSE);

    std::thread([hwnd]() {
        auto pids = FindProcessesByName(L"RobloxPlayerBeta.exe");

        if (pids.empty()) {
            g_state.statusText = L().notFound;
            g_state.statusColor = TEXT_ERROR;
            g_state.isWorking = false;
            InvalidateRect(hwnd, nullptr, FALSE);
            SetTimer(hwnd, TIMER_STATUS_CLEAR, 4000, nullptr);
            return;
        }

        int closed = CloseRobloxSingletonEvents(pids);

        if (closed >= 0) {
            g_state.statusText = L().launched;
            g_state.statusColor = TEXT_SUCCESS;
        } else {
            g_state.statusText = L().runAsAdmin;
            g_state.statusColor = TEXT_ERROR;
        }

        g_state.isWorking = false;
        InvalidateRect(hwnd, nullptr, FALSE);
        SetTimer(hwnd, TIMER_STATUS_CLEAR, 4000, nullptr);
    }).detach();
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        SetTimer(hwnd, TIMER_REFRESH, 2000, nullptr);
        return 0;

    case WM_TIMER:
        if (wp == TIMER_REFRESH) {
            g_state.activeGames = CountRobloxInstances();
            InvalidateRect(hwnd, nullptr, FALSE);
        } else if (wp == TIMER_STATUS_CLEAR) {
            KillTimer(hwnd, TIMER_STATUS_CLEAR);
            g_state.statusText.clear();
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        PaintWindow(hwnd, hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_MOUSEMOVE: {
        POINT pt = {LOWORD(lp), HIWORD(lp)};
        bool wasHover = g_state.btnHover;
        g_state.btnHover = PtInRect(&g_state.btnRect, pt) != 0;
        if (wasHover != g_state.btnHover)
            InvalidateRect(hwnd, &g_state.btnRect, FALSE);

        TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hwnd, 0};
        TrackMouseEvent(&tme);
        return 0;
    }

    case WM_MOUSELEAVE:
        if (g_state.btnHover) {
            g_state.btnHover = false;
            InvalidateRect(hwnd, &g_state.btnRect, FALSE);
        }
        return 0;

    case WM_LBUTTONDOWN: {
        POINT pt = {LOWORD(lp), HIWORD(lp)};

        if (PtInRect(&g_state.btnRect, pt)) {
            DoLaunch(hwnd);
            return 0;
        }

        for (int i = 0; i < LANG_COUNT; i++) {
            if (PtInRect(&g_state.langTabRects[i], pt)) {
                g_state.currentLang = static_cast<Language>(i);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
        }
        return 0;
    }

    case WM_NCHITTEST: {
        LRESULT hit = DefWindowProcW(hwnd, msg, wp, lp);
        if (hit == HTCLIENT) {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            if (pt.y < 50 && !PtInRect(&g_state.btnRect, pt)) {
                bool onTab = false;
                for (int i = 0; i < LANG_COUNT; i++) {
                    if (PtInRect(&g_state.langTabRects[i], pt)) {
                        onTab = true;
                        break;
                    }
                }
                if (!onTab)
                    return HTCAPTION;
            }
        }
        return hit;
    }

    case WM_DESTROY:
        KillTimer(hwnd, TIMER_REFRESH);
        KillTimer(hwnd, TIMER_STATUS_CLEAR);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int) {
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    CreateFonts();

    WNDCLASSEXW wc = {};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon         = LoadIconW(nullptr, IDI_APPLICATION);
    wc.lpszClassName = L"RobloxMultiClass";
    RegisterClassExW(&wc);

    RECT wr = {0, 0, WINDOW_W, WINDOW_H};
    AdjustWindowRect(&wr, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);
    int winW = wr.right - wr.left;
    int winH = wr.bottom - wr.top;

    HWND hwnd = CreateWindowExW(
        0, L"RobloxMultiClass", L"ROBLOX MULTI",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        (screenW - winW) / 2, (screenH - winH) / 2,
        winW, winH,
        nullptr, nullptr, hInst, nullptr);

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    DestroyFonts();
    return static_cast<int>(msg.wParam);
}
