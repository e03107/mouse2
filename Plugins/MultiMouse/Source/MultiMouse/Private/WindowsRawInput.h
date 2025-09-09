#pragma once
#if MULTIMOUSE_PLATFORM_WINDOWS
#include "Windows/AllowWindowsPlatformTypes.h"
#include <windows.h>
#include "Windows/HideWindowsPlatformTypes.h"
#endif

struct FRawMousePacket
{
    void* Device = nullptr; // HANDLE
    float DeltaX = 0.f;
    float DeltaY = 0.f;
    unsigned short ButtonFlags = 0; // Åö í«â¡
    bool  LeftDown = false;
    bool  RightDown = false;
};

#if MULTIMOUSE_PLATFORM_WINDOWS
bool MM_RegisterForRawMouse(void* HWnd);
bool MM_ParseRawMouse(long LParam, FRawMousePacket& Out);
#endif
