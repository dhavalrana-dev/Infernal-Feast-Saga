#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IFElementalResource.generated.h"

UENUM(BlueprintType)
enum class EIFElement : uint8
{
	Ember, Tide, Bloom, Spark
};

UCLASS()
class INFERNALFEAST_API AIFElementalResource : public AActor
{
	GENERATED_BODY()

public:
	AIFElementalResource();
	virtual void BeginPlay() override;
	void Launch(FVector Direction, float Strength);
	EIFElement GetElement() const { return Element; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Prototype|Element")
	EIFElement Element = EIFElement::Ember;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype")
	class UStaticMeshComponent* OrbMesh;
	UFUNCTION()
	void HandleHit(class UPrimitiveComponent* HitComponent, AActor* OtherActor, class UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	bool bHasDamagedTarget = false;
};
