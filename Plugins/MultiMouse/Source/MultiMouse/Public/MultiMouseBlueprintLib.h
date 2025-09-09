#pragma once
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MultiMouseBlueprintLib.generated.h"

UCLASS()
class MULTIMOUSE_API UMultiMouseBlueprintLib : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintPure, Category="MultiMouse")
    static FVector2D GetMultiMousePosition(int32 Index);

    UFUNCTION(BlueprintPure, Category="MultiMouse")
    static void GetMultiMouseButtons(int32 Index, bool& bLeft, bool& bRight);

    UFUNCTION(BlueprintCallable, Category="MultiMouse")
    static void SetMultiMousePosition(int32 Index, FVector2D NewPos);

    UFUNCTION(BlueprintPure, Category="MultiMouse")
    static int32 GetDetectedMouseCount();
};