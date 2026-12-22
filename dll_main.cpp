#include <windows.h>
#include <msctf.h>
#include <string>
#include <new>
#include "guids.h"
#include "text_service.h"

static HINSTANCE g_hInstance = nullptr;
static LONG g_dllRefCount = 0;

class ClassFactory : public IClassFactory {
public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppvObj) override {
        if (!ppvObj) return E_INVALIDARG;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IClassFactory)) {
            *ppvObj = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&g_dllRefCount); }
    STDMETHODIMP_(ULONG) Release() override {
        LONG c = InterlockedDecrement(&g_dllRefCount);
        if (c == 0) delete this;
        return c;
    }
    STDMETHODIMP CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppvObj) override {
        if (pUnkOuter) return CLASS_E_NOAGGREGATION;
        auto* svc = new (std::nothrow) ZoomCangjieTextService(g_hInstance);
        if (!svc) return E_OUTOFMEMORY;
        HRESULT hr = svc->QueryInterface(riid, ppvObj);
        svc->Release();
        return hr;
    }
    STDMETHODIMP LockServer(BOOL fLock) override {
        if (fLock) InterlockedIncrement(&g_dllRefCount);
        else InterlockedDecrement(&g_dllRefCount);
        return S_OK;
    }
};

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved) {
    UNREFERENCED_PARAMETER(lpReserved);
    if (reason == DLL_PROCESS_ATTACH) {
        g_hInstance = hModule;
        DisableThreadLibraryCalls(hModule);
    }
    return TRUE;
}

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void** ppv) {
    if (!IsEqualCLSID(rclsid, CLSID_ZoomCangjieTextService)) {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    auto* factory = new (std::nothrow) ClassFactory();
    if (!factory) return E_OUTOFMEMORY;
    HRESULT hr = factory->QueryInterface(riid, ppv);
    factory->Release();
    return hr;
}

STDAPI DllCanUnloadNow(void) {
    return (g_dllRefCount == 0) ? S_OK : S_FALSE;
}

STDAPI DllRegisterServer(void) {
    wchar_t modulePath[MAX_PATH] = {};
    GetModuleFileNameW(g_hInstance, modulePath, MAX_PATH);

    wchar_t clsidStr[64] = {};
    StringFromGUID2(CLSID_ZoomCangjieTextService, clsidStr, ARRAYSIZE(clsidStr));

    std::wstring subKey = std::wstring(L"CLSID\\") + clsidStr + L"\\InProcServer32";
    HKEY hKey = nullptr;
    if (RegCreateKeyExW(HKEY_CLASSES_ROOT, subKey.c_str(), 0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(hKey, nullptr, 0, REG_SZ, reinterpret_cast<const BYTE*>(modulePath), static_cast<DWORD>((wcslen(modulePath) + 1) * sizeof(wchar_t)));
        static const wchar_t threadingModel[] = L"Apartment";
        RegSetValueExW(hKey, L"ThreadingModel", 0, REG_SZ, reinterpret_cast<const BYTE*>(threadingModel), sizeof(threadingModel));
        RegCloseKey(hKey);
    }

    ITfInputProcessorProfiles* pProfiles = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_TF_InputProcessorProfiles, nullptr, CLSCTX_INPROC_SERVER, IID_ITfInputProcessorProfiles, reinterpret_cast<void**>(&pProfiles)))) {
        static const wchar_t desc[] = L"自訂放大倉頡輸入法 (100%-300%)";
        pProfiles->Register(CLSID_ZoomCangjieTextService);
        pProfiles->AddLanguageProfile(
            CLSID_ZoomCangjieTextService,
            MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_HONGKONG),
            GUID_ZoomCangjieProfile,
            desc,
            static_cast<ULONG>(wcslen(desc)),
            modulePath,
            static_cast<ULONG>(wcslen(modulePath)),
            0
        );
        pProfiles->Release();
    }
    return S_OK;
}

STDAPI DllUnregisterServer(void) {
    ITfInputProcessorProfiles* pProfiles = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_TF_InputProcessorProfiles, nullptr, CLSCTX_INPROC_SERVER, IID_ITfInputProcessorProfiles, reinterpret_cast<void**>(&pProfiles)))) {
        pProfiles->Unregister(CLSID_ZoomCangjieTextService);
        pProfiles->Release();
    }
    return S_OK;
}