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
	bool IsStunned() const { return StunRemaining > 0.0f; }
	bool IsAttackTelegraphing() const { return AttackTelegraphRemaining > 0.0f; }
	float GetCurrentHealth() const { return CurrentHealth; }
	float GetMaxHealth() const { return MaxHealth; }
	float GetHealthPercent() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Prototype|Combat")
	float MaxHealth = 80.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype|Combat")
	float CurrentHealth = 80.0f;

private:
	class UStaticMeshComponent* BodyMesh = nullptr;
	class UStaticMeshComponent* HeadMesh = nullptr;
	class UMaterialInstanceDynamic* BodyMaterial = nullptr;
	FLinearColor BaseBodyColor = FLinearColor(0.24f, 0.07f, 0.10f);
	float AttackCooldown = 0.0f;
	float AttackTelegraphRemaining = 0.0f;
	float AttackTelegraphDuration = 0.5f;
	float StunRemaining = 0.0f;
	float HitFlashRemaining = 0.0f;
	float HitFlashDuration = 0.16f;
	void UpdateBodyColor();
	EIFElement LastElement = EIFElement::Ember;
	bool bHasLastElement = false;
};
