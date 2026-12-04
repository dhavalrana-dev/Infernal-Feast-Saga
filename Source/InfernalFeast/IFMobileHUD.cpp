#include "IFMobileHUD.h"

#include "IFPlayableCharacter.h"
#include "IFTrainingEnemy.h"
#include "IFElementalResource.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/SafeZone.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Blueprint/WidgetTree.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/SWidget.h"

TSharedRef<SWidget> UIFMobileHUD::RebuildWidget()
{
	if (!WidgetTree->RootWidget || ActionButtons.IsEmpty())
	{
		ActionButtons.Reset();
		ActionButtonLabels.Reset();
		BuildLayout();
	}
	return Super::RebuildWidget();
}

void UIFMobileHUD::NativeConstruct()
{
	Super::NativeConstruct();
	if (!WidgetTree->RootWidget || ActionButtons.IsEmpty())
	{
		ActionButtons.Reset();
		ActionButtonLabels.Reset();
		BuildLayout();
	}
	if (WidgetTree->RootWidget) WidgetTree->RootWidget->SetVisibility(ESlateVisibility::Visible);
	UE_LOG(LogTemp, Display, TEXT("InfernalFeast: mobile HUD constructed with root %s and %d action buttons"),
		*GetNameSafe(WidgetTree->RootWidget), ActionButtons.Num());
	if (ActionButtons.Num() >= 8)
	{
		ActionButtons[0]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnLightPressed);
		ActionButtons[1]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnHeavyPressed);
		ActionButtons[2]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnDodgePressed);
		ActionButtons[3]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnSprintPressed);
		ActionButtons[3]->OnReleased.AddDynamic(this, &UIFMobileHUD::OnSprintReleased);
		ActionButtons[4]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnLockPressed);
		ActionButtons[5]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnCastPressed);
		ActionButtons[6]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnConsumePressed);
		ActionButtons[7]->OnPressed.AddDynamic(this, &UIFMobileHUD::OnCultivatePressed);
	}
	SetIsFocusable(false);
}

void UIFMobileHUD::BuildLayout()
{
	RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("MobileHUDCanvas"));
	WidgetTree->RootWidget = RootCanvas;

	USafeZone* SafeZone = WidgetTree->ConstructWidget<USafeZone>(USafeZone::StaticClass(), TEXT("GameplaySafeZone"));
	RootCanvas->AddChild(SafeZone);
	UCanvasPanelSlot* SafeSlot = Cast<UCanvasPanelSlot>(SafeZone->Slot);
	if (SafeSlot)
	{
		SafeSlot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
		SafeSlot->SetOffsets(FMargin(8.0f));
	}

	GameplayCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("SafeGameplayCanvas"));
	SafeZone->AddChild(GameplayCanvas);

	HealthLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HealthLabel"));
	HealthLabel->SetText(FText::FromString(TEXT("VITALITY 100 / 100")));
	HealthLabel->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.88f, 0.69f)));
	HealthLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 20, FName("Bold")));
	UCanvasPanelSlot* HealthTextSlot = GameplayCanvas->AddChildToCanvas(HealthLabel);
	HealthTextSlot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
	HealthTextSlot->SetPosition(FVector2D(32.0f, 24.0f));
	HealthTextSlot->SetSize(FVector2D(250.0f, 28.0f));

	HealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HealthBar"));
	HealthBar->SetPercent(1.0f);
	HealthBar->SetFillColorAndOpacity(FLinearColor(0.78f, 0.16f, 0.12f));
	UCanvasPanelSlot* HealthSlot = GameplayCanvas->AddChildToCanvas(HealthBar);
	HealthSlot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
	HealthSlot->SetPosition(FVector2D(32.0f, 55.0f));
	HealthSlot->SetSize(FVector2D(240.0f, 14.0f));

	EnemyHealthLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("EnemyHealthLabel"));
	EnemyHealthLabel->SetText(FText::FromString(TEXT("NEAREST FIEND  80 / 80")));
	EnemyHealthLabel->SetJustification(ETextJustify::Center);
	EnemyHealthLabel->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.77f, 0.72f)));
	EnemyHealthLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 18, FName("Bold")));
	UCanvasPanelSlot* EnemyTextSlot = GameplayCanvas->AddChildToCanvas(EnemyHealthLabel);
	EnemyTextSlot->SetAnchors(FAnchors(0.5f, 0.0f, 0.5f, 0.0f));
	EnemyTextSlot->SetAlignment(FVector2D(0.5f, 0.0f));
	EnemyTextSlot->SetPosition(FVector2D(0.0f, 24.0f));
	EnemyTextSlot->SetSize(FVector2D(360.0f, 28.0f));

	EnemyHealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("EnemyHealthBar"));
	EnemyHealthBar->SetPercent(1.0f);
	EnemyHealthBar->SetFillColorAndOpacity(FLinearColor(0.70f, 0.12f, 0.14f));
	UCanvasPanelSlot* EnemyHealthSlot = GameplayCanvas->AddChildToCanvas(EnemyHealthBar);
	EnemyHealthSlot->SetAnchors(FAnchors(0.5f, 0.0f, 0.5f, 0.0f));
	EnemyHealthSlot->SetAlignment(FVector2D(0.5f, 0.0f));
	EnemyHealthSlot->SetPosition(FVector2D(0.0f, 55.0f));
	EnemyHealthSlot->SetSize(FVector2D(360.0f, 14.0f));
	EnemyHealthLabel->SetVisibility(ESlateVisibility::Collapsed);
	EnemyHealthBar->SetVisibility(ESlateVisibility::Collapsed);

	ResourceHintLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("NearbyResourceHint"));
	ResourceHintLabel->SetText(FText::FromString(TEXT("NO RESOURCE IN REACH")));
	ResourceHintLabel->SetJustification(ETextJustify::Center);
	ResourceHintLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.78f, 0.78f, 0.78f, 0.85f)));
	ResourceHintLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 16, FName("Bold")));
	UCanvasPanelSlot* ResourceHintSlot = GameplayCanvas->AddChildToCanvas(ResourceHintLabel);
	ResourceHintSlot->SetAnchors(FAnchors(0.5f, 0.0f, 0.5f, 0.0f));
	ResourceHintSlot->SetAlignment(FVector2D(0.5f, 0.0f));
	ResourceHintSlot->SetPosition(FVector2D(0.0f, 80.0f));
	ResourceHintSlot->SetSize(FVector2D(360.0f, 26.0f));

	ReactionFeedbackLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ReactionFeedback"));
	ReactionFeedbackLabel->SetJustification(ETextJustify::Center);
	ReactionFeedbackLabel->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.80f, 0.32f)));
	ReactionFeedbackLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 20, FName("Bold")));
	UCanvasPanelSlot* ReactionFeedbackSlot = GameplayCanvas->AddChildToCanvas(ReactionFeedbackLabel);
	ReactionFeedbackSlot->SetAnchors(FAnchors(0.5f, 0.0f, 0.5f, 0.0f));
	ReactionFeedbackSlot->SetAlignment(FVector2D(0.5f, 0.0f));
	ReactionFeedbackSlot->SetPosition(FVector2D(0.0f, 106.0f));
	ReactionFeedbackSlot->SetSize(FVector2D(360.0f, 30.0f));
	ReactionFeedbackLabel->SetVisibility(ESlateVisibility::Collapsed);

	CultivateLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("CultivateCount"));
	CultivateLabel->SetText(FText::FromString(TEXT("SANCTUARY SEEDS  0")));
	CultivateLabel->SetJustification(ETextJustify::Right);
	CultivateLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.76f, 0.91f, 0.68f)));
	CultivateLabel->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 18, FName("Bold")));
	UCanvasPanelSlot* CountSlot = GameplayCanvas->AddChildToCanvas(CultivateLabel);
	CountSlot->SetAnchors(FAnchors(1.0f, 0.0f, 1.0f, 0.0f));
	CountSlot->SetAlignment(FVector2D(1.0f, 0.0f));
	CountSlot->SetPosition(FVector2D(-32.0f, 24.0f));
	CountSlot->SetSize(FVector2D(280.0f, 30.0f));

	UTextBlock* MoveHint = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MoveHint"));
	MoveHint->SetText(FText::FromString(bLeftHandedLayout
		? TEXT("DRAG RIGHT SIDE TO MOVE     TOUCH + DRAG LEFT SIDE TO LOOK")
		: TEXT("TOUCH + DRAG TO MOVE     DRAG RIGHT SIDE TO LOOK")));
	MoveHint->SetColorAndOpacity(FSlateColor(FLinearColor(0.78f, 0.78f, 0.78f, 0.72f)));
	MoveHint->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 13));
	UCanvasPanelSlot* HintSlot = GameplayCanvas->AddChildToCanvas(MoveHint);
	HintSlot->SetAnchors(FAnchors(0.0f, 1.0f, 0.0f, 1.0f));
	HintSlot->SetAlignment(FVector2D(0.0f, 1.0f));
	HintSlot->SetPosition(FVector2D(32.0f, -24.0f));
	HintSlot->SetSize(FVector2D(390.0f, 24.0f));
	MoveHint->SetVisibility(ESlateVisibility::HitTestInvisible);

	const FLinearColor CombatColor(0.17f, 0.12f, 0.15f, 0.88f);
	const FLinearColor ElementColor(0.12f, 0.25f, 0.29f, 0.90f);
	const FLinearColor ChoiceColor(0.20f, 0.24f, 0.15f, 0.90f);
	MakeActionButton(FText::FromString(TEXT("LIGHT")), FVector2D(-284.0f, -128.0f), CombatColor);
	MakeActionButton(FText::FromString(TEXT("HEAVY")), FVector2D(-190.0f, -128.0f), CombatColor);
	MakeActionButton(FText::FromString(TEXT("DODGE")), FVector2D(-96.0f, -128.0f), CombatColor);
	MakeActionButton(FText::FromString(TEXT("SPRINT")), FVector2D(-284.0f, -218.0f), CombatColor);
	MakeActionButton(FText::FromString(TEXT("LOCK")), FVector2D(-190.0f, -218.0f), CombatColor);
	MakeActionButton(FText::FromString(TEXT("CAST")), FVector2D(-96.0f, -218.0f), ElementColor);
	MakeActionButton(FText::FromString(TEXT("CONSUME")), FVector2D(-190.0f, -38.0f), ChoiceColor);
	MakeActionButton(FText::FromString(TEXT("CULTIVATE")), FVector2D(-96.0f, -38.0f), ChoiceColor);
	UButton* Replay = MakeActionButton(FText::FromString(TEXT("REPLAY")), FVector2D(-284.0f, -38.0f), ChoiceColor);
	Replay->SetTouchMethod(EButtonTouchMethod::DownAndUp);
	Replay->SetClickMethod(EButtonClickMethod::DownAndUp);
	Replay->OnClicked.AddDynamic(this, &UIFMobileHUD::OnReplayClicked);
}

void UIFMobileHUD::OnReplayClicked()
{
	const FString LevelName = UGameplayStatics::GetCurrentLevelName(this);
	UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Replay level=%s"), *LevelName);
	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}

UButton* UIFMobileHUD::MakeActionButton(const FText& Label, FVector2D Position, FLinearColor Color)
{
	UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
	Button->SetBackgroundColor(Color);
	Button->SetClickMethod(EButtonClickMethod::MouseDown);
	Button->SetTouchMethod(EButtonTouchMethod::Down);
	UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	Text->SetText(Label);
	Text->SetJustification(ETextJustify::Center);
	Text->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	Text->SetFont(FSlateFontInfo(FCoreStyle::GetDefaultFont(), 14, FName("Bold")));
	Button->AddChild(Text);
	ActionButtonLabels.Add(Text);
	UCanvasPanelSlot* ButtonSlot = GameplayCanvas->AddChildToCanvas(Button);
	if (ButtonSlot)
	{
		const float HorizontalOffset = bLeftHandedLayout ? -Position.X : Position.X;
		const float HorizontalAnchor = bLeftHandedLayout ? 0.0f : 1.0f;
		const float HorizontalAlignment = bLeftHandedLayout ? 0.0f : 1.0f;
		ButtonSlot->SetAnchors(FAnchors(HorizontalAnchor, 1.0f, HorizontalAnchor, 1.0f));
		ButtonSlot->SetAlignment(FVector2D(HorizontalAlignment, 1.0f));
		ButtonSlot->SetPosition(FVector2D(HorizontalOffset, Position.Y));
		ButtonSlot->SetSize(FVector2D(82.0f, 76.0f));
	}
	ActionButtons.Add(Button);
	return Button;
}

AIFPlayableCharacter* UIFMobileHUD::GetPlayerCharacter() const
{
	return Cast<AIFPlayableCharacter>(GetOwningPlayerPawn());
}

void UIFMobileHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (AIFPlayableCharacter* Character = GetPlayerCharacter())
	{
		const float Health = FMath::Clamp(Character->GetPrototypeHealth(), 0.0f, 100.0f);
		HealthBar->SetPercent(Health / 100.0f);
		if (Character->IsPrototypeDefeated())
		{
			HealthLabel->SetText(FText::FromString(FString::Printf(TEXT("FALLEN  RETURNING IN %.1f"), Character->GetPrototypeRespawnRemaining())));
		}
		else
		{
			HealthLabel->SetText(FText::FromString(FString::Printf(TEXT("VITALITY  %.0f / 100"), Health)));
		}
		CultivateLabel->SetText(FText::FromString(FString::Printf(TEXT("SANCTUARY SEEDS  %d"), Character->GetCultivatedResources())));
		if (Character->GetReactionFeedbackRemaining() > 0.0f && !Character->IsPrototypeDefeated())
		{
			const TCHAR* ReactionNames[] = { TEXT("WILDFIRE"), TEXT("CONDUCTIVE ARC"), TEXT("ROOT SNARE"), TEXT("STEAM BURST"), TEXT("VOLATILE BURST") };
			const int32 ReactionIndex = static_cast<int32>(Character->GetRecentReactionKind());
			if (ReactionIndex >= 0 && ReactionIndex < UE_ARRAY_COUNT(ReactionNames))
			{
				ReactionFeedbackLabel->SetText(FText::FromString(FString::Printf(TEXT("%s!"), ReactionNames[ReactionIndex])));
				ReactionFeedbackLabel->SetVisibility(ESlateVisibility::HitTestInvisible);
			}
		}
		else
		{
			ReactionFeedbackLabel->SetVisibility(ESlateVisibility::Collapsed);
		}
		if (MovePointer != INDEX_NONE) Character->ApplyTouchMove(MoveInput);
	}

	CooldownDisplayRefreshRemaining -= InDeltaTime;
	if (CooldownDisplayRefreshRemaining <= 0.0f)
	{
		if (AIFPlayableCharacter* Character = GetPlayerCharacter(); Character && ActionButtonLabels.Num() >= 3)
		{
			auto UpdateCooldownLabel = [this](int32 ButtonIndex, float Remaining)
			{
				if (Remaining > 0.0f)
				{
					const float DisplaySeconds = FMath::CeilToFloat(Remaining * 10.0f) / 10.0f;
					ActionButtonLabels[ButtonIndex]->SetText(FText::FromString(FString::Printf(TEXT("%.1fs"), DisplaySeconds)));
				}
				else
				{
					const TCHAR* ReadyLabels[] = { TEXT("LIGHT"), TEXT("HEAVY"), TEXT("DODGE") };
					ActionButtonLabels[ButtonIndex]->SetText(FText::FromString(ReadyLabels[ButtonIndex]));
				}
			};
			UpdateCooldownLabel(0, Character->AttackCooldown);
			UpdateCooldownLabel(1, Character->AttackCooldown);
			UpdateCooldownLabel(2, Character->DodgeCooldown);
		}
		CooldownDisplayRefreshRemaining = 0.1f;
	}

	const AIFPlayableCharacter* Player = GetPlayerCharacter();
	AIFTrainingEnemy* LockedEnemy = Player ? Player->LockedTarget.Get() : nullptr;
	EnemyRefreshRemaining -= InDeltaTime;
	if (!LockedEnemy && EnemyRefreshRemaining <= 0.0f)
	{
		HUDTrackedEnemy.Reset();
		float ClosestDistanceSquared = FMath::Square(1800.0f);
		if (Player)
		{
			for (TActorIterator<AIFTrainingEnemy> It(GetWorld()); It; ++It)
			{
				const float DistanceSquared = FVector::DistSquared(Player->GetActorLocation(), It->GetActorLocation());
				if (DistanceSquared < ClosestDistanceSquared)
				{
					ClosestDistanceSquared = DistanceSquared;
					HUDTrackedEnemy = *It;
				}
			}
		}
		EnemyRefreshRemaining = 0.5f;
	}

	if (AIFTrainingEnemy* Enemy = LockedEnemy ? LockedEnemy : HUDTrackedEnemy.Get())
	{
		EnemyHealthLabel->SetText(FText::FromString(FString::Printf(TEXT("%s  %.0f / %.0f%s"),
			LockedEnemy ? TEXT("LOCKED FIEND") : TEXT("NEAREST FIEND"), Enemy->GetCurrentHealth(), Enemy->GetMaxHealth(),
			Enemy->IsStunned() ? TEXT("  STUNNED") : TEXT(""))));
		EnemyHealthBar->SetPercent(Enemy->GetHealthPercent());
		EnemyHealthLabel->SetVisibility(ESlateVisibility::HitTestInvisible);
		EnemyHealthBar->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	else
	{
		EnemyHealthLabel->SetVisibility(ESlateVisibility::Collapsed);
		EnemyHealthBar->SetVisibility(ESlateVisibility::Collapsed);
	}

	ResourceRefreshRemaining -= InDeltaTime;
	if (ResourceRefreshRemaining <= 0.0f)
	{
		AIFElementalResource* Resource = nullptr;
		if (AIFPlayableCharacter* Character = GetPlayerCharacter()) Resource = Character->FindNearbyResource();
		if (Resource)
		{
			const TCHAR* ElementName = TEXT("UNKNOWN");
			FLinearColor ElementTint(0.88f, 0.88f, 0.88f);
			switch (Resource->GetElement())
			{
			case EIFElement::Ember: ElementName = TEXT("EMBER"); ElementTint = FLinearColor(1.0f, 0.38f, 0.18f); break;
			case EIFElement::Tide: ElementName = TEXT("TIDE"); ElementTint = FLinearColor(0.30f, 0.78f, 1.0f); break;
			case EIFElement::Bloom: ElementName = TEXT("BLOOM"); ElementTint = FLinearColor(0.48f, 1.0f, 0.44f); break;
			case EIFElement::Spark: ElementName = TEXT("SPARK"); ElementTint = FLinearColor(1.0f, 0.86f, 0.28f); break;
			}
			ResourceHintLabel->SetText(FText::FromString(FString::Printf(TEXT("NEAREST ESSENCE  %s"), ElementName)));
			ResourceHintLabel->SetColorAndOpacity(FSlateColor(ElementTint));
		}
		else
		{
			ResourceHintLabel->SetText(FText::FromString(TEXT("NO RESOURCE IN REACH")));
			ResourceHintLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.78f, 0.78f, 0.78f, 0.85f)));
		}
		ResourceRefreshRemaining = 0.25f;
	}
}

FReply UIFMobileHUD::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	const FVector2D Local = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
	const FVector2D Size = InGeometry.GetLocalSize();
	const int32 Pointer = InGestureEvent.GetPointerIndex();
	UE_LOG(LogTemp, Display, TEXT("InfernalFeast touch start pointer=%d local=(%.1f,%.1f) size=(%.1f,%.1f)"),
		Pointer, Local.X, Local.Y, Size.X, Size.Y);
	const bool bInMoveZone = bLeftHandedLayout ? Local.X > Size.X * 0.54f : Local.X < Size.X * 0.46f;
	const bool bInLookZone = bLeftHandedLayout ? Local.X < Size.X * 0.50f : Local.X > Size.X * 0.50f;
	if (bInMoveZone && Local.Y > Size.Y * 0.28f && MovePointer == INDEX_NONE)
	{
		MovePointer = Pointer;
		MoveOrigin = Local;
		MoveInput = FVector2D::ZeroVector;
		return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
	}
	if (bInLookZone && Local.Y < Size.Y * 0.70f && LookPointer == INDEX_NONE)
	{
		LookPointer = Pointer;
		LastLookPosition = Local;
		return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
	}
	return Super::NativeOnTouchStarted(InGeometry, InGestureEvent);
}

FReply UIFMobileHUD::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	const FVector2D Local = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
	const int32 Pointer = InGestureEvent.GetPointerIndex();
	if (Pointer == MovePointer)
	{
		FVector2D Delta = (Local - MoveOrigin) / StickRadius;
		Delta = Delta.GetClampedToMaxSize(1.0f);
		MoveInput = FVector2D(Delta.X, -Delta.Y);
		return FReply::Handled();
	}
	if (Pointer == LookPointer)
	{
		if (AIFPlayableCharacter* Character = GetPlayerCharacter()) Character->ApplyTouchLook(Local - LastLookPosition);
		LastLookPosition = Local;
		return FReply::Handled();
	}
	return Super::NativeOnTouchMoved(InGeometry, InGestureEvent);
}

FReply UIFMobileHUD::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	const int32 Pointer = InGestureEvent.GetPointerIndex();
	if (Pointer == MovePointer)
	{
		MovePointer = INDEX_NONE;
		MoveInput = FVector2D::ZeroVector;
		return FReply::Handled().ReleaseMouseCapture();
	}
	if (Pointer == LookPointer)
	{
		LookPointer = INDEX_NONE;
		return FReply::Handled().ReleaseMouseCapture();
	}
	return Super::NativeOnTouchEnded(InGeometry, InGestureEvent);
}

void UIFMobileHUD::OnLightPressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Light")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->LightAttack(); }
void UIFMobileHUD::OnHeavyPressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Heavy")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->HeavyAttack(); }
void UIFMobileHUD::OnDodgePressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Dodge")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->Dodge(); }
void UIFMobileHUD::OnSprintPressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Sprint")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->StartSprint(); }
void UIFMobileHUD::OnSprintReleased() { if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->StopSprint(); }
void UIFMobileHUD::OnLockPressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Lock")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->ToggleLockOn(); }
void UIFMobileHUD::OnCastPressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Cast")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->CastResource(); }
void UIFMobileHUD::OnConsumePressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Consume")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->ConsumeResource(); }
void UIFMobileHUD::OnCultivatePressed() { UE_LOG(LogTemp, Display, TEXT("InfernalFeast action: Cultivate")); if (AIFPlayableCharacter* C = GetPlayerCharacter()) C->CultivateResource(); }
