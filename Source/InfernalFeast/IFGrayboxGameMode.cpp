#include "IFGrayboxGameMode.h"
#include "IFPlayableCharacter.h"
#include "IFTrainingEnemy.h"
#include "IFElementalResource.h"
#include "IFGrayboxMaterial.h"
#include "Engine/DirectionalLight.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Components/LightComponent.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "Components/StaticMeshComponent.h"

AIFGrayboxGameMode::AIFGrayboxGameMode()
{
	DefaultPawnClass = AIFPlayableCharacter::StaticClass();
	PlayerControllerClass = APlayerController::StaticClass();
	GrayboxMaterial = IFGraybox::FindColorMaterial();
}

void AIFGrayboxGameMode::BeginPlay()
{
	Super::BeginPlay();
	SpawnGraybox();
}

AActor* AIFGrayboxGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	TActorIterator<APlayerStart> StartIt(GetWorld());
	if (StartIt) return *StartIt;
	return GetWorld()->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(0, 0, 115), FRotator::ZeroRotator);
}

void AIFGrayboxGameMode::SpawnBlock(const FVector& Location, const FVector& Scale, const FLinearColor& Color)
{
	AStaticMeshActor* Block = GetWorld()->SpawnActor<AStaticMeshActor>(Location, FRotator::ZeroRotator);
	if (!Block) return;
	static UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
	Block->GetStaticMeshComponent()->SetStaticMesh(Cube);
	Block->SetActorScale3D(Scale);
	UMaterialInterface* BaseMaterial = GrayboxMaterial ? GrayboxMaterial.Get() : Block->GetStaticMeshComponent()->GetMaterial(0);
	if (BaseMaterial)
	{
		UMaterialInstanceDynamic* Mat = UMaterialInstanceDynamic::Create(BaseMaterial, Block);
		Mat->SetVectorParameterValue(TEXT("Color"), Color);
		Block->GetStaticMeshComponent()->SetMaterial(0, Mat);
	}
}

void AIFGrayboxGameMode::SpawnGraybox()
{
	if (bGrayboxSpawned) return;
	bGrayboxSpawned = true;
	if (ADirectionalLight* KeyLight = GetWorld()->SpawnActor<ADirectionalLight>(FVector(0.0f, 0.0f, 900.0f), FRotator(-48.0f, -35.0f, 0.0f)))
	{
		KeyLight->SetMobility(EComponentMobility::Movable);
		if (ULightComponent* LightComponent = KeyLight->GetLightComponent())
		{
			// The graybox material has a small emissive floor, so a softer key light keeps
			// upward-facing surfaces from washing out on Mobile Forward without HDR.
			LightComponent->SetIntensity(4.0f);
			LightComponent->SetCastShadows(false);
		}
	}
	SpawnBlock(FVector(0, 0, -55), FVector(18, 18, 0.5f), FLinearColor(0.18f, 0.21f, 0.25f));
	SpawnBlock(FVector(0, 920, 100), FVector(18, 0.35f, 2.0f), FLinearColor(0.28f, 0.33f, 0.38f));
	SpawnBlock(FVector(0, -920, 100), FVector(18, 0.35f, 2.0f), FLinearColor(0.28f, 0.33f, 0.38f));
	SpawnBlock(FVector(920, 0, 100), FVector(0.35f, 18, 2.0f), FLinearColor(0.28f, 0.33f, 0.38f));
	SpawnBlock(FVector(-920, 0, 100), FVector(0.35f, 18, 2.0f), FLinearColor(0.28f, 0.33f, 0.38f));
	SpawnBlock(FVector(330, 260, 15), FVector(1.0f, 1.0f, 0.35f), FLinearColor(0.47f, 0.34f, 0.20f));
	SpawnBlock(FVector(-360, -240, 15), FVector(0.8f, 1.4f, 0.35f), FLinearColor(0.47f, 0.34f, 0.20f));
	GetWorld()->SpawnActor<AIFTrainingEnemy>(AIFTrainingEnemy::StaticClass(), FVector(450, 140, 110), FRotator::ZeroRotator);
	const EIFElement StartingElements[] = { EIFElement::Ember, EIFElement::Tide, EIFElement::Bloom, EIFElement::Spark };
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(StartingElements); ++Index)
	{
		const FTransform ResourceTransform(FRotator::ZeroRotator, FVector(-180.0f + Index * 110.0f, 280.0f, 85.0f));
		if (AIFElementalResource* Resource = GetWorld()->SpawnActorDeferred<AIFElementalResource>(
			AIFElementalResource::StaticClass(), ResourceTransform))
		{
			Resource->SetElement(StartingElements[Index]);
			Resource->FinishSpawning(ResourceTransform);
			UE_LOG(LogTemp, Display, TEXT("InfernalFeast: spawned graybox resource element=%d"), static_cast<int32>(StartingElements[Index]));
		}
	}
}
