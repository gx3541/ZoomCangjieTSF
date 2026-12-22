#include <windows.h>
#include <objbase.h>
#include <msctf.h>
#include <cwchar>
#include <new>

#include "guids.h"
// 若你的文字服務類別宣告在獨立標頭檔，取消下行註解並對齊名稱：
// #include "text_service.h"

namespace {

HMODULE g_hModule = nullptr;
volatile LONG g_dllRefCount = 0;

constexpr LANGID kLangIdZhHK = 0x0C04; // 繁體中文（香港特別行政區）；若需台灣改為 0x0404
constexpr wchar_t kServiceDesc[] = L"Zoom Cangjie TSF";
constexpr wchar_t kThreadingModel[] = L"Apartment";

void GuidToRegistryString(REFGUID guid, wchar_t (&out)[64]) {
    StringFromGUID2(guid, out, _countof(out));
}

HRESULT RegisterComServer(REFCLSID rclsid, HMODULE hModule, PCWSTR description) {
    wchar_t clsidStr[64] = {};
    GuidToRegistryString(rclsid, clsidStr);

    wchar_t keyPath[256] = {};
    swprintf_s(keyPath, L"SOFTWARE\\Classes\\CLSID\\%s", clsidStr);

    HKEY hKey = nullptr;
    LONG res = RegCreateKeyExW(
        HKEY_LOCAL_MACHINE,
        keyPath,
        0,
        nullptr,
        REG_OPTION_NON_VOLATILE,
        KEY_WRITE,
        nullptr,
        &hKey,
        nullptr);
    if (res != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(res);
    }

    if (description) {
        RegSetValueExW(
            hKey,
            nullptr,
            0,
            REG_SZ,
            reinterpret_cast<const BYTE*>(description),
            static_cast<DWORD>((wcslen(description) + 1) * sizeof(wchar_t)));
    }

    HKEY hInproc = nullptr;
    res = RegCreateKeyExW(
        hKey,
        L"InprocServer32",
        0,
        nullptr,
        REG_OPTION_NON_VOLATILE,
        KEY_WRITE,
        nullptr,
        &hInproc,
        nullptr);
    if (res != ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return HRESULT_FROM_WIN32(res);
    }

    wchar_t modulePath[MAX_PATH] = {};
    DWORD len = GetModuleFileNameW(hModule, modulePath, _countof(modulePath));
    if (len == 0 || len >= _countof(modulePath)) {
        RegCloseKey(hInproc);
        RegCloseKey(hKey);
        return E_FAIL;
    }

    res = RegSetValueExW(
        hInproc,
        nullptr,
        0,
        REG_SZ,
        reinterpret_cast<const BYTE*>(modulePath),
        static_cast<DWORD>((wcslen(modulePath) + 1) * sizeof(wchar_t)));

    if (res == ERROR_SUCCESS) {
        res = RegSetValueExW(
            hInproc,
            L"ThreadingModel",
            0,
            REG_SZ,
            reinterpret_cast<const BYTE*>(kThreadingModel),
            static_cast<DWORD>((wcslen(kThreadingModel) + 1) * sizeof(wchar_t)));
    }

    RegCloseKey(hInproc);
    RegCloseKey(hKey);
    return (res == ERROR_SUCCESS) ? S_OK : HRESULT_FROM_WIN32(res);
}

HRESULT UnregisterComServer(REFCLSID rclsid) {
    wchar_t clsidStr[64] = {};
    GuidToRegistryString(rclsid, clsidStr);

    wchar_t keyPath[256] = {};
    swprintf_s(keyPath, L"SOFTWARE\\Classes\\CLSID\\%s", clsidStr);

    LONG res = RegDeleteTreeW(HKEY_LOCAL_MACHINE, keyPath);
    if (res == ERROR_SUCCESS || res == ERROR_FILE_NOT_FOUND) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(res);
}

HRESULT RegisterTsfProfileAndCategory(
    REFCLSID rclsid,
    REFGUID guidProfile,
    LANGID langId,
    PCWSTR description,
    HMODULE hModule) {
    HRESULT hrCoInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool needUninit = SUCCEEDED(hrCoInit);

    HRESULT hrFinal = S_OK;

    ITfInputProcessorProfiles* pProfiles = nullptr;
    HRESULT hr = CoCreateInstance(
        CLSID_TF_InputProcessorProfiles,
        nullptr,
        CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&pProfiles));
    if (SUCCEEDED(hr) && pProfiles) {
        hr = pProfiles->Register(rclsid);
        if (SUCCEEDED(hr)) {
            wchar_t modulePath[MAX_PATH] = {};
            const DWORD pathLen = GetModuleFileNameW(hModule, modulePath, _countof(modulePath));
            hr = pProfiles->AddLanguageProfile(
                rclsid,
                langId,
                guidProfile,
                description,
                static_cast<ULONG>(wcslen(description)),
                (pathLen > 0 && pathLen < _countof(modulePath)) ? modulePath : nullptr,
                (pathLen > 0 && pathLen < _countof(modulePath)) ? pathLen : 0,
                0);
        }
        pProfiles->Release();
    } else {
        hrFinal = hr;
    }

    ITfCategoryMgr* pCategoryMgr = nullptr;
    HRESULT hrCat = CoCreateInstance(
        CLSID_TF_CategoryMgr,
        nullptr,
        CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&pCategoryMgr));
    if (SUCCEEDED(hrCat) && pCategoryMgr) {
        hrCat = pCategoryMgr->RegisterCategory(rclsid, GUID_TFCAT_TIP_KEYBOARD, rclsid);
        pCategoryMgr->Release();
    } else if (SUCCEEDED(hrFinal)) {
        hrFinal = hrCat;
    }

    if (SUCCEEDED(hrFinal) && FAILED(hr)) {
        hrFinal = hr;
    }

    if (needUninit) {
        CoUninitialize();
    }
    return hrFinal;
}

HRESULT UnregisterTsfProfile(REFCLSID rclsid) {
    HRESULT hrCoInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool needUninit = SUCCEEDED(hrCoInit);

    HRESULT hr = S_OK;
    ITfInputProcessorProfiles* pProfiles = nullptr;
    if (SUCCEEDED(CoCreateInstance(
            CLSID_TF_InputProcessorProfiles,
            nullptr,
            CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(&pProfiles))) &&
        pProfiles) {
        hr = pProfiles->Unregister(rclsid);
        pProfiles->Release();
    }

    if (needUninit) {
        CoUninitialize();
    }
    return hr;
}

// 方案 A：直接在匿名命名空間內實作，若 text_service.cpp 裡的類別名稱不同請同步修改
HRESULT CreateZoomCangjieTextService(IUnknown* pUnkOuter, REFIID riid, void** ppvObj) {
    if (!ppvObj) {
        return E_POINTER;
    }
    *ppvObj = nullptr;

    if (pUnkOuter != nullptr) {
        return CLASS_E_NOAGGREGATION;
    }

    auto* service = new (std::nothrow) ZoomCangjieTextService();
    if (!service) {
        return E_OUTOFMEMORY;
    }

    const HRESULT hr = service->QueryInterface(riid, ppvObj);
    service->Release();
    return hr;
}

class ZoomCangjieClassFactory final : public IClassFactory {
public:
    ZoomCangjieClassFactory() : refCount_(1) {
        InterlockedIncrement(&g_dllRefCount);
    }

    ~ZoomCangjieClassFactory() {
        InterlockedDecrement(&g_dllRefCount);
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IClassFactory)) {
            *ppvObject = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&refCount_));
    }

    ULONG STDMETHODCALLTYPE Release() override {
        const LONG count = InterlockedDecrement(&refCount_);
        if (count == 0) {
            delete this;
        }
        return static_cast<ULONG>(count);
    }

    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        *ppvObject = nullptr;
        if (pUnkOuter != nullptr && !IsEqualIID(riid, IID_IUnknown)) {
            return CLASS_E_NOAGGREGATION;
        }
        return CreateZoomCangjieTextService(pUnkOuter, riid, ppvObject);
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL fLock) override {
        if (fLock) {
            InterlockedIncrement(&g_dllRefCount);
        } else {
            InterlockedDecrement(&g_dllRefCount);
        }
        return S_OK;
    }

private:
    volatile LONG refCount_;
};

} // namespace

BOOL WINAPI DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved) {
    UNREFERENCED_PARAMETER(lpReserved);
    switch (dwReason) {
    case DLL_PROCESS_ATTACH:
        g_hModule = hModule;
        DisableThreadLibraryCalls(hModule);
        break;
    case DLL_PROCESS_DETACH:
        g_hModule = nullptr;
        break;
    default:
        break;
    }
    return TRUE;
}

STDAPI DllCanUnloadNow() {
    return (g_dllRefCount == 0) ? S_OK : S_FALSE;
}

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) {
    if (!ppv) {
        return E_POINTER;
    }
    *ppv = nullptr;

    if (!IsEqualCLSID(rclsid, CLSID_ZoomCangjieTextService)) {
        return CLASS_E_CLASSNOTAVAILABLE;
    }

    auto* factory = new (std::nothrow) ZoomCangjieClassFactory();
    if (!factory) {
        return E_OUTOFMEMORY;
    }

    const HRESULT hr = factory->QueryInterface(riid, ppv);
    factory->Release();
    return hr;
}

STDAPI DllRegisterServer() {
    HRESULT hr = RegisterComServer(CLSID_ZoomCangjieTextService, g_hModule, kServiceDesc);
    if (FAILED(hr)) {
        return hr;
    }

    hr = RegisterTsfProfileAndCategory(
        CLSID_ZoomCangjieTextService,
        GUID_ZoomCangjieProfile,
        kLangIdZhHK,
        kServiceDesc,
        g_hModule);
    if (FAILED(hr)) {
        UnregisterComServer(CLSID_ZoomCangjieTextService);
        return hr;
    }

    return S_OK;
}

STDAPI DllUnregisterServer() {
    const HRESULT hrTsf = UnregisterTsfProfile(GUID_ZoomCangjieProfile);
    const HRESULT hrCom = UnregisterComServer(CLSID_ZoomCangjieTextService);
    return FAILED(hrCom) ? hrCom : hrTsf;
}