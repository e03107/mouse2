#pragma once
#include "CoreMinimal.h"
#include "IInputDevice.h"

#if PLATFORM_WINDOWS
#include "Windows/WindowsApplication.h"
#endif

#include "WindowsRawInput.h"
#include "MultiMouseState.h"

class FMultiMouseInputDevice : public IInputDevice
#if PLATFORM_WINDOWS
                             , public IWindowsMessageHandler
#endif
{
public:
    FMultiMouseInputDevice(const TSharedRef<FGenericApplicationMessageHandler>& InHandler);
    virtual ~FMultiMouseInputDevice();

    // ==== IInputDevice 必須関数 ====
    virtual void Tick(float DeltaTime) override;
    virtual void SendControllerEvents() override {}
    virtual void SetMessageHandler(const TSharedRef<FGenericApplicationMessageHandler>& InHandler) override { MessageHandler = InHandler; }
    virtual bool Exec(UWorld* InWorld, const TCHAR* Cmd, FOutputDevice& Ar) override { return false; }
    virtual void SetChannelValue(int32 ControllerId, FForceFeedbackChannelType ChannelType, float Value) override {}
    virtual void SetChannelValues(int32 ControllerId, const FForceFeedbackValues& Values) override {}

#if PLATFORM_WINDOWS
    // Windows メッセージ処理
    virtual bool ProcessMessage(HWND HWnd, uint32 Msg, WPARAM WParam, LPARAM LParam, int32& OutResult) override;
#endif

private:
    TSharedRef<FGenericApplicationMessageHandler> MessageHandler;
    TMap<void*, int32> DeviceToIndex; // HANDLE -> 0/1

    // ★ 押下保持
    bool LeftHeld[2] = { false, false };
    bool RightHeld[2] = { false, false };

    int32 FindOrAssignIndex(void* Device);
    void  ApplyPacket(int32 Index, const FRawMousePacket& P);
    void  TryRegister(HWND HWnd);
    bool  bRegistered = false;
};
