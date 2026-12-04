#include "IFElementalResource.h"
#include "IFTrainingEnemy.h"
#include "IFPlayableCharacter.h"
#include "IFGrayboxMaterial.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AIFElementalResource::AIFElementalResource()
{
	PrimaryActorTick.bCanEverTick = false;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	OrbMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OrbMesh"));
	SetRootComponent(OrbMesh);
	if (SphereMesh.Succeeded()) OrbMesh->SetStaticMesh(SphereMesh.Object);
	if (UMaterialInterface* GrayboxMaterial = IFGraybox::FindColorMaterial()) OrbMesh->SetMaterial(0, GrayboxMaterial);
	OrbMesh->SetWorldScale3D(FVector(0.55f));
	OrbMesh->SetSimulatePhysics(true);
	OrbMesh->SetEnableGravity(true);
	OrbMesh->SetLinearDamping(1.2f);
	OrbMesh->SetAngularDamping(2.5f);
	OrbMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	OrbMesh->OnComponentHit.AddDynamic(this, &AIFElementalResource::HandleHit);
}

void AIFElementalResource::BeginPlay()
{
	Super::BeginPlay();
	bElementAppearanceInitialized = true;
	UpdateElementAppearance();
}

void AIFElementalResource::SetElement(EIFElement NewElement)
{
	Element = NewElement;
	if (bElementAppearanceInitialized) UpdateElementAppearance();
}

void AIFElementalResource::UpdateElementAppearance()
{
	if (!OrbMesh) return;
	const FLinearColor ElementColor[] = {
		FLinearColor(1.0f, 0.28f, 0.08f), FLinearColor(0.12f, 0.68f, 0.86f),
		FLinearColor(0.34f, 0.82f, 0.36f), FLinearColor(0.78f, 0.70f, 0.18f)
	};
	if (!ElementMaterial) ElementMaterial = OrbMesh->CreateAndSetMaterialInstanceDynamic(0);
	if (ElementMaterial)
	{
		ElementMaterial->SetVectorParameterValue(TEXT("Color"), ElementColor[static_cast<uint8>(Element)]);
		// Orbs glow so their element reads at a distance and in shade.
		ElementMaterial->SetScalarParameterValue(TEXT("EmissiveStrength"), 0.8f);
	}
}

void AIFElementalResource::Launch(FVector Direction, float Strength, APawn* Source, const AActor* AimTarget)
{
	if (bChoiceCommitted) return;
	bChoiceCommitted = true;
	SetInstigator(Source);
	OrbMesh->SetSimulatePhysics(true);
	OrbMesh->SetNotifyRigidBodyCollision(true);
	if (AimTarget)
	{
		UGameplayStatics::FSuggestProjectileVelocityParameters Params(this, GetActorLocation(), AimTarget->GetActorLocation(), Strength);
		// The orb's physics body handles collisions along the chosen arc.
		Params.TraceOption = ESuggestProjVelocityTraceOption::DoNotTrace;
		FVector Velocity;
		if (UGameplayStatics::SuggestProjectileVelocity(Params, Velocity))
		{
			OrbMesh->SetLinearDamping(0.0f);
			OrbMesh->SetPhysicsLinearVelocity(Velocity);
			return;
		}
	}
	OrbMesh->AddImpulse(Direction.GetSafeNormal() * Strength, NAME_None, true);
}

void AIFElementalResource::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!bChoiceCommitted || bHasDamagedTarget) return;
	if (AIFTrainingEnemy* Enemy = Cast<AIFTrainingEnemy>(OtherActor))
	{
		bHasDamagedTarget = true;
		Enemy->ReceivePrototypeHit(24.0f);
		Enemy->ApplyElement(Element, Cast<AIFPlayableCharacter>(GetInstigator()));
	}
}
