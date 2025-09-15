// Fill out your copyright notice in the Description page of Project Settings.


#include "UnitAnimInstance.h"
#include "SceneUnit.h"

UUnitAnimInstance::UUnitAnimInstance()
{
}

ASceneUnit* UUnitAnimInstance::GetCharacter()
{
	return Cast<ASceneUnit>(TryGetPawnOwner());
}

void UUnitAnimInstance::AimOffsetUpdate()
{
	SetAnimIsAimOffset(GetCharacter()->GetAimOffset());

	SetAnimSpringArmRotation(GetCharacter()->ModifySpringArmInitRotation(GetCharacter()->GetUnitSpringArmComponent()->GetRelativeRotation()));
	__AnimSpringArmRotation.Normalize();

	float Destination = GetCharacter()->GetViewAngle() * 40.f;
	SetAnimViewAngle(FMath::Lerp(__AnimViewAngle, Destination, 5.f * GetWorld()->GetDeltaSeconds()));

	// UE_LOG(LogTemp, Log, TEXT("SArm Yaw : %f\t SArm Pitch : %f\t SArm Roll : %f"), __SpringArm.Yaw, __SpringArm.Pitch, __SpringArm.Roll);
}

void UUnitAnimInstance::UpdateSprintPose()
{
	SetAnimSprintPose(static_cast<ESprintPose>(FMath::RandRange(0, 6)));
}

void UUnitAnimInstance::CalculateMovementDirection(ASceneUnit* Character)
{
	switch (Character->GetSceneUnitDirectionState())
	{
	case EUnitDirectionState::NoneMove:
		SetAnimMovementDirection(0.f);
		break;
	case EUnitDirectionState::Forward:
		SetAnimMovementDirection(0.f);
		break;
	case EUnitDirectionState::ForwardRight:
		SetAnimMovementDirection(45.f);
		break;
	case EUnitDirectionState::Right:
		SetAnimMovementDirection(90.f);
		break;
	case EUnitDirectionState::RearRight:
		SetAnimMovementDirection(135.f);
		break;
	case EUnitDirectionState::Rear:
		SetAnimMovementDirection(-180.f);
		break;
	case EUnitDirectionState::RearLeft:
		SetAnimMovementDirection(-135.f);
		break;
	case EUnitDirectionState::Left:
		SetAnimMovementDirection(-90.f);
		break;
	case EUnitDirectionState::ForwardLeft:
		SetAnimMovementDirection(-45.f);
		break;
	}
}

void UUnitAnimInstance::UpdateCharacterInform()
{
	ASceneUnit* Character = GetCharacter();

	if (IsValid(Character))
	{
		// Animation
		{
			SetAnimMovementVelocity(Character->GetVelocity().Size());
			SetAnimIsFalling(Character->GetMovementComponent()->IsFalling());

			// UE_LOG(LogTemp, Log, TEXT("Velocity : %f"), __MovementVelocity);

			// AimOffset
			AimOffsetUpdate();

			// Movement
			CalculateMovementDirection(Character);

			// Forward Key State
			SetAnimMoveForward(Character->GetInputMoveForward());
			SetAnimMoveRear(Character->GetInputMoveRear());
			SetAnimMoveLeft(Character->GetInputMoveLeft());
			SetAnimMoveRight(Character->GetInputMoveRight());
			SetAnimMoveAnyKey(Character->GetInputMoveAnyKey());
		}
	}
}

void UUnitAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

}

void UUnitAnimInstance::NativeUpdateAnimation(float _DeltaSeconds)
{
	Super::NativeUpdateAnimation(_DeltaSeconds);

	UpdateCharacterInform();
}
