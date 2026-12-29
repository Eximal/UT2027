#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "UT2027HUD.generated.h"
UCLASS()
class UT2027_API AUT2027HUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
