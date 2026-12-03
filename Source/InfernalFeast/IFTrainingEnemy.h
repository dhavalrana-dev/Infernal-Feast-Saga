#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IFElementTypes.h"
#include "IFTrainingEnemy.generated.h"

UCLASS()
class INFERNALFEAST_API AIFTrainingEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	AIFTrainingEnemy();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	void ReceivePrototypeHit(float Damage);
	void ApplyElement(EIFElement Element, class AIFPlayableCharacter* Source);
	void ApplyPrototypeStun(float Seconds);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Prototype|Combat")
	float MaxHealth = 80.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype|Combat")
	float CurrentHealth = 80.0f;

private:
	class UStaticMeshComponent* BodyMesh = nullptr;
	class UStaticMeshComponent* HeadMesh = nullptr;
	float AttackCooldown = 0.0f;
	float StunRemaining = 0.0f;
	EIFElement LastElement = EIFElement::Ember;
	bool bHasLastElement = false;
};
