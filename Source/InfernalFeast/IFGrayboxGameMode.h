#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IFGrayboxGameMode.generated.h"

UCLASS()
class INFERNALFEAST_API AIFGrayboxGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AIFGrayboxGameMode();
	virtual void BeginPlay() override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
	void SpawnGraybox();
	void SpawnBlock(const FVector& Location, const FVector& Scale, const FLinearColor& Color);
	bool bGrayboxSpawned = false;
	UPROPERTY(Transient)
	TObjectPtr<class UMaterialInterface> GrayboxMaterial;
};
