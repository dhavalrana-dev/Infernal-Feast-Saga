#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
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

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Prototype|Combat")
	float MaxHealth = 80.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype|Combat")
	float CurrentHealth = 80.0f;

private:
	class UStaticMeshComponent* BodyMesh = nullptr;
	class UStaticMeshComponent* HeadMesh = nullptr;
	float AttackCooldown = 0.0f;
};
