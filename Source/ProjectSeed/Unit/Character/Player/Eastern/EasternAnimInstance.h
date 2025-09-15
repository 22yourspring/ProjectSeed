// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../PlayerAnimInstance.h"
#include "EasternAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UEasternAnimInstance : public UPlayerAnimInstance
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	UEasternAnimInstance();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	UAnimMontage*				__SprintBeginMontage;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	class AEasternCharacter*	__Character;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__AnimIsMovingSkill = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__AnimIsSprint = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__AnimLandingFinish = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__AnimSprintRotation = false;

public:
	FORCEINLINE void SetAnimInstanceOwner(class AEasternCharacter* _Owner) { __Character = _Owner; }

protected:
	UFUNCTION()
	void AnimNotify_EarlyLanding();
	UFUNCTION()
	void AnimNotify_DeferredLanding();
	UFUNCTION()
	void AnimNotify_LandingMotionSkip();

	UFUNCTION()
	void AnimNotify_SprintFinish();	
	UFUNCTION()
	virtual void AnimNotify_SprintRotationConfirmTrue();
	UFUNCTION()
	void AnimNotify_SprintRotationConfirmFalse();

public:
	// Dash
	UFUNCTION()
	void AnimNotify_ForwardStepDashConfirmTrue();
	UFUNCTION()
	void AnimNotify_ForwardStepDashConfirmFalse();

	UFUNCTION()
	void AnimNotify_RearStepDashConfirmTrue();
	UFUNCTION()
	void AnimNotify_RearStepDashConfirmFalse();

	UFUNCTION()
	void AnimNotify_LeftSideStepDashConfirmTrue();
	UFUNCTION()
	void AnimNotify_LeftSideStepDashConfirmFalse();
	UFUNCTION()
	void AnimNotify_LeftSideStepConfirmTrue();
	UFUNCTION()
	void AnimNotify_LeftSideStepConfirmFalse();

	UFUNCTION()
	void AnimNotify_RightSideStepDashConfirmTrue();
	UFUNCTION()
	void AnimNotify_RightSideStepDashConfirmFalse();
	UFUNCTION()
	void AnimNotify_RightSideStepConfirmTrue();
	UFUNCTION()
	void AnimNotify_RightSideStepConfirmFalse();

public:
	virtual void PlaySprintBeginMontage();								// Shift

public:
	void UpdateSprintState();
	void UpdateSprintAnimation();
	void UpdateLandingFinishState();

private:
	FORCEINLINE void SetAnimLandingFinish(const bool _Value) { __AnimLandingFinish = _Value; }

public:
	FORCEINLINE bool GetAnimSprintRotation() { return __AnimSprintRotation; }
	FORCEINLINE void SetAnimSprintRotation(const bool _Value) { __AnimSprintRotation = _Value; }

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation();

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds);

};
