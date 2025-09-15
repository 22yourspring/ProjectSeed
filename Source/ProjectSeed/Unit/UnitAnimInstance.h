// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../Components/InverseKinematicsComponent.h"
#include "InverseKinematicsAnimInstance.h"
#include "UnitAnimInstance.generated.h"

/**
 *
 */
UENUM(BlueprintType)
enum class ESprintPose : uint8
{
	Fly				UMETA(DisplayName = "Flying"),
	ButterFly1		UMETA(DisplayName = "ButterFly1"),
	ButterFly2		UMETA(DisplayName = "ButterFly2"),
	ButterFly3		UMETA(DisplayName = "ButterFly3"),
	ButterFly4		UMETA(DisplayName = "ButterFly4"),
	JumpCancle		UMETA(DisplayName = "JumpCancle"),
	SimpleJump		UMETA(DisplayName = "SimpleJump"),
};

UCLASS()
class PROJECTSEED_API UUnitAnimInstance : public UInverseKinematicsAnimInstance
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	UUnitAnimInstance();

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float		__AnimMovementDirection;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float		__AnimMovementVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimIsFalling;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	bool		__AnimIsLandingMotionSkip;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimIsAimOffset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	FRotator	__AnimSpringArmRotation;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	float		__AnimViewAngle;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimMoveForward;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimMoveRear;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimMoveLeft;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimMoveRight;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimMoveAnyKey;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	ESprintPose	__AnimSprintPose = ESprintPose::Fly;

public:
	FORCEINLINE float		GetAnimMovementDirection() const { return __AnimMovementDirection; }
	FORCEINLINE void		SetAnimMovementDirection(float _Value) { __AnimMovementDirection = _Value; }
	
	FORCEINLINE float		GetAnimMovementVelocity() const { return __AnimMovementVelocity; }
	FORCEINLINE void		SetAnimMovementVelocity(const float _Value) { __AnimMovementVelocity = _Value; }
	
	FORCEINLINE bool		GetAnimIsFalling() const { return __AnimIsFalling; }
	FORCEINLINE void		SetAnimIsFalling(const bool _Value) { __AnimIsFalling = _Value; }

	FORCEINLINE bool		GetAnimLandingMotionSkip() const { return __AnimIsLandingMotionSkip; }
	FORCEINLINE void		SetAnimLandingMotionSkip(const bool _Value) { __AnimIsLandingMotionSkip = _Value; }

	FORCEINLINE bool		GetAnimIsAimOffset() const { return __AnimIsAimOffset; }
	FORCEINLINE void		SetAnimIsAimOffset(const bool _Value) { __AnimIsAimOffset = _Value; }

	FORCEINLINE FRotator	GetAnimSpringArmRotation() const { return __AnimSpringArmRotation; }
	FORCEINLINE void		SetAnimSpringArmRotation(const FRotator& _Value) { __AnimSpringArmRotation = _Value; }
	
	FORCEINLINE float		GetAnimViewAngle() const { return __AnimViewAngle; }
	FORCEINLINE void		SetAnimViewAngle(const float _Value) { __AnimViewAngle = _Value; }

protected:
	FORCEINLINE bool		GetAnimMoveAnyKey() const { return __AnimMoveAnyKey; }
	FORCEINLINE void		SetAnimMoveAnyKey(const bool _Value) { __AnimMoveAnyKey = _Value; }

	FORCEINLINE bool		GetAnimMoveForward() const { return __AnimMoveForward; }
	FORCEINLINE void		SetAnimMoveForward(const bool _Value) { __AnimMoveForward = _Value; }

	FORCEINLINE bool		GetAnimMoveRear() const { return __AnimMoveRear; }
	FORCEINLINE void		SetAnimMoveRear(const bool _Value) { __AnimMoveRear = _Value; }

	FORCEINLINE bool		GetAnimMoveLeft() const { return __AnimMoveLeft; }
	FORCEINLINE void		SetAnimMoveLeft(const bool _Value) { __AnimMoveLeft = _Value; }

	FORCEINLINE bool		GetAnimMoveRight() const { return __AnimMoveRight; }
	FORCEINLINE void		SetAnimMoveRight(const bool _Value) { __AnimMoveRight = _Value; }

private:
	void	CalculateMovementDirection(class ASceneUnit* Character);
	void	UpdateCharacterInform();

public:
	class ASceneUnit* GetCharacter();
	void	AimOffsetUpdate();

public:
	FORCEINLINE ESprintPose GetAnimSprintPose() const { return __AnimSprintPose; }
	FORCEINLINE void SetAnimSprintPose(const ESprintPose _Pose) { __AnimSprintPose = _Pose; }

public:
	void UpdateSprintPose();

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation();

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds);

};
