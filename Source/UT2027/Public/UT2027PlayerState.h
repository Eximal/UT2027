#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "UT2027PlayerState.generated.h"
UCLASS()
class UT2027_API AUT2027PlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    UPROPERTY(Replicated, BlueprintReadOnly, Category="UT2027")
    int32 Kills = 0;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="UT2027")
    int32 Deaths = 0;
    void AddKill();
    void AddDeath();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
