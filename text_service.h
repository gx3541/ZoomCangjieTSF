#pragma once
#include <windows.h>
#include <msctf.h>
#include <string>
#include "cangjie_table.h"
#include "candidate_window.h"

class ZoomCangjieTextService :
    public ITfTextInputProcessor,
    public ITfKeyEventSink,
    public ITfCompositionSink {
public:
    ZoomCangjieTextService(HINSTANCE hInstance);
    ~ZoomCangjieTextService();

    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** ppvObj) override;
    STDMETHODIMP_(ULONG) AddRef() override;
    STDMETHODIMP_(ULONG) Release() override;

    // ITfTextInputProcessor
    STDMETHODIMP Activate(ITfThreadMgr* ptim, TfClientId tid) override;
    STDMETHODIMP Deactivate() override;

    // ITfKeyEventSink
    STDMETHODIMP OnSetFocus(BOOL fForeground) override;
    STDMETHODIMP OnTestKeyDown(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) override;
    STDMETHODIMP OnKeyDown(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) override;
    STDMETHODIMP OnTestKeyUp(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) override;
    STDMETHODIMP OnKeyUp(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) override;
    STDMETHODIMP OnPreservedKey(ITfContext* pic, REFGUID rguid, BOOL* pfEaten) override;

    // ITfCompositionSink
    STDMETHODIMP OnCompositionTerminated(TfEditCookie ecWrite, ITfComposition* pComposition) override;

    void SetCandidateScale(int scalePercent);

private:
    HRESULT UpdateCompositionAndCandidate(ITfContext* pic);
    HRESULT CommitText(ITfContext* pic, const std::wstring& text);
    void ClearBuffer(ITfContext* pic);
    POINT GetCaretScreenPos(ITfContext* pic);

    LONG m_refCount = 1;
    HINSTANCE m_hInstance = nullptr;
    ITfThreadMgr* m_pThreadMgr = nullptr;
    TfClientId m_clientId = TF_CLIENTID_NULL;
    ITfComposition* m_pComposition = nullptr;

    std::wstring m_codeBuffer;
    CangjieTable m_table;
    CandidateWindow m_candWnd;
};