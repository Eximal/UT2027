#include "UT2027BotController.h"
#include "UT2027Character.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AUT2027BotController::AUT2027BotController()
{
    bAttachToPawn = true;
}
void AUT2027BotController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    GetWorld()->GetTimerManager().SetTimer(ThinkTimer, this, &AUT2027BotController::FindAndPursueTarget, 0.8f, true, 0.2f);
    GetWorld()->GetTimerManager().SetTimer(FireTimer, this, &AUT2027BotController::BotFire, 0.35f, true, 1.0f);
}
void AUT2027BotController::FindAndPursueTarget()
{
    APawn* BestPawn = nullptr;
    float BestDist = TNumericLimits<float>::Max();
    TArray<AActor*> Found;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AUT2027Character::StaticClass(), Found);
    for (AActor* A : Found)
    {
        APawn* Candidate = Cast<APawn>(A);
        if (!Candidate || Candidate == GetPawn()) continue;
        const float D = FVector::DistSquared(Candidate->GetActorLocation(), GetPawn()->GetActorLocation());
        if (D < BestDist) { BestDist = D; BestPawn = Candidate; }
    }
    if (BestPawn) MoveToActor(BestPawn, 500.0f);
}
void AUT2027BotController::BotFire()
{
    if (AUT2027Character* C = Cast<AUT2027Character>(GetPawn()))
    {
        APawn* Target = nullptr;
        float BestDist = TNumericLimits<float>::Max();
        TArray<AActor*> Found;
        UGameplayStatics::GetAllActorsOfClass(GetWorld(), AUT2027Character::StaticClass(), Found);
        for (AActor* A : Found)
        {
            APawn* P = Cast<APawn>(A);
            if (!P || P == C) continue;
            const float D = FVector::DistSquared(P->GetActorLocation(), C->GetActorLocation());
            if (D < BestDist) { BestDist = D; Target = P; }
        }
        if (Target)
        {
            const FRotator Aim = (Target->GetActorLocation() - C->GetActorLocation()).Rotation();
            SetControlRotation(Aim);
            C->FireWeapon();
        }
    }
}
