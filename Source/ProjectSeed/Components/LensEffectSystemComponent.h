// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/ActorComponent.h"
#include "../LensSystemPattern/PerlinNoiseShakeSystemPattern.h"
#include "../LensSystemPattern/HitDamageShakeSystemPattern.h"
#include "../LensSystemPattern/SinePulseShakeSystemPattern.h"
#include "../SystemData/LensEffectSystemPattern.h"

#include "LensEffectSystemComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSEED_API ULensEffectSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULensEffectSystemComponent();

private:
	// Camera shake pattern
	UPROPERTY(EditAnywhere, Category = "PerlinNoiseShakeSystemPatternComponent")
	TSubclassOf<UPerlinNoiseShakeSystemPattern>		__PerlinNoiseShakeSystemPatternClass;
	
	UPROPERTY(EditAnywhere, Category = "HitDamageShakeSystemPatternComponent")
	TSubclassOf<UHitDamageShakeSystemPattern>		__HitDamageShakeSystemPatternClass;

	UPROPERTY(EditAnywhere, Category = "SinePulseShakeSystemPatternComponent")
	TSubclassOf<USinePulseShakeSystemPattern>		__SinePulseShakeSystemPatternClass;

	// Camera shake instance
	UPerlinNoiseShakeSystemPattern*					__PerlinNoiseShakeSystemPattern;
	UHitDamageShakeSystemPattern*					__HitDamageShakeSystemPattern;
	USinePulseShakeSystemPattern*					__SinePulseShakeSystemPattern;

public:
	void TriggerLensEngineSystem(ELensEffectSystemPattern _Pattern);

private:
	void PerlinNoiseShakePattern();
	void HitDamageShakePattern();
	void SinePulseShakePattern();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
