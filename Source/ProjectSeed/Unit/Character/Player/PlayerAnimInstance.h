// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneCharacterAnimInstance.h"
#include "PlayerAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UPlayerAnimInstance : public USceneCharacterAnimInstance
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	UPlayerAnimInstance();

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation();

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds);
};
