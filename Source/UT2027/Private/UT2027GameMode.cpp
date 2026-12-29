#include "UT2027GameMode.h"
#include "UT2027Character.h"
#include "UT2027PlayerState.h"
#include "UT2027BotController.h"
#include "UT2027HUD.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AUT2027GameMode::AUT2027GameMode()
{
    DefaultPawnClass = AUT2027Character::StaticClass();
    PlayerStateClass = AUT2027PlayerState::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
    HUDClass = AUT2027HUD::StaticClass();
    bUseSeamlessTravel = true;
}
void AUT2027GameMode::BeginPlay()
{
    Super::BeginPlay();
    RemainingTime = MatchDuration;
    SpawnBots();
    GetWorldTimerManager().SetTimer(MatchTimer, this, &AUT2027GameMode::TickMatch, 1.0f, true);
}
void AUT2027GameMode::SpawnBots()
{
    if (!HasAuthority()) return;
    TArray<AActor*> Starts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), Starts);
    for (int32 i = 0; i < BotCount && Starts.Num() > 0; ++i)
    {
        APlayerStart* Start = Cast<APlayerStart>(Starts[i % Starts.Num()]);
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        AUT2027Character* Bot = GetWorld()->SpawnActor<AUT2027Character>(DefaultPawnClass, Start->GetActorTransform(), Params);
        if (Bot)
        {
            Bot->AIControllerClass = AUT2027BotController::StaticClass();
            Bot->SpawnDefaultController();
        }
    }
}
void AUT2027GameMode::TickMatch()
{
    RemainingTime = FMath::Max(0.0f, RemainingTime - 1.0f);
    if (RemainingTime <= 0.0f)
    {
        GetWorldTimerManager().ClearTimer(MatchTimer);
        UE_LOG(LogTemp, Warning, TEXT("UT2027 match ended."));
    }
}
void AUT2027GameMode::RespawnCharacter(AUT2027Character* C)
{
    if (!C) return;
    TArray<AActor*> Starts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), Starts);
    const FTransform T = Starts.Num() ? Starts[FMath::RandRange(0, Starts.Num()-1)]->GetActorTransform() : FTransform(FVector(0,0,200));
    C->RespawnAt(T.GetLocation(), T.Rotator());
}
