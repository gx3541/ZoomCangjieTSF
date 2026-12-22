#include <initguid.h>
#include <msctf.h>
#include "guids.h"

// 僅在 guids.h 只有 extern 宣告時使用；若 guids.h 已用 DEFINE_GUID，請勿重複定義
#ifdef ZOOM_CANGJIE_MANUAL_GUID_DEFS
EXTERN_C const CLSID CLSID_ZoomCangjieTextService =
    { 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };

EXTERN_C const GUID GUID_ZoomCangjieProfile =
    { 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } };
#endif