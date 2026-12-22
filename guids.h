#pragma once
#include <guiddef.h>

// {8E4C2B71-3F9A-4D2E-B615-7A9C0E4F1234}
DEFINE_GUID(CLSID_ZoomCangjieTextService,
    0x8e4c2b71, 0x3f9a, 0x4d2e, 0xb6, 0x15, 0x7a, 0x9c, 0x0e, 0x4f, 0x12, 0x34);

// {A1B2C3D4-5E6F-4789-ABCD-112233445566}
DEFINE_GUID(GUID_ZoomCangjieProfile,
    0xa1b2c3d4, 0x5e6f, 0x4789, 0xab, 0xcd, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66);

#define ZOOM_CANGJIE_REG_KEY   L"Software\\ZoomCangjieTSF"
#define ZOOM_CANGJIE_SCALE_VAL L"CandidateScalePercent"