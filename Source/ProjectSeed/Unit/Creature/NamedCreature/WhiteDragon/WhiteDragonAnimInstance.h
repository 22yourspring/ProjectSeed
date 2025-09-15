// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneNamedCreatureAnimInstance.h"
#include "WhiteDragonAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UWhiteDragonAnimInstance : public USceneNamedCreatureAnimInstance
{
	GENERATED_BODY()

	UWhiteDragonAnimInstance();

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	EWhiteDragonAnimationList	__AnimationMontageList;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	UAnimMontage*				__AnimationMontage;



	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	bool						__IsAirPattern;

	uint32						__AnimIndex;

public:
	virtual void SetAnimStateType(EBehaviorDistanceType _Type) override;

public:
	FORCEINLINE EWhiteDragonAnimationList GetAnimationList() const { return __AnimationMontageList; }
	FORCEINLINE void SetAnimationList(const EWhiteDragonAnimationList _AnimationList) { __AnimationMontageList = _AnimationList; }

	FORCEINLINE bool GetIsAirPattern() const { return __IsAirPattern; }
	FORCEINLINE void SetIsAirPattern(const bool _IsAir) { __IsAirPattern = _IsAir; }

	FORCEINLINE uint32 GetAnimIndex() const { return __AnimIndex; }
	FORCEINLINE void SetAnimIndex(const uint32 _Index) { __AnimIndex = _Index; }

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation() override;

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds) override;
};
