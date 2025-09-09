#include "MultiMouseInputDevice.h"
#include "Framework/Application/SlateApplication.h"

FMultiMouseInputDevice::FMultiMouseInputDevice(const TSharedRef<FGenericApplicationMessageHandler>& InHandler)
    : MessageHandler(InHandler)
{
#if PLATFORM_WINDOWS
    if (auto* App = static_cast<FWindowsApplication*>(FSlateApplication::Get().GetPlatformApplication().Get()))
    {
        App->AddMessageHandler(*this);
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: MessageHandler added"));
    }
#endif
}

FMultiMouseInputDevice::~FMultiMouseInputDevice()
{
#if PLATFORM_WINDOWS
    if (FSlateApplication::IsInitialized())
    {
        if (auto* App = static_cast<FWindowsApplication*>(
            FSlateApplication::Get().GetPlatformApplication().Get()))
        {
            App->RemoveMessageHandler(*this);
        }
    }
#endif
}

int32 FMultiMouseInputDevice::FindOrAssignIndex(void* Device)
{
    if (int32* Found = DeviceToIndex.Find(Device)) return *Found;
    const int32 NewIdx = FMath::Min(DeviceToIndex.Num(), 1); // 0/1 にクランプ
    DeviceToIndex.Add(Device, NewIdx);
    return NewIdx;
}

void FMultiMouseInputDevice::ApplyPacket(int32 Index, const FRawMousePacket& P)
{
    Index = GMM_ClampIndex(Index);

    // 位置積算
    GMM_Pos[Index].X += P.DeltaX;
    GMM_Pos[Index].Y += P.DeltaY;

    // 押下保持（RawInput の ButtonFlags から更新）
    const unsigned short F = P.ButtonFlags;
    if (F & RI_MOUSE_LEFT_BUTTON_DOWN)  LeftHeld[Index] = true;
    if (F & RI_MOUSE_LEFT_BUTTON_UP)    LeftHeld[Index] = false;
    if (F & RI_MOUSE_RIGHT_BUTTON_DOWN) RightHeld[Index] = true;
    if (F & RI_MOUSE_RIGHT_BUTTON_UP)   RightHeld[Index] = false;

    // Blueprint用の現在値
    GMM_Left[Index] = LeftHeld[Index];
    GMM_Right[Index] = RightHeld[Index];

    // デバッグ（必要なら）
    // UE_LOG(LogTemp, Log, TEXT("Mouse%d d=(%.0f,%.0f) L=%d R=%d Pos=(%.0f,%.0f)"),
    //     Index, P.DeltaX, P.DeltaY, (int)GMM_Left[Index], (int)GMM_Right[Index], GMM_Pos[Index].X, GMM_Pos[Index].Y);
}

void FMultiMouseInputDevice::Tick(float)
{
#if PLATFORM_WINDOWS
    if (!FSlateApplication::IsInitialized())
    {
        return; // 終了中は何もしない
    }
    if (!bRegistered)
    {
        if (TSharedPtr<SWindow> Win = FSlateApplication::Get().GetActiveTopLevelWindow())
        {
            if (void* HWnd = Win->GetNativeWindow()->GetOSWindowHandle())
            {
                UE_LOG(LogTemp, Log, TEXT("MultiMouse: TryRegister in Tick (HWND=%p)"), HWnd);
                TryRegister((HWND)HWnd);
            }
        }
    }
#endif
}

void FMultiMouseInputDevice::TryRegister(HWND HWnd)
{
#if MULTIMOUSE_PLATFORM_WINDOWS
    if (!bRegistered && HWnd)
    {
        bRegistered = MM_RegisterForRawMouse(HWnd);
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: bRegistered=%d"), bRegistered ? 1 : 0);
    }
#endif
}

bool FMultiMouseInputDevice::ProcessMessage(HWND HWnd, uint32 Msg, WPARAM, LPARAM LParam, int32& OutResult)
{
#if PLATFORM_WINDOWS
    // 何かしらメッセージが来た時点でも再チャレンジ
    if (!bRegistered && HWnd)
    {
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: TryRegister in ProcessMessage (Msg=0x%X, HWND=%p)"), Msg, HWnd);
        TryRegister(HWnd);
    }

    if (Msg == WM_INPUT)
    {
        FRawMousePacket P{};
        if (MM_ParseRawMouse((long)LParam, P))
        {
            const int32 Idx = FindOrAssignIndex(P.Device);
            ApplyPacket(Idx, P);
            OutResult = 0;
            return true;
        }
    }
#endif
    return false;
}
