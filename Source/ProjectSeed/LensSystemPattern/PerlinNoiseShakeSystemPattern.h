// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "LegacyCameraShake.h"
#include "PerlinNoiseShakeSystemPattern.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UPerlinNoiseShakeSystemPattern : public ULegacyCameraShake
{
	GENERATED_BODY()
	
public:
	UPerlinNoiseShakeSystemPattern();

private:
	FORCEINLINE void PerlinNoiseRandomMake();
};
