#pragma once

#include "CoreMinimal.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

namespace IFGraybox
{
	/** Project material exposing "Color" and "EmissiveStrength"; created by Scripts/Editor/CreateGrayboxMaterial.py. */
	inline UMaterialInterface* FindColorMaterial()
	{
		// Call only from a constructor: ConstructorHelpers asserts outside one.
		static ConstructorHelpers::FObjectFinderOptional<UMaterialInterface> Finder(
			TEXT("/Game/Materials/M_GrayboxColor.M_GrayboxColor"));
		return Finder.Get();
	}
}
