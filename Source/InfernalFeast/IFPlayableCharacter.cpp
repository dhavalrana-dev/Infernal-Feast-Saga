#include "IFPlayableCharacter.h"
#include "IFElementalResource.h"
#include "IFTrainingEnemy.h"
#include "IFMobileHUD.h"
#include "IFGrayboxMaterial.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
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
	if (UMaterialInterface* GrayboxMaterial = IFGraybox::FindColorMaterial())
	{
		Torso->SetMaterial(0, GrayboxMaterial);
		Head->SetMaterial(0, GrayboxMaterial);
	}
}

void AIFPlayableCharacter::BeginPlay()
{
	Super::BeginPlay();
	RespawnTransform = GetActorTransform();
	// Living jade from the art bible, brightened slightly so the guardian reads against the floor.
	TArray<UStaticMeshComponent*> BodyParts;
	GetComponents<UStaticMeshComponent>(BodyParts);
	for (UStaticMeshComponent* Part : BodyParts)
	{
		if (UMaterialInstanceDynamic* PartMaterial = Part->CreateAndSetMaterialInstanceDynamic(0))
		{
			PartMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.10f, 0.45f, 0.32f));
			PartMaterial->SetScalarParameterValue(TEXT("EmissiveStrength"), 0.45f);
		}
	}
	EnsureMobileHUD();
}

void AIFPlayableCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	EnsureMobileHUD();
}

void AIFPlayableCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (PrototypeMappingContext && EnhancedInputSubsystem.IsValid())
	{
		EnhancedInputSubsystem->RemoveMappingContext(PrototypeMappingContext);
	}
	if (MobileHUD) MobileHUD->RemoveFromParent();
	Super::EndPlay(EndPlayReason);
}

void AIFPlayableCharacter::EnsureMobileHUD()
{
	if (MobileHUD) return;
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !IsLocallyControlled()) return;
	MobileHUD = CreateWidget<UIFMobileHUD>(PC, UIFMobileHUD::StaticClass());
	if (MobileHUD)
	{
		MobileHUD->AddToViewport(100);
		FInputModeGameAndUI InputMode;
		InputMode.SetWidgetToFocus(MobileHUD->TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
		PC->bEnableTouchEvents = true;
		PC->bEnableClickEvents = true;
		PC->bShowMouseCursor = false;
		UE_LOG(LogTemp, Display, TEXT("InfernalFeast: mobile input configured for GameAndUI with touch and click enabled"));
		UE_LOG(LogTemp, Display, TEXT("InfernalFeast: native mobile HUD added for %s"), *GetNameSafe(this));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("InfernalFeast: failed to create native mobile HUD for %s"), *GetNameSafe(this));
	}
}

void AIFPlayableCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AttackCooldown = FMath::Max(0.0f, AttackCooldown - DeltaSeconds);
	DodgeCooldown = FMath::Max(0.0f, DodgeCooldown - DeltaSeconds);
	ReactionFeedbackRemaining = FMath::Max(0.0f, ReactionFeedbackRemaining - DeltaSeconds);
	if (bIsPrototypeDefeated)
	{
		RespawnRemaining = FMath::Max(0.0f, RespawnRemaining - DeltaSeconds);
		if (RespawnRemaining <= 0.0f)
		{
			SetActorTransform(RespawnTransform, false, nullptr, ETeleportType::TeleportPhysics);
			Health = 100.0f;
			GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
			GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			if (Controller) Controller->SetControlRotation(RespawnTransform.Rotator());
			bIsPrototypeDefeated = false;
			UE_LOG(LogTemp, Display, TEXT("InfernalFeast: player respawned at graybox start"));
		}
		return;
	}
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
	EnsureMobileHUD();
	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput) return;

	PrototypeMappingContext = NewObject<UInputMappingContext>(this, TEXT("IFPrototypeMappingContext"));
	auto MakeAction = [this](const TCHAR* Name, EInputActionValueType ValueType)
	{
		UInputAction* Action = NewObject<UInputAction>(this, Name);
		Action->ValueType = ValueType;
		PrototypeInputActions.Add(Action);
		return Action;
	};

	UInputAction* MoveForwardAction = MakeAction(TEXT("IA_MoveForward"), EInputActionValueType::Axis1D);
	UInputAction* MoveRightAction = MakeAction(TEXT("IA_MoveRight"), EInputActionValueType::Axis1D);
	UInputAction* TurnAction = MakeAction(TEXT("IA_Turn"), EInputActionValueType::Axis1D);
	UInputAction* LookUpAction = MakeAction(TEXT("IA_LookUp"), EInputActionValueType::Axis1D);
	UInputAction* LightAttackAction = MakeAction(TEXT("IA_LightAttack"), EInputActionValueType::Boolean);
	UInputAction* HeavyAttackAction = MakeAction(TEXT("IA_HeavyAttack"), EInputActionValueType::Boolean);
	UInputAction* DodgeAction = MakeAction(TEXT("IA_Dodge"), EInputActionValueType::Boolean);
	UInputAction* SprintAction = MakeAction(TEXT("IA_Sprint"), EInputActionValueType::Boolean);
	UInputAction* LockOnAction = MakeAction(TEXT("IA_LockOn"), EInputActionValueType::Boolean);
	UInputAction* CastAction = MakeAction(TEXT("IA_Cast"), EInputActionValueType::Boolean);
	UInputAction* ConsumeAction = MakeAction(TEXT("IA_Consume"), EInputActionValueType::Boolean);
	UInputAction* CultivateAction = MakeAction(TEXT("IA_Cultivate"), EInputActionValueType::Boolean);

	PrototypeMappingContext->MapKey(MoveForwardAction, EKeys::W);
	FEnhancedActionKeyMapping& MoveBack = PrototypeMappingContext->MapKey(MoveForwardAction, EKeys::S);
	MoveBack.Modifiers.Add(NewObject<UInputModifierNegate>(PrototypeMappingContext));
	PrototypeMappingContext->MapKey(MoveForwardAction, EKeys::Gamepad_LeftStick_Up);
	FEnhancedActionKeyMapping& MoveBackPad = PrototypeMappingContext->MapKey(MoveForwardAction, EKeys::Gamepad_LeftStick_Down);
	MoveBackPad.Modifiers.Add(NewObject<UInputModifierNegate>(PrototypeMappingContext));
	PrototypeMappingContext->MapKey(MoveRightAction, EKeys::D);
	FEnhancedActionKeyMapping& MoveLeft = PrototypeMappingContext->MapKey(MoveRightAction, EKeys::A);
	MoveLeft.Modifiers.Add(NewObject<UInputModifierNegate>(PrototypeMappingContext));
	PrototypeMappingContext->MapKey(MoveRightAction, EKeys::Gamepad_LeftStick_Right);
	FEnhancedActionKeyMapping& MoveLeftPad = PrototypeMappingContext->MapKey(MoveRightAction, EKeys::Gamepad_LeftStick_Left);
	MoveLeftPad.Modifiers.Add(NewObject<UInputModifierNegate>(PrototypeMappingContext));
	PrototypeMappingContext->MapKey(TurnAction, EKeys::MouseX);
	PrototypeMappingContext->MapKey(TurnAction, EKeys::Gamepad_RightStick_Right);
	FEnhancedActionKeyMapping& TurnLeftPad = PrototypeMappingContext->MapKey(TurnAction, EKeys::Gamepad_RightStick_Left);
	TurnLeftPad.Modifiers.Add(NewObject<UInputModifierNegate>(PrototypeMappingContext));
	FEnhancedActionKeyMapping& MouseLook = PrototypeMappingContext->MapKey(LookUpAction, EKeys::MouseY);
	MouseLook.Modifiers.Add(NewObject<UInputModifierNegate>(PrototypeMappingContext));
	PrototypeMappingContext->MapKey(LookUpAction, EKeys::Gamepad_RightStick_Up);
	FEnhancedActionKeyMapping& LookDownPad = PrototypeMappingContext->MapKey(LookUpAction, EKeys::Gamepad_RightStick_Down);
	LookDownPad.Modifiers.Add(NewObject<UInputModifierNegate>(PrototypeMappingContext));

	PrototypeMappingContext->MapKey(LightAttackAction, EKeys::LeftMouseButton);
	PrototypeMappingContext->MapKey(LightAttackAction, EKeys::Gamepad_FaceButton_Bottom);
	PrototypeMappingContext->MapKey(HeavyAttackAction, EKeys::Q);
	PrototypeMappingContext->MapKey(HeavyAttackAction, EKeys::Gamepad_FaceButton_Right);
	PrototypeMappingContext->MapKey(DodgeAction, EKeys::SpaceBar);
	PrototypeMappingContext->MapKey(DodgeAction, EKeys::Gamepad_FaceButton_Left);
	PrototypeMappingContext->MapKey(SprintAction, EKeys::LeftShift);
	PrototypeMappingContext->MapKey(SprintAction, EKeys::Gamepad_LeftShoulder);
	PrototypeMappingContext->MapKey(LockOnAction, EKeys::Tab);
	PrototypeMappingContext->MapKey(LockOnAction, EKeys::Gamepad_RightThumbstick);
	PrototypeMappingContext->MapKey(CastAction, EKeys::E);
	PrototypeMappingContext->MapKey(CastAction, EKeys::Gamepad_FaceButton_Top);
	PrototypeMappingContext->MapKey(ConsumeAction, EKeys::F);
	PrototypeMappingContext->MapKey(ConsumeAction, EKeys::Gamepad_RightShoulder);
	PrototypeMappingContext->MapKey(CultivateAction, EKeys::C);
	PrototypeMappingContext->MapKey(CultivateAction, EKeys::Gamepad_DPad_Up);

	EnhancedInput->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &AIFPlayableCharacter::MoveForward);
	EnhancedInput->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &AIFPlayableCharacter::MoveRight);
	EnhancedInput->BindAction(TurnAction, ETriggerEvent::Triggered, this, &AIFPlayableCharacter::Turn);
	EnhancedInput->BindAction(LookUpAction, ETriggerEvent::Triggered, this, &AIFPlayableCharacter::LookUp);
	EnhancedInput->BindAction(LightAttackAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::LightAttack);
	EnhancedInput->BindAction(HeavyAttackAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::HeavyAttack);
	EnhancedInput->BindAction(DodgeAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::Dodge);
	EnhancedInput->BindAction(SprintAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::StartSprint);
	EnhancedInput->BindAction(SprintAction, ETriggerEvent::Completed, this, &AIFPlayableCharacter::StopSprint);
	EnhancedInput->BindAction(SprintAction, ETriggerEvent::Canceled, this, &AIFPlayableCharacter::StopSprint);
	EnhancedInput->BindAction(LockOnAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::ToggleLockOn);
	EnhancedInput->BindAction(CastAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::CastResource);
	EnhancedInput->BindAction(ConsumeAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::ConsumeResource);
	EnhancedInput->BindAction(CultivateAction, ETriggerEvent::Started, this, &AIFPlayableCharacter::CultivateResource);

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				EnhancedInputSubsystem = Subsystem;
				Subsystem->AddMappingContext(PrototypeMappingContext, 0);
			}
		}
	}
}

void AIFPlayableCharacter::MoveForward(const FInputActionValue& ActionValue)
{
	if (bIsPrototypeDefeated) return;
	const float Value = ActionValue.Get<float>();
	if (Controller && Value != 0.0f)
	{
		const FRotator Yaw(0, Controller->GetControlRotation().Yaw, 0);
		AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Value);
	}
}

void AIFPlayableCharacter::MoveRight(const FInputActionValue& ActionValue)
{
	if (bIsPrototypeDefeated) return;
	const float Value = ActionValue.Get<float>();
	if (Controller && Value != 0.0f)
	{
		const FRotator Yaw(0, Controller->GetControlRotation().Yaw, 0);
		AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Value);
	}
}

void AIFPlayableCharacter::Turn(const FInputActionValue& Value) { if (!bIsPrototypeDefeated) AddControllerYawInput(Value.Get<float>()); }
void AIFPlayableCharacter::LookUp(const FInputActionValue& Value) { if (!bIsPrototypeDefeated) AddControllerPitchInput(Value.Get<float>()); }

void AIFPlayableCharacter::StartSprint() { if (!bIsPrototypeDefeated) GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void AIFPlayableCharacter::StopSprint() { GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }

void AIFPlayableCharacter::ApplyTouchMove(FVector2D StickInput)
{
	if (bIsPrototypeDefeated || !Controller || StickInput.IsNearlyZero()) return;
	const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), StickInput.Y);
	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), StickInput.X);
}

void AIFPlayableCharacter::ApplyTouchLook(FVector2D LookDelta)
{
	if (bIsPrototypeDefeated) return;
	AddControllerYawInput(LookDelta.X * 0.12f);
	AddControllerPitchInput(-LookDelta.Y * 0.12f);
}

void AIFPlayableCharacter::LightAttack()
{
	PerformMeleeAttack(0.28f, 120.0f, 155.0f, 18.0f);
}

void AIFPlayableCharacter::HeavyAttack()
{
	PerformMeleeAttack(0.72f, 135.0f, 190.0f, 34.0f);
}

void AIFPlayableCharacter::PerformMeleeAttack(float Cooldown, float ForwardOffset, float Radius, float Damage)
{
	if (bIsPrototypeDefeated || AttackCooldown > 0.0f) return;
	AttackCooldown = Cooldown;
	AIFTrainingEnemy* Target = LockedTarget.Get();
	FVector Direction = GetActorForwardVector();
	if (Target)
	{
		const FVector ToTarget = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
		if (!ToTarget.IsNearlyZero())
		{
			Direction = ToTarget;
			SetActorRotation(Direction.Rotation());
		}
	}
	TArray<FOverlapResult> Hits;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(IFMeleeAttack), false, this);
	GetWorld()->OverlapMultiByChannel(Hits, GetActorLocation() + Direction * ForwardOffset,
		FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(Radius), Params);
	for (const FOverlapResult& Hit : Hits)
	{
		AIFTrainingEnemy* Enemy = Cast<AIFTrainingEnemy>(Hit.GetActor());
		if (!Enemy || (Target && Enemy != Target)) continue;
		Enemy->ReceivePrototypeHit(Damage);
		if (Target) break;
	}
}

void AIFPlayableCharacter::Dodge()
{
	if (bIsPrototypeDefeated || DodgeCooldown > 0.0f) return;
	DodgeCooldown = 0.85f;
	DodgeProtectionEndsAt = GetWorld()->GetTimeSeconds() + 0.20;
	FVector Direction = GetPendingMovementInputVector().GetSafeNormal2D();
	if (Direction.IsNearlyZero()) Direction = GetLastMovementInputVector().GetSafeNormal2D();
	if (Direction.IsNearlyZero()) Direction = GetActorForwardVector().GetSafeNormal2D();
	LaunchCharacter(Direction * 720.0f + FVector(0, 0, 65.0f), true, true);
}

void AIFPlayableCharacter::ToggleLockOn()
{
	if (bIsPrototypeDefeated) return;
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
		AIFElementalResource* Resource = Cast<AIFElementalResource>(Actor);
		if (!Resource || !Resource->IsAvailableForChoice()) continue;
		const float Distance = FVector::DistSquared(GetActorLocation(), Actor->GetActorLocation());
		if (Distance < BestDistance) { BestDistance = Distance; Closest = Resource; }
	}
	return Closest;
}

void AIFPlayableCharacter::CastResource()
{
	if (bIsPrototypeDefeated) return;
	if (AIFElementalResource* Resource = FindNearbyResource())
	{
		Resource->Launch(GetActorForwardVector() + FVector(0, 0, 0.22f), 1250.0f, this, LockedTarget.Get());
	}
}

void AIFPlayableCharacter::ConsumeResource()
{
	if (bIsPrototypeDefeated) return;
	if (AIFElementalResource* Resource = FindNearbyResource())
	{
		Health = FMath::Min(100.0f, Health + 26.0f);
		Resource->Destroy();
	}
}

void AIFPlayableCharacter::CultivateResource()
{
	if (bIsPrototypeDefeated) return;
	if (AIFElementalResource* Resource = FindNearbyResource())
	{
		++CultivatedResources;
		Resource->Destroy();
	}
}

void AIFPlayableCharacter::ReceivePrototypeHit(float Damage)
{
	if (bIsPrototypeDefeated) return;
	if (GetWorld()->GetTimeSeconds() < DodgeProtectionEndsAt)
	{
		UE_LOG(LogTemp, Display, TEXT("InfernalFeast: dodged incoming hit"));
		return;
	}
	Health = FMath::Max(0.0f, Health - Damage);
	if (Health <= 0.0f)
	{
		bIsPrototypeDefeated = true;
		RespawnRemaining = 1.5f;
		StopSprint();
		GetCharacterMovement()->StopMovementImmediately();
		GetCharacterMovement()->DisableMovement();
		LockedTarget.Reset();
		UE_LOG(LogTemp, Display, TEXT("InfernalFeast: player defeated; respawn in %.1f seconds"), RespawnRemaining);
	}
}

void AIFPlayableCharacter::ApplyPrototypeHealing(float Amount)
{
	if (bIsPrototypeDefeated) return;
	Health = FMath::Clamp(Health + FMath::Max(0.0f, Amount), 0.0f, 100.0f);
}

void AIFPlayableCharacter::NotifyElementReaction(EIFReactionKind Kind)
{
	RecentReactionKind = Kind;
	ReactionFeedbackRemaining = 2.0f;
}
