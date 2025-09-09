#include "WindowsRawInput.h"
#include "CoreMinimal.h"


#if MULTIMOUSE_PLATFORM_WINDOWS

static void LogLastError(const TCHAR* When)
{
    const DWORD Err = GetLastError();
    UE_LOG(LogTemp, Warning, TEXT("MultiMouse: %s failed. GetLastError=%lu"), When, Err);
}

bool MM_RegisterForRawMouse(void* HWnd)
{
    RAWINPUTDEVICE Rid{};
    Rid.usUsagePage = 0x01; // Generic Desktop Controls
    Rid.usUsage = 0x02; // Mouse
    Rid.dwFlags = RIDEV_INPUTSINK;   // フォーカス外でも受信
    Rid.hwndTarget = (HWND)HWnd;

    const BOOL ok = RegisterRawInputDevices(&Rid, 1, sizeof(Rid));
    if (!ok)
    {
        LogLastError(TEXT("RegisterRawInputDevices"));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: RegisterRawInputDevices OK (HWND=%p)"), HWnd);
    }
    return ok != 0;
}

bool MM_ParseRawMouse(long LParam, FRawMousePacket& Out)
{
    UINT Size = 0;
    if (GetRawInputData((HRAWINPUT)LParam, RID_INPUT, nullptr, &Size, sizeof(RAWINPUTHEADER)) == (UINT)-1)
    {
        LogLastError(TEXT("GetRawInputData(size)"));
        return false;
    }

    TArray<uint8> Buf; Buf.SetNumUninitialized(Size);
    if (GetRawInputData((HRAWINPUT)LParam, RID_INPUT, Buf.GetData(), &Size, sizeof(RAWINPUTHEADER)) == (UINT)-1)
    {
        LogLastError(TEXT("GetRawInputData(data)"));
        return false;
    }

    RAWINPUT* RI = reinterpret_cast<RAWINPUT*>(Buf.GetData());
    if (RI->header.dwType != RIM_TYPEMOUSE) return false;

    Out.Device = RI->header.hDevice;
    Out.DeltaX = (float)RI->data.mouse.lLastX;
    Out.DeltaY = (float)RI->data.mouse.lLastY;
    Out.ButtonFlags = RI->data.mouse.usButtonFlags;  // ★ Down/Upはここでは保持しない

    return true;
}
#endif
