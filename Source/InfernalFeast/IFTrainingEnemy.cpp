#include "IFTrainingEnemy.h"
#include "IFPlayableCharacter.h"
#include "IFElementReactionSettings.h"
#include "IFGrayboxMaterial.h"
#include "Components/CapsuleComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AIFTrainingEnemy::AIFTrainingEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->SetCapsuleHalfHeight(105.0f);
	GetCapsuleComponent()->SetCapsuleRadius(55.0f);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CubeMesh.Succeeded()) BodyMesh->SetStaticMesh(CubeMesh.Object);
	BodyMesh->SetRelativeLocation(FVector(0, 0, -8));
	BodyMesh->SetRelativeScale3D(FVector(0.72, 0.72, 1.35));
	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
	HeadMesh->SetupAttachment(GetCapsuleComponent());
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (SphereMesh.Succeeded()) HeadMesh->SetStaticMesh(SphereMesh.Object);
	HeadMesh->SetRelativeLocation(FVector(0, 0, 91));
	HeadMesh->SetRelativeScale3D(FVector(0.62));
	if (UMaterialInterface* GrayboxMaterial = IFGraybox::FindColorMaterial())
	{
		BodyMesh->SetMaterial(0, GrayboxMaterial);
		HeadMesh->SetMaterial(0, GrayboxMaterial);
	}
}

void AIFTrainingEnemy::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	if (BodyMesh)
	{
		BodyMaterial = BodyMesh->CreateAndSetMaterialInstanceDynamic(0);
		if (BodyMaterial) BodyMaterial->SetVectorParameterValue(TEXT("Color"), BaseBodyColor);
	}
	if (HeadMesh)
	{
		if (UMaterialInstanceDynamic* HeadMaterial = HeadMesh->CreateAndSetMaterialInstanceDynamic(0))
		{
			HeadMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.36f, 0.10f, 0.14f));
		}
	}
	UpdateBodyColor();
}

void AIFTrainingEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	HitFlashRemaining = FMath::Max(0.0f, HitFlashRemaining - DeltaSeconds);
	AttackCooldown = FMath::Max(0.0f, AttackCooldown - DeltaSeconds);
	if (IsStunned())
	{
		StunRemaining = FMath::Max(0.0f, StunRemaining - DeltaSeconds);
		if (IsStunned())
		{
			UpdateBodyColor();
			return;
		}
		UE_LOG(LogTemp, Log, TEXT("InfernalFeast: %s stun ended at %.3f"), *GetName(), GetWorld()->GetTimeSeconds());
	}
	AIFPlayableCharacter* Player = Cast<AIFPlayableCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	const float Distance = Player ? FVector::Dist2D(Player->GetActorLocation(), GetActorLocation()) : TNumericLimits<float>::Max();
	if (AttackTelegraphRemaining > 0.0f)
	{
		if (!Player || Player->IsPrototypeDefeated() || Distance > 190.0f)
		{
			AttackTelegraphRemaining = 0.0f;
		}
		else
		{
			AttackTelegraphRemaining = FMath::Max(0.0f, AttackTelegraphRemaining - DeltaSeconds);
			if (AttackTelegraphRemaining <= 0.0f)
			{
				Player->ReceivePrototypeHit(8.0f);
				AttackCooldown = 1.1f;
			}
		}
	}
	UpdateBodyColor();
	if (!Player) return;
	const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
	if (Distance > 145.0f && Distance < 1100.0f)
	{
		AddMovementInput(ToPlayer.GetSafeNormal2D(), 0.42f);
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), ToPlayer.Rotation(), DeltaSeconds, 7.0f));
	}
	else if (Distance <= 145.0f && AttackCooldown <= 0.0f && AttackTelegraphRemaining <= 0.0f)
	{
		AttackTelegraphRemaining = AttackTelegraphDuration;
		UpdateBodyColor();
	}
}

void AIFTrainingEnemy::UpdateBodyColor()
{
	if (!BodyMaterial) return;
	FLinearColor DisplayColor = BaseBodyColor;
	float Emissive = 0.3f;
	if (HitFlashRemaining > 0.0f)
	{
		const float FlashAlpha = HitFlashDuration > 0.0f ? HitFlashRemaining / HitFlashDuration : 0.0f;
		DisplayColor = FMath::Lerp(BaseBodyColor, FLinearColor(1.0f, 0.72f, 0.58f), FlashAlpha);
		Emissive = FMath::Lerp(0.3f, 1.2f, FlashAlpha);
	}
	else if (AttackTelegraphRemaining > 0.0f)
	{
		DisplayColor = FLinearColor(1.0f, 0.38f, 0.04f);
		Emissive = 1.5f;
	}
	BodyMaterial->SetVectorParameterValue(TEXT("Color"), DisplayColor);
	BodyMaterial->SetScalarParameterValue(TEXT("EmissiveStrength"), Emissive);
}

void AIFTrainingEnemy::ReceivePrototypeHit(float Damage)
{
	if (CurrentHealth <= 0.0f || Damage <= 0.0f) return;
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - Damage);
	HitFlashRemaining = HitFlashDuration;
	UpdateBodyColor();
	if (CurrentHealth <= 0.0f) Destroy();
}

void AIFTrainingEnemy::ApplyPrototypeStun(float Seconds)
{
	if (Seconds <= 0.0f || CurrentHealth <= 0.0f) return;
	StunRemaining = FMath::Max(StunRemaining, Seconds);
	UE_LOG(LogTemp, Log, TEXT("InfernalFeast: %s stunned at %.3f for %.3fs"), *GetName(), GetWorld()->GetTimeSeconds(), StunRemaining);
	AttackTelegraphRemaining = 0.0f;
	UpdateBodyColor();
	if (GetCharacterMovement()) GetCharacterMovement()->StopMovementImmediately();
}

void AIFTrainingEnemy::ApplyElement(EIFElement Element, AIFPlayableCharacter* Source)
{
	if (bHasLastElement && LastElement != Element)
	{
		const UIFElementReactionSettings* Settings = GetDefault<UIFElementReactionSettings>();
		const FElementReactionRule* Rule = Settings ? Settings->FindReaction(LastElement, Element) : nullptr;
		if (Rule)
		{
			TArray<AActor*> NearbyActors;
			UGameplayStatics::GetAllActorsOfClass(this, AIFTrainingEnemy::StaticClass(), NearbyActors);
			for (AActor* Actor : NearbyActors)
			{
				AIFTrainingEnemy* Other = Cast<AIFTrainingEnemy>(Actor);
				if (!Other || Other->IsActorBeingDestroyed() || FVector::DistSquared(GetActorLocation(), Other->GetActorLocation()) > FMath::Square(Rule->Radius)) continue;
				Other->ReceivePrototypeHit(Rule->Damage);
				Other->ApplyPrototypeStun(Rule->StunSeconds);
			}
			if (Source && Rule->PlayerHeal > 0.0f) Source->ApplyPrototypeHealing(Rule->PlayerHeal);
			if (Source) Source->NotifyElementReaction(Rule->Kind);
			UE_LOG(LogTemp, Log, TEXT("Element reaction %d triggered for %s"), static_cast<int32>(Rule->Kind), *GetName());
			bHasLastElement = false;
			return;
		}
	}
	LastElement = Element;
	bHasLastElement = true;
}
