#include "UT2027HUD.h"
#include "UT2027Character.h"
#include "UT2027GameMode.h"
#include "UT2027PlayerState.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "GameFramework/PlayerController.h"

void AUT2027HUD::DrawHUD()
{
    Super::DrawHUD();
    APlayerController* PC = GetOwningPlayerController();
    AUT2027Character* C = PC ? Cast<AUT2027Character>(PC->GetPawn()) : nullptr;
    if (!Canvas || !C) return;
    const float CX = Canvas->SizeX * 0.5f, CY = Canvas->SizeY * 0.5f;
    DrawLine(CX-8, CY, CX+8, CY, FLinearColor::Cyan, 2.0f);
    DrawLine(CX, CY-8, CX, CY+8, FLinearColor::Cyan, 2.0f);
    const FString Stats = FString::Printf(TEXT("HEALTH  %.0f     AMMO  %d"), C->Health, C->Ammo);
    DrawText(Stats, FLinearColor::White, 35, Canvas->SizeY-65, nullptr, 1.4f, false);
    if (AUT2027GameMode* GM = GetWorld()->GetAuthGameMode<AUT2027GameMode>())
        DrawText(FString::Printf(TEXT("TIME  %02d:%02d"), FMath::FloorToInt(GM->RemainingTime/60), FMath::FloorToInt(FMath::Fmod(GM->RemainingTime,60))), FLinearColor::Cyan, 35, 30, nullptr, 1.4f, false);
    if (AUT2027PlayerState* PS = PC->GetPlayerState<AUT2027PlayerState>())
        DrawText(FString::Printf(TEXT("KILLS  %d   DEATHS  %d"), PS->Kills, PS->Deaths), FLinearColor::White, 35, 58, nullptr, 1.1f, false);
}
