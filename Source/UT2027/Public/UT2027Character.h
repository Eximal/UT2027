#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UT2027Character.generated.h"

class UCameraComponent;

UCLASS()
class UT2027_API AUT2027Character : public ACharacter
{
    GENERATED_BODY()
public:
    AUT2027Character();
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category="Combat")
    void FireWeapon();

    UFUNCTION(BlueprintCallable, Category="Combat")
    void ReceiveArenaDamage(float Damage, AController* InstigatorController);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
    float WeaponDamage = 34.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat")
    float FireRange = 12000.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat")
    float Health = 100.0f;

    UPROPERTY(Replicated, BlueprintReadOnly, Category="Combat")
    int32 Ammo = 30;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    int32 MagazineSize = 30;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float SprintSpeed = 900.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float NormalSpeed = 600.0f;

    void AddAmmo(int32 Amount);
    void RespawnAt(const FVector& Location, const FRotator& Rotation);

protected:
    virtual void BeginPlay() override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void Reload();
    void JumpPressed();
    void JumpReleased();
    void Die(AController* Killer);

    UFUNCTION(Server, Reliable)
    void ServerFireWeapon();

    UFUNCTION(Server, Reliable)
    void ServerReload();

    UFUNCTION(NetMulticast, Unreliable)
    void MulticastFireFX(FVector_NetQuantize TraceEnd);

    FTimerHandle FireCooldown;
    bool bCanFire = true;
    float FireInterval = 0.13f;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
