// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "UObject/Interface.h"
#include "DamageableInterface.generated.h"

/**
 * 
 */
UINTERFACE(BlueprintType)
class PROJECTSEED_API UDamageableInterface : public UInterface
{
	GENERATED_BODY()
};

class PROJECTSEED_API IDamageableInterface
{
	GENERATED_BODY()

public:
    // UFUNCTION(BlueprintCallable, Category = "Damage")
	virtual void ApplyDamage(FVector _ImmpactLocation, float _DamageAmount) = 0;
	
	// Navtive C++ implementation
	// void ApplyDamage_Implementation(FVector _ImmpactLocation, float _DamageAmount);
};