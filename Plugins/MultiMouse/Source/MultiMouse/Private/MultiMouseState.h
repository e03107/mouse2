#pragma once
#include "CoreMinimal.h"

extern FVector2D GMM_Pos[2];
extern bool      GMM_Left[2];
extern bool      GMM_Right[2];

inline int32 GMM_ClampIndex(int32 Index) { return FMath::Clamp(Index, 0, 1); }
