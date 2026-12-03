#pragma once

#include "CoreMinimal.h"
#include "IFElementTypes.generated.h"

UENUM(BlueprintType)
enum class EIFElement : uint8
{
	Ember,
	Tide,
	Bloom,
	Spark
};

UENUM(BlueprintType)
enum class EIFReactionKind : uint8
{
	Wildfire,
	ConductiveArc,
	RootSnare,
	SteamBurst,
	VolatileBurst
};

USTRUCT(BlueprintType)
struct FElementReactionRule
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category="Reaction")
	EIFElement First = EIFElement::Ember;

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category="Reaction")
	EIFElement Second = EIFElement::Tide;

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category="Reaction")
	EIFReactionKind Kind = EIFReactionKind::SteamBurst;

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category="Reaction", meta=(ClampMin="0"))
	float Damage = 12.0f;

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category="Reaction", meta=(ClampMin="0"))
	float Radius = 300.0f;

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category="Reaction", meta=(ClampMin="0"))
	float StunSeconds = 0.3f;

	UPROPERTY(EditAnywhere, Config, BlueprintReadOnly, Category="Reaction", meta=(ClampMin="0"))
	float PlayerHeal = 0.0f;
};
