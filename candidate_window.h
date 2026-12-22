#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <array>

class CandidateWindow {
public:
    static constexpr std::array<int, 9> kScaleOptions = {
        100, 125, 150, 175, 200, 225, 250, 275, 300
    };

    CandidateWindow();
    ~CandidateWindow();

    bool Create(HINSTANCE hInstance);
    void ShowAt(POINT caretPt, const std::wstring& code, const std::wstring& radicals, const std::vector<wchar_t>& candidates);
    void Hide();
    bool IsVisible() const;

    void SetScalePercent(int scalePercent);
    int GetScalePercent() const { return m_scalePercent; }
    void CycleScalePercent(bool increase);

private:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    void OnPaint(HDC hdc);
    void LoadScaleFromRegistry();
    void SaveScaleToRegistry() const;

    HWND m_hwnd = nullptr;
    int m_scalePercent = 100;
    std::wstring m_code;
    std::wstring m_radicals;
    std::vector<wchar_t> m_candidates;
};