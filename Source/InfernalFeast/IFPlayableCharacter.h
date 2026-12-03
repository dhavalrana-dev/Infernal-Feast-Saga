#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IFPlayableCharacter.generated.h"

UCLASS()
class INFERNALFEAST_API AIFPlayableCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIFPlayableCharacter();
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void ReceivePrototypeHit(float Damage);
	void ApplyPrototypeHealing(float Amount);

protected:
	virtual void BeginPlay() override;
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Turn(float Value);
	void LookUp(float Value);
	void LightAttack();
	void HeavyAttack();
	void Dodge();
	void ToggleLockOn();
	void CastResource();
	void ConsumeResource();
	void CultivateResource();
	class AIFElementalResource* FindNearbyResource() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	class USpringArmComponent* CameraBoom;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	class UCameraComponent* FollowCamera;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype|Progression")
	int32 CultivatedResources = 0;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype|Combat")
	float Health = 100.0f;

private:
	TWeakObjectPtr<class AIFTrainingEnemy> LockedTarget;
	float AttackCooldown = 0.0f;
	float DodgeCooldown = 0.0f;
};
