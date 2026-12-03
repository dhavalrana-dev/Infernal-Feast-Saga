#pragma once

#include "CoreMinimal.h"
#include "IFElementTypes.h"
#include "UObject/Object.h"
#include "IFElementReactionSettings.generated.h"

UCLASS(Config=Game, DefaultConfig)
class INFERNALFEAST_API UIFElementReactionSettings : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Config, EditDefaultsOnly, Category="Reactions")
	TArray<FElementReactionRule> ReactionRules;

	const FElementReactionRule* FindReaction(EIFElement First, EIFElement Second) const;
};
