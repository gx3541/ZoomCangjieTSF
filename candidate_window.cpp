#define NOMINMAX
#include "candidate_window.h"
#include "guids.h"
#include <algorithm>
#include <cstdio>

static const wchar_t* kCandWndClass = L"ZoomCangjieCandidateWndClass";

CandidateWindow::CandidateWindow() {
    LoadScaleFromRegistry();
}

CandidateWindow::~CandidateWindow() {
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
}

void CandidateWindow::LoadScaleFromRegistry() {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, ZOOM_CANGJIE_REG_KEY, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD val = 100;
        DWORD size = sizeof(val);
        DWORD type = 0;
        if (RegQueryValueExW(hKey, ZOOM_CANGJIE_SCALE_VAL, nullptr, &type, reinterpret_cast<LPBYTE>(&val), &size) == ERROR_SUCCESS && type == REG_DWORD) {
            auto it = std::find(kScaleOptions.begin(), kScaleOptions.end(), static_cast<int>(val));
            if (it != kScaleOptions.end()) {
                m_scalePercent = *it;
            }
        }
        RegCloseKey(hKey);
    }
}

void CandidateWindow::SaveScaleToRegistry() const {
    HKEY hKey = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, ZOOM_CANGJIE_REG_KEY, 0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        DWORD val = static_cast<DWORD>(m_scalePercent);
        RegSetValueExW(hKey, ZOOM_CANGJIE_SCALE_VAL, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&val), sizeof(val));
        RegCloseKey(hKey);
    }
}

void CandidateWindow::SetScalePercent(int scalePercent) {
    auto it = std::find(kScaleOptions.begin(), kScaleOptions.end(), scalePercent);
    if (it != kScaleOptions.end()) {
        m_scalePercent = *it;
        SaveScaleToRegistry();
        if (m_hwnd && IsWindowVisible(m_hwnd)) {
            InvalidateRect(m_hwnd, nullptr, TRUE);
        }
    }
}

void CandidateWindow::CycleScalePercent(bool increase) {
    auto it = std::find(kScaleOptions.begin(), kScaleOptions.end(), m_scalePercent);
    size_t idx = (it != kScaleOptions.end()) ? static_cast<size_t>(std::distance(kScaleOptions.begin(), it)) : 0;
    if (increase) {
        if (idx + 1 < kScaleOptions.size()) ++idx;
    } else {
        if (idx > 0) --idx;
    }
    SetScalePercent(kScaleOptions[idx]);
}

bool CandidateWindow::Create(HINSTANCE hInstance) {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = kCandWndClass;
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    m_hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kCandWndClass,
        L"",
        WS_POPUP | WS_BORDER,
        0, 0, 320, 120,
        nullptr, nullptr, hInstance, this
    );
    return m_hwnd != nullptr;
}

void CandidateWindow::ShowAt(POINT caretPt, const std::wstring& code, const std::wstring& radicals, const std::vector<wchar_t>& candidates) {
    if (!m_hwnd) return;
    m_code = code;
    m_radicals = radicals;
    m_candidates = candidates;

    double factor = m_scalePercent / 100.0;
    int candCount = static_cast<int>((std::min)(m_candidates.size(), static_cast<size_t>(9)));
    int itemWidth = static_cast<int>(56 * factor);
    int headerHeight = static_cast<int>(30 * factor);
    int candHeight = static_cast<int>(44 * factor);

    int width = (std::max)(static_cast<int>(260 * factor), candCount * itemWidth + static_cast<int>(24 * factor));
    int height = headerHeight + candHeight + static_cast<int>(16 * factor);

    SetWindowPos(m_hwnd, HWND_TOPMOST, caretPt.x, caretPt.y + 24, width, height, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(m_hwnd, nullptr, TRUE);
}

void CandidateWindow::Hide() {
    if (m_hwnd && IsWindowVisible(m_hwnd)) {
        ShowWindow(m_hwnd, SWP_HIDEWINDOW);
    }
}

bool CandidateWindow::IsVisible() const {
    return m_hwnd && IsWindowVisible(m_hwnd);
}

LRESULT CALLBACK CandidateWindow::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    CandidateWindow* self = reinterpret_cast<CandidateWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        auto cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        self = reinterpret_cast<CandidateWindow*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }

    if (self && msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        self->OnPaint(hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void CandidateWindow::OnPaint(HDC hdc) {
    double factor = m_scalePercent / 100.0;
    int headerFontSize = static_cast<int>(14 * factor);
    int candFontSize = static_cast<int>(22 * factor);

    HFONT hHeaderFont = CreateFontW(
        -headerFontSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Microsoft JhengHei UI"
    );

    HFONT hCandFont = CreateFontW(
        -candFontSize, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Microsoft JhengHei UI"
    );

    SetBkMode(hdc, TRANSPARENT);
    HFONT oldFont = static_cast<HFONT>(SelectObject(hdc, hHeaderFont));

    std::wstring headerText = m_code + L"  [" + m_radicals + L"]  (" + std::to_wstring(m_scalePercent) + L"%)";
    SetTextColor(hdc, RGB(0, 102, 204));
    TextOutW(hdc, static_cast<int>(10 * factor), static_cast<int>(8 * factor), headerText.c_str(), static_cast<int>(headerText.size()));

    SelectObject(hdc, hCandFont);
    int x = static_cast<int>(10 * factor);
    int y = static_cast<int>(34 * factor);
    int stepX = static_cast<int>(54 * factor);

    size_t limit = (std::min)(m_candidates.size(), static_cast<size_t>(9));
    for (size_t i = 0; i < limit; ++i) {
        wchar_t buf[8];
        swprintf_s(buf, L"%zu.%lc", i + 1, m_candidates[i]);
        SetTextColor(hdc, (i == 0) ? RGB(180, 0, 0) : RGB(30, 30, 30));
        TextOutW(hdc, x + static_cast<int>(i) * stepX, y, buf, static_cast<int>(wcslen(buf)));
    }

    SelectObject(hdc, oldFont);
    DeleteObject(hCandFont);
    DeleteObject(hHeaderFont);
}