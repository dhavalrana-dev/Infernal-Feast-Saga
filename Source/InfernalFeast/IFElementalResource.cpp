#include "IFElementalResource.h"
#include "IFTrainingEnemy.h"
#include "IFPlayableCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AIFElementalResource::AIFElementalResource()
{
	PrimaryActorTick.bCanEverTick = false;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	OrbMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OrbMesh"));
	SetRootComponent(OrbMesh);
	if (SphereMesh.Succeeded()) OrbMesh->SetStaticMesh(SphereMesh.Object);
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
	}
}

void AIFElementalResource::Launch(FVector Direction, float Strength)
{
	bChoiceCommitted = true;
	OrbMesh->SetSimulatePhysics(true);
	OrbMesh->AddImpulse(Direction.GetSafeNormal() * Strength, NAME_None, true);
}

void AIFElementalResource::Launch(FVector Direction, float Strength, APawn* Source)
{
	SetInstigator(Source);
	Launch(Direction, Strength);
}

void AIFElementalResource::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bHasDamagedTarget) return;
	if (AIFTrainingEnemy* Enemy = Cast<AIFTrainingEnemy>(OtherActor))
	{
		Enemy->ReceivePrototypeHit(24.0f);
		Enemy->ApplyElement(Element, Cast<AIFPlayableCharacter>(GetInstigator()));
		bHasDamagedTarget = true;
	}
}
