// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../UnitAnimInstance.h"
#include "../../SystemData/CreatureDetailInformation.h"
#include "../../SystemData/SystemHelpers.h"
#include "SceneCreatureAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API USceneCreatureAnimInstance : public UUnitAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void SetAnimStateType(EBehaviorDistanceType _Type) PURE_VIRTUAL(USceneCreatureAnimInstance::SetAnimStateType);

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation() override;

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds) override;
};
