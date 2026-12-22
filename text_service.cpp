#include <cwctype>
#include "text_service.h"
#include "guids.h"

ZoomCangjieTextService::ZoomCangjieTextService(HINSTANCE hInstance)
    : m_hInstance(hInstance) {
    m_candWnd.Create(hInstance);
}

ZoomCangjieTextService::~ZoomCangjieTextService() {
    if (m_pComposition) {
        m_pComposition->Release();
        m_pComposition = nullptr;
    }
}

STDMETHODIMP ZoomCangjieTextService::QueryInterface(REFIID riid, void** ppvObj) {
    if (!ppvObj) return E_INVALIDARG;
    *ppvObj = nullptr;
    if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_ITfTextInputProcessor)) {
        *ppvObj = static_cast<ITfTextInputProcessor*>(this);
    } else if (IsEqualIID(riid, IID_ITfKeyEventSink)) {
        *ppvObj = static_cast<ITfKeyEventSink*>(this);
    } else if (IsEqualIID(riid, IID_ITfCompositionSink)) {
        *ppvObj = static_cast<ITfCompositionSink*>(this);
    } else {
        return E_NOINTERFACE;
    }
    AddRef();
    return S_OK;
}

STDMETHODIMP_(ULONG) ZoomCangjieTextService::AddRef() {
    return InterlockedIncrement(&m_refCount);
}

STDMETHODIMP_(ULONG) ZoomCangjieTextService::Release() {
    LONG count = InterlockedDecrement(&m_refCount);
    if (count == 0) {
        delete this;
    }
    return count;
}

STDMETHODIMP ZoomCangjieTextService::Activate(ITfThreadMgr* ptim, TfClientId tid) {
    m_pThreadMgr = ptim;
    if (m_pThreadMgr) m_pThreadMgr->AddRef();
    m_clientId = tid;

    ITfKeystrokeMgr* pKeyMgr = nullptr;
    if (m_pThreadMgr && SUCCEEDED(m_pThreadMgr->QueryInterface(IID_ITfKeystrokeMgr, reinterpret_cast<void**>(&pKeyMgr)))) {
        pKeyMgr->AdviseKeyEventSink(m_clientId, static_cast<ITfKeyEventSink*>(this), TRUE);
        pKeyMgr->Release();
    }
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::Deactivate() {
    m_candWnd.Hide();
    ITfKeystrokeMgr* pKeyMgr = nullptr;
    if (m_pThreadMgr && SUCCEEDED(m_pThreadMgr->QueryInterface(IID_ITfKeystrokeMgr, reinterpret_cast<void**>(&pKeyMgr)))) {
        pKeyMgr->UnadviseKeyEventSink(m_clientId);
        pKeyMgr->Release();
    }
    if (m_pThreadMgr) {
        m_pThreadMgr->Release();
        m_pThreadMgr = nullptr;
    }
    m_clientId = TF_CLIENTID_NULL;
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::OnSetFocus(BOOL fForeground) {
    if (!fForeground) {
        m_candWnd.Hide();
    }
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::OnTestKeyDown(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) {
    UNREFERENCED_PARAMETER(pic);
    UNREFERENCED_PARAMETER(lParam);
    *pfEaten = FALSE;

    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (ctrl && shift && (wParam == VK_OEM_PLUS || wParam == VK_OEM_MINUS)) {
        *pfEaten = TRUE;
        return S_OK;
    }

    if (wParam >= 'A' && wParam <= 'Z' && m_codeBuffer.size() < 5) {
        *pfEaten = TRUE;
    } else if (!m_codeBuffer.empty()) {
        if (wParam == VK_BACK || wParam == VK_ESCAPE || wParam == VK_SPACE || (wParam >= '1' && wParam <= '9')) {
            *pfEaten = TRUE;
        }
    }
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::OnKeyDown(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) {
    UNREFERENCED_PARAMETER(lParam);
    *pfEaten = FALSE;

    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (ctrl && shift && wParam == VK_OEM_PLUS) {
        m_candWnd.CycleScalePercent(true);
        UpdateCompositionAndCandidate(pic);
        *pfEaten = TRUE;
        return S_OK;
    }
    if (ctrl && shift && wParam == VK_OEM_MINUS) {
        m_candWnd.CycleScalePercent(false);
        UpdateCompositionAndCandidate(pic);
        *pfEaten = TRUE;
        return S_OK;
    }

    if (wParam >= 'A' && wParam <= 'Z') {
        if (m_codeBuffer.size() < 5) {
            m_codeBuffer.push_back(static_cast<wchar_t>(towlower(static_cast<wint_t>(wParam))));
            UpdateCompositionAndCandidate(pic);
        }
        *pfEaten = TRUE;
        return S_OK;
    }

    if (!m_codeBuffer.empty()) {
        if (wParam == VK_BACK) {
            m_codeBuffer.pop_back();
            if (m_codeBuffer.empty()) {
                ClearBuffer(pic);
            } else {
                UpdateCompositionAndCandidate(pic);
            }
            *pfEaten = TRUE;
            return S_OK;
        }
        if (wParam == VK_ESCAPE) {
            ClearBuffer(pic);
            *pfEaten = TRUE;
            return S_OK;
        }

        auto cands = m_table.Lookup(m_codeBuffer);
        if (!cands.empty()) {
            size_t pickIdx = static_cast<size_t>(-1);
            if (wParam == VK_SPACE) {
                pickIdx = 0;
            } else if (wParam >= '1' && wParam <= '9') {
                size_t idx = static_cast<size_t>(wParam - '1');
                if (idx < cands.size()) pickIdx = idx;
            }
            if (pickIdx != static_cast<size_t>(-1)) {
                std::wstring chosen(1, cands[pickIdx]);
                CommitText(pic, chosen);
                *pfEaten = TRUE;
                return S_OK;
            }
        }
    }
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::OnTestKeyUp(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) {
    UNREFERENCED_PARAMETER(pic);
    UNREFERENCED_PARAMETER(wParam);
    UNREFERENCED_PARAMETER(lParam);
    *pfEaten = FALSE;
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::OnKeyUp(ITfContext* pic, WPARAM wParam, LPARAM lParam, BOOL* pfEaten) {
    UNREFERENCED_PARAMETER(pic);
    UNREFERENCED_PARAMETER(wParam);
    UNREFERENCED_PARAMETER(lParam);
    *pfEaten = FALSE;
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::OnPreservedKey(ITfContext* pic, REFGUID rguid, BOOL* pfEaten) {
    UNREFERENCED_PARAMETER(pic);
    UNREFERENCED_PARAMETER(rguid);
    *pfEaten = FALSE;
    return S_OK;
}

STDMETHODIMP ZoomCangjieTextService::OnCompositionTerminated(TfEditCookie ecWrite, ITfComposition* pComposition) {
    UNREFERENCED_PARAMETER(ecWrite);
    if (m_pComposition == pComposition && m_pComposition) {
        m_pComposition->Release();
        m_pComposition = nullptr;
    }
    m_codeBuffer.clear();
    m_candWnd.Hide();
    return S_OK;
}

void ZoomCangjieTextService::SetCandidateScale(int scalePercent) {
    m_candWnd.SetScalePercent(scalePercent);
}

POINT ZoomCangjieTextService::GetCaretScreenPos(ITfContext* pic) {
    POINT pt = { 200, 200 };
    GetCursorPos(&pt);

    ITfContextView* pView = nullptr;
    if (pic && SUCCEEDED(pic->GetActiveView(&pView))) {
        TF_SELECTION sel = {};
        ULONG fetched = 0;
        if (SUCCEEDED(pView->GetSelection(TF_DEFAULT_EDIT_COOKIE, TF_DEFAULT_SELECTION, 1, &sel, &fetched)) && fetched > 0) {
            RECT rc = {};
            BOOL clipped = FALSE;
            if (SUCCEEDED(pView->GetTextExt(TF_DEFAULT_EDIT_COOKIE, sel.range, &rc, &clipped))) {
                pt.x = rc.left;
                pt.y = rc.bottom;
            }
            if (sel.range) sel.range->Release();
        }
        pView->Release();
    }
    return pt;
}

HRESULT ZoomCangjieTextService::UpdateCompositionAndCandidate(ITfContext* pic) {
    std::wstring radicals = m_table.CodeToRadicals(m_codeBuffer);
    auto cands = m_table.Lookup(m_codeBuffer);
    m_candWnd.ShowAt(GetCaretScreenPos(pic), m_codeBuffer, radicals, cands);
    return S_OK;
}

HRESULT ZoomCangjieTextService::CommitText(ITfContext* pic, const std::wstring& text) {
    if (pic) {
        TF_SELECTION sel = {};
        ULONG fetched = 0;
        if (SUCCEEDED(pic->GetSelection(TF_DEFAULT_EDIT_COOKIE, TF_DEFAULT_SELECTION, 1, &sel, &fetched)) && fetched > 0) {
            sel.range->SetText(TF_DEFAULT_EDIT_COOKIE, 0, text.c_str(), static_cast<LONG>(text.size()));
            sel.range->Collapse(TF_DEFAULT_EDIT_COOKIE, TF_AE_END);
            pic->SetSelection(TF_DEFAULT_EDIT_COOKIE, 1, &sel);
            sel.range->Release();
        }
    }
    m_codeBuffer.clear();
    m_candWnd.Hide();
    return S_OK;
}

void ZoomCangjieTextService::ClearBuffer(ITfContext* pic) {
    UNREFERENCED_PARAMETER(pic);
    m_codeBuffer.clear();
    m_candWnd.Hide();
}