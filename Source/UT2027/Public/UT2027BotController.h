#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "UT2027BotController.generated.h"
UCLASS()
class UT2027_API AUT2027BotController : public AAIController
{
    GENERATED_BODY()
public:
    AUT2027BotController();
protected:
    virtual void OnPossess(APawn* InPawn) override;
    void FindAndPursueTarget();
    void BotFire();
    FTimerHandle ThinkTimer;
    FTimerHandle FireTimer;
};
