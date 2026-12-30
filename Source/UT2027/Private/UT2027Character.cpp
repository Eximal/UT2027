#include "UT2027Character.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"
#include "UT2027PlayerState.h"
#include "UT2027GameMode.h"

AUT2027Character::AUT2027Character()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    SetReplicateMovement(true);

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0, 0, 64));
    FirstPersonCamera->bUsePawnControlRotation = true;

    GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
    GetCharacterMovement()->JumpZVelocity = 650.0f;
    GetCharacterMovement()->AirControl = 0.35f;
    AutoPossessAI = EAutoPossessAI::Disabled;
}

void AUT2027Character::BeginPlay()
{
    Super::BeginPlay();
    if (IsLocallyControlled() && FirstPersonCamera)
    {
        FirstPersonCamera->SetActive(true);
    }
}

void AUT2027Character::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
}

void AUT2027Character::SetupPlayerInputComponent(UInputComponent* IC)
{
    Super::SetupPlayerInputComponent(IC);
    check(IC);

    IC->BindAxis("MoveForward", this, &AUT2027Character::MoveForward);
    IC->BindAxis("MoveRight", this, &AUT2027Character::MoveRight);
    IC->BindAxis("Turn", this, &AUT2027Character::Turn);
    IC->BindAxis("LookUp", this, &AUT2027Character::LookUp);
    IC->BindAction("Jump", IE_Pressed, this, &AUT2027Character::JumpPressed);
    IC->BindAction("Jump", IE_Released, this, &AUT2027Character::JumpReleased);
    IC->BindAction("Fire", IE_Pressed, this, &AUT2027Character::FireWeapon);
    IC->BindAction("Reload", IE_Pressed, this, &AUT2027Character::Reload);
    IC->BindAction("Sprint", IE_Pressed, this, &AUT2027Character::StartSprint);
    IC->BindAction("Sprint", IE_Released, this, &AUT2027Character::StopSprint);
}

void AUT2027Character::MoveForward(float V)
{
    if (Controller && FMath::Abs(V) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::X), V);
    }
}

void AUT2027Character::MoveRight(float V)
{
    if (Controller && FMath::Abs(V) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::Y), V);
    }
}

void AUT2027Character::Turn(float V) { AddControllerYawInput(V); }
void AUT2027Character::LookUp(float V) { AddControllerPitchInput(V); }
void AUT2027Character::StartSprint() { GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void AUT2027Character::StopSprint() { GetCharacterMovement()->MaxWalkSpeed = NormalSpeed; }
void AUT2027Character::JumpPressed() { Jump(); }
void AUT2027Character::JumpReleased() { StopJumping(); }

void AUT2027Character::FireWeapon()
{
    if (!HasAuthority())
    {
        ServerFireWeapon();
        return;
    }

    if (!bCanFire || Ammo <= 0 || !FirstPersonCamera || Health <= 0.0f)
    {
        return;
    }

    bCanFire = false;
    GetWorldTimerManager().SetTimer(
        FireCooldown,
        [this]() { bCanFire = true; },
        FireInterval,
        false
    );

    --Ammo;

    const FVector Start = FirstPersonCamera->GetComponentLocation();
    const FVector End = Start + FirstPersonCamera->GetForwardVector() * FireRange;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(UT2027Weapon), true, this);

    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AUT2027Character* Target = Cast<AUT2027Character>(Hit.GetActor()))
        {
            Target->ReceiveArenaDamage(WeaponDamage, Controller);
        }
        MulticastFireFX(Hit.ImpactPoint);
    }
    else
    {
        MulticastFireFX(End);
    }
}

void AUT2027Character::ServerFireWeapon_Implementation()
{
    FireWeapon();
}

void AUT2027Character::MulticastFireFX_Implementation(FVector_NetQuantize TraceEnd)
{
    if (GetNetMode() != NM_DedicatedServer && FirstPersonCamera)
    {
        DrawDebugLine(
            GetWorld(),
            FirstPersonCamera->GetComponentLocation(),
            TraceEnd,
            FColor::Cyan,
            false,
            0.12f,
            0,
            1.5f
        );
    }
}

void AUT2027Character::Reload()
{
    if (!HasAuthority())
    {
        ServerReload();
        return;
    }

    if (Health <= 0.0f || Ammo >= MagazineSize)
    {
        return;
    }

    Ammo = MagazineSize;
}

void AUT2027Character::ServerReload_Implementation()
{
    Reload();
}

void AUT2027Character::AddAmmo(int32 Amount)
{
    if (HasAuthority())
    {
        Ammo = FMath::Clamp(Ammo + Amount, 0, MagazineSize);
    }
}

void AUT2027Character::ReceiveArenaDamage(float Damage, AController* Killer)
{
    if (!HasAuthority() || Health <= 0.0f || Damage <= 0.0f)
    {
        return;
    }

    Health = FMath::Max(0.0f, Health - Damage);
    if (Health <= 0.0f)
    {
        Die(Killer);
    }
}

void AUT2027Character::Die(AController* Killer)
{
    if (AUT2027PlayerState* VictimPS = GetPlayerState<AUT2027PlayerState>())
    {
        VictimPS->AddDeath();
    }

    if (Killer && Killer != Controller)
    {
        if (AUT2027PlayerState* KillerPS = Killer->GetPlayerState<AUT2027PlayerState>())
        {
            KillerPS->AddKill();
        }
    }

    SetActorEnableCollision(false);
    GetMesh()->SetVisibility(false, true);

    GetWorldTimerManager().SetTimerForNextTick([this]()
    {
        if (AUT2027GameMode* GM = GetWorld()->GetAuthGameMode<AUT2027GameMode>())
        {
            GM->RespawnCharacter(this);
        }
    });
}

void AUT2027Character::RespawnAt(const FVector& Location, const FRotator& Rotation)
{
    SetActorLocation(Location);
    SetActorRotation(Rotation);
    Health = 100.0f;
    Ammo = MagazineSize;
    SetActorEnableCollision(true);
    GetMesh()->SetVisibility(true, true);
}

void AUT2027Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AUT2027Character, Health);
    DOREPLIFETIME(AUT2027Character, Ammo);
}
