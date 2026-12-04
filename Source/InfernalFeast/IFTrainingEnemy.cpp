#include "IFTrainingEnemy.h"
#include "IFPlayableCharacter.h"
#include "IFElementReactionSettings.h"
#include "Components/CapsuleComponent.h"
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
}

void AIFTrainingEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (HitFlashRemaining > 0.0f)
	{
		HitFlashRemaining = FMath::Max(0.0f, HitFlashRemaining - DeltaSeconds);
		if (BodyMaterial)
		{
			const float FlashAlpha = HitFlashDuration > 0.0f ? HitFlashRemaining / HitFlashDuration : 0.0f;
			BodyMaterial->SetVectorParameterValue(TEXT("Color"), FMath::Lerp(BaseBodyColor, FLinearColor(1.0f, 0.72f, 0.58f), FlashAlpha));
		}
	}
	if (StunRemaining > 0.0f)
	{
		StunRemaining = FMath::Max(0.0f, StunRemaining - DeltaSeconds);
		return;
	}
	AttackCooldown = FMath::Max(0.0f, AttackCooldown - DeltaSeconds);
	AIFPlayableCharacter* Player = Cast<AIFPlayableCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Player) return;
	const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
	const float Distance = ToPlayer.Size2D();
	if (Distance > 145.0f && Distance < 1100.0f)
	{
		AddMovementInput(ToPlayer.GetSafeNormal2D(), 0.42f);
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), ToPlayer.Rotation(), DeltaSeconds, 7.0f));
	}
	else if (Distance <= 145.0f && AttackCooldown <= 0.0f)
	{
		Player->ReceivePrototypeHit(8.0f);
		AttackCooldown = 1.1f;
	}
}

void AIFTrainingEnemy::ReceivePrototypeHit(float Damage)
{
	if (CurrentHealth <= 0.0f || Damage <= 0.0f) return;
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - Damage);
	HitFlashRemaining = HitFlashDuration;
	if (BodyMaterial) BodyMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(1.0f, 0.72f, 0.58f));
	if (CurrentHealth <= 0.0f) Destroy();
}

void AIFTrainingEnemy::ApplyPrototypeStun(float Seconds)
{
	StunRemaining = FMath::Max(StunRemaining, Seconds);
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
