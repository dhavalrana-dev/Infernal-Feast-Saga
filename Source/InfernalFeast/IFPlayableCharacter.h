#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IFElementTypes.h"
#include "IFPlayableCharacter.generated.h"

struct FInputActionValue;

UCLASS()
class INFERNALFEAST_API AIFPlayableCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIFPlayableCharacter();
	virtual void PossessedBy(AController* NewController) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void ReceivePrototypeHit(float Damage);
	void ApplyPrototypeHealing(float Amount);
	void ApplyTouchMove(FVector2D StickInput);
	void ApplyTouchLook(FVector2D LookDelta);
	float GetPrototypeHealth() const { return Health; }
	bool IsPrototypeDefeated() const { return bIsPrototypeDefeated; }
	float GetPrototypeRespawnRemaining() const { return RespawnRemaining; }
	EIFReactionKind GetRecentReactionKind() const { return RecentReactionKind; }
	float GetReactionFeedbackRemaining() const { return ReactionFeedbackRemaining; }
	int32 GetCultivatedResources() const { return CultivatedResources; }
	void NotifyElementReaction(EIFReactionKind Kind);

protected:
	virtual void BeginPlay() override;
	void MoveForward(const FInputActionValue& Value);
	void MoveRight(const FInputActionValue& Value);
	void Turn(const FInputActionValue& Value);
	void LookUp(const FInputActionValue& Value);
	void LightAttack();
	void HeavyAttack();
	void PerformMeleeAttack(float Cooldown, float ForwardOffset, float Radius, float Damage);
	void Dodge();
	void StartSprint();
	void StopSprint();
	void EnsureMobileHUD();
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
	friend class UIFMobileHUD;
	TWeakObjectPtr<class AIFTrainingEnemy> LockedTarget;
	UPROPERTY(Transient)
	TObjectPtr<class UInputMappingContext> PrototypeMappingContext;
	UPROPERTY(Transient)
	TArray<TObjectPtr<class UInputAction>> PrototypeInputActions;
	TWeakObjectPtr<class UEnhancedInputLocalPlayerSubsystem> EnhancedInputSubsystem;
	float AttackCooldown = 0.0f;
	float DodgeCooldown = 0.0f;
	double DodgeProtectionEndsAt = 0.0;
	float WalkSpeed = 430.0f;
	float SprintSpeed = 650.0f;
	FTransform RespawnTransform = FTransform::Identity;
	float RespawnRemaining = 0.0f;
	float ReactionFeedbackRemaining = 0.0f;
	EIFReactionKind RecentReactionKind = EIFReactionKind::SteamBurst;
	bool bIsPrototypeDefeated = false;
	UPROPERTY(Transient)
	TObjectPtr<class UIFMobileHUD> MobileHUD;
};
