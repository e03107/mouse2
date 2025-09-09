using UnrealBuildTool;
public class MultiMouse : ModuleRules
{
    public MultiMouse(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine",
            "InputCore", "ApplicationCore",
            "Slate", "SlateCore",            // ← 追加
            "InputDevice"              // ★ これを追加（必須）
        });

        PrivateDependencyModuleNames.AddRange(new[] { "Projects" });

        if (Target.Platform == UnrealTargetPlatform.Win64)
        {
            PublicDefinitions.Add("MULTIMOUSE_PLATFORM_WINDOWS=1");
        }
    }
}
