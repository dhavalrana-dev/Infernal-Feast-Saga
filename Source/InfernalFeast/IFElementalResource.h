#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IFElementTypes.h"
#include "IFElementalResource.generated.h"

UCLASS()
class INFERNALFEAST_API AIFElementalResource : public AActor
{
	GENERATED_BODY()

public:
	AIFElementalResource();
	virtual void BeginPlay() override;
	void Launch(FVector Direction, float Strength);
	void Launch(FVector Direction, float Strength, APawn* Source);
	void SetElement(EIFElement NewElement);
	EIFElement GetElement() const { return Element; }
	bool IsAvailableForChoice() const { return !bChoiceCommitted; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Prototype|Element")
	EIFElement Element = EIFElement::Ember;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype")
	class UStaticMeshComponent* OrbMesh;
	UFUNCTION()
	void HandleHit(class UPrimitiveComponent* HitComponent, AActor* OtherActor, class UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	bool bHasDamagedTarget = false;

private:
	void UpdateElementAppearance();
	UPROPERTY(Transient)
	TObjectPtr<class UMaterialInstanceDynamic> ElementMaterial;
	bool bElementAppearanceInitialized = false;
	bool bChoiceCommitted = false;
};
