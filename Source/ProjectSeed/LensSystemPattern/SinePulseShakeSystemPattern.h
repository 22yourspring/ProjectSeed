// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "LegacyCameraShake.h"
#include "SinePulseShakeSystemPattern.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API USinePulseShakeSystemPattern : public ULegacyCameraShake
{
	GENERATED_BODY()

public:
	USinePulseShakeSystemPattern();

private:
	FORCEINLINE void SinePulseRandomMake();
};
