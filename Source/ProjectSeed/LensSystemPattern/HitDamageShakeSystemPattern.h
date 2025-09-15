// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "LegacyCameraShake.h"
#include "HitDamageShakeSystemPattern.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UHitDamageShakeSystemPattern : public ULegacyCameraShake
{
	GENERATED_BODY()

public:
	UHitDamageShakeSystemPattern();

private:
	FORCEINLINE void HitDamagePulseMake();
};
