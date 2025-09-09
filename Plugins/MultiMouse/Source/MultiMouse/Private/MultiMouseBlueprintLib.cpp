#include "MultiMouseBlueprintLib.h"
#include "MultiMouseState.h"

FVector2D UMultiMouseBlueprintLib::GetMultiMousePosition(int32 Index)
{
    Index = GMM_ClampIndex(Index);
    return GMM_Pos[Index];
}

void UMultiMouseBlueprintLib::GetMultiMouseButtons(int32 Index, bool& bLeft, bool& bRight)
{
    Index = GMM_ClampIndex(Index);
    bLeft  = GMM_Left[Index];
    bRight = GMM_Right[Index];
}

void UMultiMouseBlueprintLib::SetMultiMousePosition(int32 Index, FVector2D NewPos)
{
    Index = GMM_ClampIndex(Index);
    GMM_Pos[Index] = NewPos;
}

int32 UMultiMouseBlueprintLib::GetDetectedMouseCount()
{
    // “検出”はパケットを受けてIndexが割当てられた台数
    // 簡易に、位置が一度でも更新されたかで判断してもOKだが、今回は 0/1 両方を常に候補とする
    // 実用上は 1台でも動くので 2 を返す仕様でも可。ここでは素直に判定。
    int32 Count = 0;
    if (GMM_Pos[0] != FVector2D::ZeroVector || GMM_Left[0] || GMM_Right[0]) Count++;
    if (GMM_Pos[1] != FVector2D::ZeroVector || GMM_Left[1] || GMM_Right[1]) Count++;
    return Count;
}
