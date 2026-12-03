#include "IFPlayableCharacter.h"
#include "IFElementalResource.h"
#include "IFTrainingEnemy.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AIFPlayableCharacter::AIFPlayableCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->InitCapsuleSize(38.0f, 92.0f);
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 620.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 430.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 1700.0f;
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 480.0f;
	CameraBoom->SetRelativeRotation(FRotator(-18.0f, 0.0f, 0.0f));
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 10.0f;
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	UStaticMeshComponent* Torso = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GrayboxTorso"));
	Torso->SetupAttachment(RootComponent);
	Torso->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeMesh.Succeeded()) Torso->SetStaticMesh(CubeMesh.Object);
	Torso->SetRelativeLocation(FVector(0, 0, -4));
	Torso->SetRelativeScale3D(FVector(0.52f, 0.38f, 0.82f));
	UStaticMeshComponent* Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GrayboxHead"));
	Head->SetupAttachment(RootComponent);
	Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (SphereMesh.Succeeded()) Head->SetStaticMesh(SphereMesh.Object);
	Head->SetRelativeLocation(FVector(0, 0, 63));
	Head->SetRelativeScale3D(FVector(0.37f));
}

void AIFPlayableCharacter::BeginPlay() { Super::BeginPlay(); }

void AIFPlayableCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Controller && LockedTarget.IsValid())
	{
		const FVector ToTarget = LockedTarget->GetActorLocation() - GetActorLocation();
		FRotator Desired = ToTarget.Rotation();
		Desired.Pitch = Controller->GetControlRotation().Pitch;
		Controller->SetControlRotation(FMath::RInterpTo(Controller->GetControlRotation(), Desired, DeltaSeconds, 5.5f));
	}
	else if (LockedTarget.IsStale())
	{
		LockedTarget.Reset();
	}
}

void AIFPlayableCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AIFPlayableCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AIFPlayableCharacter::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AIFPlayableCharacter::Turn);
	PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AIFPlayableCharacter::LookUp);
	PlayerInputComponent->BindAction(TEXT("LightAttack"), IE_Pressed, this, &AIFPlayableCharacter::LightAttack);
	PlayerInputComponent->BindAction(TEXT("HeavyAttack"), IE_Pressed, this, &AIFPlayableCharacter::HeavyAttack);
	PlayerInputComponent->BindAction(TEXT("Dodge"), IE_Pressed, this, &AIFPlayableCharacter::Dodge);
	PlayerInputComponent->BindAction(TEXT("LockOn"), IE_Pressed, this, &AIFPlayableCharacter::ToggleLockOn);
	PlayerInputComponent->BindAction(TEXT("Cast"), IE_Pressed, this, &AIFPlayableCharacter::CastResource);
	PlayerInputComponent->BindAction(TEXT("Consume"), IE_Pressed, this, &AIFPlayableCharacter::ConsumeResource);
	PlayerInputComponent->BindAction(TEXT("Cultivate"), IE_Pressed, this, &AIFPlayableCharacter::CultivateResource);
}

void AIFPlayableCharacter::MoveForward(float Value)
{
	if (Controller && Value != 0.0f)
	{
		const FRotator Yaw(0, Controller->GetControlRotation().Yaw, 0);
		AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Value);
	}
}

void AIFPlayableCharacter::MoveRight(float Value)
{
	if (Controller && Value != 0.0f)
	{
		const FRotator Yaw(0, Controller->GetControlRotation().Yaw, 0);
		AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Value);
	}
}

void AIFPlayableCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AIFPlayableCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void AIFPlayableCharacter::LightAttack()
{
	if (AttackCooldown > 0.0f) return;
	AttackCooldown = 0.28f;
	TArray<FOverlapResult> Hits;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(IFLightAttack), false, this);
	GetWorld()->OverlapMultiByChannel(Hits, GetActorLocation() + GetActorForwardVector() * 120.0f,
		FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(155.0f), Params);
	for (const FOverlapResult& Hit : Hits)
	{
		if (AIFTrainingEnemy* Enemy = Cast<AIFTrainingEnemy>(Hit.GetActor())) Enemy->ReceivePrototypeHit(18.0f);
	}
}

void AIFPlayableCharacter::HeavyAttack()
{
	if (AttackCooldown > 0.0f) return;
	AttackCooldown = 0.72f;
	TArray<FOverlapResult> Hits;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(IFHeavyAttack), false, this);
	GetWorld()->OverlapMultiByChannel(Hits, GetActorLocation() + GetActorForwardVector() * 135.0f,
		FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(190.0f), Params);
	for (const FOverlapResult& Hit : Hits)
	{
		if (AIFTrainingEnemy* Enemy = Cast<AIFTrainingEnemy>(Hit.GetActor())) Enemy->ReceivePrototypeHit(34.0f);
	}
}

void AIFPlayableCharacter::Dodge()
{
	if (DodgeCooldown > 0.0f) return;
	DodgeCooldown = 0.85f;
	LaunchCharacter(GetActorForwardVector() * 720.0f + FVector(0, 0, 65.0f), true, true);
}

void AIFPlayableCharacter::ToggleLockOn()
{
	if (LockedTarget.IsValid()) { LockedTarget.Reset(); return; }
	TArray<AActor*> Enemies;
	UGameplayStatics::GetAllActorsOfClass(this, AIFTrainingEnemy::StaticClass(), Enemies);
	float BestDistance = 1500.0f;
	for (AActor* Actor : Enemies)
	{
		const float Distance = FVector::DistSquared(GetActorLocation(), Actor->GetActorLocation());
		if (Distance < BestDistance * BestDistance) { BestDistance = FMath::Sqrt(Distance); LockedTarget = Cast<AIFTrainingEnemy>(Actor); }
	}
}

AIFElementalResource* AIFPlayableCharacter::FindNearbyResource() const
{
	TArray<AActor*> Resources;
	UGameplayStatics::GetAllActorsOfClass(this, AIFElementalResource::StaticClass(), Resources);
	AIFElementalResource* Closest = nullptr;
	float BestDistance = FMath::Square(330.0f);
	for (AActor* Actor : Resources)
	{
		const float Distance = FVector::DistSquared(GetActorLocation(), Actor->GetActorLocation());
		if (Distance < BestDistance) { BestDistance = Distance; Closest = Cast<AIFElementalResource>(Actor); }
	}
	return Closest;
}

void AIFPlayableCharacter::CastResource()
{
	if (AIFElementalResource* Resource = FindNearbyResource()) Resource->Launch(GetActorForwardVector() + FVector(0, 0, 0.22f), 1250.0f, this);
}

void AIFPlayableCharacter::ConsumeResource()
{
	if (AIFElementalResource* Resource = FindNearbyResource())
	{
		Health = FMath::Min(100.0f, Health + 26.0f);
		Resource->Destroy();
	}
}

void AIFPlayableCharacter::CultivateResource()
{
	if (AIFElementalResource* Resource = FindNearbyResource())
	{
		++CultivatedResources;
		Resource->Destroy();
	}
}

void AIFPlayableCharacter::ReceivePrototypeHit(float Damage)
{
	Health = FMath::Max(0.0f, Health - Damage);
	if (Health <= 0.0f) { Health = 100.0f; SetActorLocation(FVector(0, 0, 110)); }
}

void AIFPlayableCharacter::ApplyPrototypeHealing(float Amount)
{
	Health = FMath::Clamp(Health + FMath::Max(0.0f, Amount), 0.0f, 100.0f);
}
