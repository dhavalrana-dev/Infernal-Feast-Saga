#include "IFElementReactionSettings.h"

const FElementReactionRule* UIFElementReactionSettings::FindReaction(EIFElement First, EIFElement Second) const
{
	return ReactionRules.FindByPredicate([First, Second](const FElementReactionRule& Rule)
	{
		return (Rule.First == First && Rule.Second == Second) || (Rule.First == Second && Rule.Second == First);
	});
}
