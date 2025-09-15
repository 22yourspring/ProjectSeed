// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "../Components/InverseKinematicsComponent.h"
#include "Animation/AnimInstance.h"
#include "InverseKinematicsAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UInverseKinematicsAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	UInverseKinematicsAnimInstance();

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "IKFoot Value", meta = (AllowPrivateAccess = true))
	FVector		__AnimLeftFootOffset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "IKFoot Value", meta = (AllowPrivateAccess = true))
	FVector		__AnimRightFootOffset;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "IKFoot Value", meta = (AllowPrivateAccess = true))
	FVector		__AnimHipPelvisOffset;

	FVector		__AnimLeftDestination;
	FVector		__AnimRightDestination;
	FVector		__AnimHipDestination;

	float		__AnimLerpVelocity = 7.f;

protected:
	//! IK Component Ref 
	UPROPERTY()
	class UInverseKinematicsComponent* __InverseKinematicsReference;

	//! IK Component Animvalue struct
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "IKFoot Value", meta = (AllowPrivateAccess = true))
	F__IK_AnimationValue		__InverseKinematicsAnimationValue;

private:
	FVector		__AnimCurrLocation;
	FVector		__AnimPrevLocation;

private:
	FORCEINLINE void	SetCurrLocation(const FVector _Location) { __AnimCurrLocation = _Location; }
	FORCEINLINE FVector	GetCurrLocation() const { return __AnimCurrLocation; }

	FORCEINLINE void	SetPrevLocation(const FVector _Location) { __AnimPrevLocation = _Location; }
	FORCEINLINE FVector	GetPrevLocation() const { return __AnimPrevLocation; }

private:
	inline void RenewalLocation();

protected:
	inline bool	isPhysicsMoving();

private:
	FVector GetOffsetLineTraceRaycast(const FVector _FootLocation, const FVector _RootLocation, const float _UpRayCastRage, const float _DownRayCastRage) const;

private:
	inline void CalculateIKOffset(const class ASceneUnit* _Character);
	inline void InitializeIKOffset();
	inline void UpdateEffectorLerpTransform();
	inline void AnimationResourceOffset(const float _Value);

private:
	//! IK Component Init
	void Initialize_IK_Referance();

	//! IK Component Tick
	void Renew_IK_AnimationValue();
	void Init_IK_AnimationValue();

private:
	inline void UpdateInverseKinematics();

private:
	inline void UpdateInverseKinematicsTransform();
	inline void UpdateInverseKinematicsRotation();

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation();

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(const float _DeltaSeconds);

};
