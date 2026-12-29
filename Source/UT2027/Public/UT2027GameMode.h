#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UT2027GameMode.generated.h"
class AUT2027Character;
UCLASS()
class UT2027_API AUT2027GameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AUT2027GameMode();
    virtual void BeginPlay() override;
    void RespawnCharacter(AUT2027Character* CharacterToRespawn);
    UPROPERTY(EditDefaultsOnly, Category="Match")
    int32 BotCount = 5;
    UPROPERTY(EditDefaultsOnly, Category="Match")
    float MatchDuration = 600.0f;
    UPROPERTY(BlueprintReadOnly, Category="Match")
    float RemainingTime = 600.0f;
protected:
    void SpawnBots();
    void TickMatch();
    FTimerHandle MatchTimer;
};
