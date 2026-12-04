#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "IFMobileHUD.generated.h"

struct FGeometry;
struct FPointerEvent;

UCLASS(Config=Game)
class INFERNALFEAST_API UIFMobileHUD : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(Config, EditAnywhere, Category="Mobile")
	bool bLeftHandedLayout = false;

	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;

private:
	void BuildLayout();
	class UButton* MakeActionButton(const FText& Label, FVector2D Position, FLinearColor Color);
	class AIFPlayableCharacter* GetPlayerCharacter() const;

	UFUNCTION() void OnLightPressed();
	UFUNCTION() void OnHeavyPressed();
	UFUNCTION() void OnDodgePressed();
	UFUNCTION() void OnSprintPressed();
	UFUNCTION() void OnSprintReleased();
	UFUNCTION() void OnLockPressed();
	UFUNCTION() void OnCastPressed();
	UFUNCTION() void OnConsumePressed();
	UFUNCTION() void OnCultivatePressed();
	UFUNCTION() void OnReplayClicked();

	UPROPERTY(Transient) TObjectPtr<class UCanvasPanel> RootCanvas;
	UPROPERTY(Transient) TObjectPtr<class UCanvasPanel> GameplayCanvas;
	UPROPERTY(Transient) TObjectPtr<class UProgressBar> HealthBar;
	UPROPERTY(Transient) TObjectPtr<class UTextBlock> HealthLabel;
	UPROPERTY(Transient) TObjectPtr<class UProgressBar> EnemyHealthBar;
	UPROPERTY(Transient) TObjectPtr<class UTextBlock> EnemyHealthLabel;
	UPROPERTY(Transient) TObjectPtr<class UTextBlock> ResourceHintLabel;
	UPROPERTY(Transient) TObjectPtr<class UTextBlock> ReactionFeedbackLabel;
	UPROPERTY(Transient) TObjectPtr<class UTextBlock> CultivateLabel;
	UPROPERTY(Transient) TArray<TObjectPtr<class UButton>> ActionButtons;
	UPROPERTY(Transient) TArray<TObjectPtr<class UTextBlock>> ActionButtonLabels;
	TWeakObjectPtr<class AIFTrainingEnemy> HUDTrackedEnemy;

	int32 MovePointer = INDEX_NONE;
	int32 LookPointer = INDEX_NONE;
	FVector2D MoveOrigin = FVector2D::ZeroVector;
	FVector2D LastLookPosition = FVector2D::ZeroVector;
	FVector2D MoveInput = FVector2D::ZeroVector;
	float StickRadius = 105.0f;
	float EnemyRefreshRemaining = 0.0f;
	float ResourceRefreshRemaining = 0.0f;
	float CooldownDisplayRefreshRemaining = 0.0f;
};
