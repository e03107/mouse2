#include "Modules/ModuleManager.h"
#include "IInputDeviceModule.h"
#include "MultiMouseInputDevice.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/CoreDelegates.h"

class FMultiMouseModule : public IInputDeviceModule
{
public:
    virtual void StartupModule() override
    {
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: StartupModule"));
        if (FSlateApplication::IsInitialized())
        {
            EnsureDeviceFromSlate();
        }
        else
        {
            InitHandle = FCoreDelegates::OnFEngineLoopInitComplete.AddRaw(
                this, &FMultiMouseModule::EnsureDeviceFromSlate);
        }

        // 終了直前に先に破棄（PIE停止やエンジン終了時の保険）
        PreExitHandle = FCoreDelegates::OnPreExit.AddRaw(
            this, &FMultiMouseModule::OnPreExit);
    }

    virtual void ShutdownModule() override
    {
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: ShutdownModule"));
        if (InitHandle.IsValid())
        {
            FCoreDelegates::OnFEngineLoopInitComplete.Remove(InitHandle);
            InitHandle.Reset();
        }
        if (PreExitHandle.IsValid())
        {
            FCoreDelegates::OnPreExit.Remove(PreExitHandle);
            PreExitHandle.Reset();
        }
        Device.Reset(); // ここで確実に解放
    }

    virtual TSharedPtr<IInputDevice> CreateInputDevice(
        const TSharedRef<FGenericApplicationMessageHandler>& InMessageHandler) override
    {
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: CreateInputDevice called"));
        if (!Device.IsValid())
        {
            Device = MakeShared<FMultiMouseInputDevice>(InMessageHandler);
            UE_LOG(LogTemp, Log, TEXT("MultiMouse: Device created via CreateInputDevice"));
        }
        return Device;
    }

private:
    void EnsureDeviceFromSlate()
    {
        if (!FSlateApplication::IsInitialized())
        {
            UE_LOG(LogTemp, Warning, TEXT("MultiMouse: Slate not initialized yet"));
            return;
        }
        auto PlatformApp = FSlateApplication::Get().GetPlatformApplication();
        if (!PlatformApp.IsValid())
        {
            UE_LOG(LogTemp, Warning, TEXT("MultiMouse: PlatformApplication invalid"));
            return;
        }
        if (!Device.IsValid())
        {
            auto Handler = PlatformApp->GetMessageHandler();
            Device = MakeShared<FMultiMouseInputDevice>(Handler);
            UE_LOG(LogTemp, Log, TEXT("MultiMouse: Device created via Startup fallback"));
        }
    }

    void OnPreExit()
    {
        // エンジン終了直前に手動で解放（メッセージハンドラ登録解除の順序を安定化）
        UE_LOG(LogTemp, Log, TEXT("MultiMouse: OnPreExit -> releasing device"));
        Device.Reset();
    }

    TSharedPtr<IInputDevice> Device;
    FDelegateHandle InitHandle;
    FDelegateHandle PreExitHandle;
};

IMPLEMENT_MODULE(FMultiMouseModule, MultiMouse)
