// Fill out your copyright notice in the Description page of Project Settings.


#include "EasternAnimInstance.h"
#include "EasternCharacter.h"
#include "../../../../Components/PhysicsMovementEventComponent.h"

UEasternAnimInstance::UEasternAnimInstance()
{
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sprintBeginMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/SprintBegin.SprintBegin'"));
	if (sprintBeginMontage.Succeeded())
		__SprintBeginMontage = sprintBeginMontage.Object;
}

void UEasternAnimInstance::UpdateSprintState()
{
	if (IsValid(__Character) == false)		return;

	__AnimIsSprint = __Character->GetSprintAction();
	__AnimIsMovingSkill = __Character->GetMovingSkillAction();
}

void UEasternAnimInstance::UpdateSprintAnimation()
{
	if (GetCurrentActiveMontage() == __SprintBeginMontage)
	{
		if (GetCharacter()->GetInputMoveAnyKey() == false && Super::GetAnimIsFalling() == false)
			Montage_Stop(0.25f);
	}

	if (__Character && GetAnimSprintRotation() && __Character->GetVelocity().Size() <= 0.f)
	{
		AnimNotify_SprintRotationConfirmFalse();
		// __Character->ViewingCharacterLookUp(GetWorld()->GetDeltaSeconds());	수정 필요함
	}

	else if (__Character && __AnimSprintRotation && __Character->GetMovementComponent()->IsFalling() == false)
	{
		AnimNotify_SprintRotationConfirmFalse();
		__Character->SetSpringArmRotateLimitRange(true);
	}
}

void UEasternAnimInstance::UpdateLandingFinishState()
{
	if (IsValid(__Character) == false)		return;

	SetAnimLandingFinish(__Character->GetLandingFinishState() || Super::GetAnimInteractionEnvironment());
}

void UEasternAnimInstance::AnimNotify_EarlyLanding()
{
	SetAnimLandingMotionSkip(true);
}

void UEasternAnimInstance::AnimNotify_DeferredLanding()
{
	SetAnimLandingMotionSkip(false);
}

void UEasternAnimInstance::AnimNotify_LandingMotionSkip()
{
	SetAnimLandingMotionSkip(false);
}

void UEasternAnimInstance::AnimNotify_SprintFinish()
{
	if (IsValid(__Character) == false)		
		return;

	// Sprint
	{
		if (GetCharacter()->GetInputMoveAnyKey() == false)
			__Character->SetSprintAction(false);
		
		__Character->SetLandingFinishState(true);
	}

	// NonCombat
	{
		// __Character->SetNonCombatState(true);
	}
}

void UEasternAnimInstance::AnimNotify_SprintRotationConfirmTrue()
{
	SetAnimSprintRotation(true);
	__Character->SprintRotationExecution();
}

void UEasternAnimInstance::AnimNotify_SprintRotationConfirmFalse()
{
	SetAnimSprintRotation(false);
	__Character->SprintRotationRelease();
}

void UEasternAnimInstance::AnimNotify_ForwardStepDashConfirmTrue()
{
	__Character->GetPhysicsMovementEventComponent()->SetFrontStepDashConfirm(true);
}

void UEasternAnimInstance::AnimNotify_ForwardStepDashConfirmFalse()
{
	__Character->GetPhysicsMovementEventComponent()->SetFrontStepDashConfirm(false);
}

void UEasternAnimInstance::AnimNotify_RearStepDashConfirmTrue()
{
	__Character->GetPhysicsMovementEventComponent()->SetRearStepDashConfirm(true);
}

void UEasternAnimInstance::AnimNotify_RearStepDashConfirmFalse()
{
	__Character->GetPhysicsMovementEventComponent()->SetRearStepDashConfirm(false);
}

void UEasternAnimInstance::AnimNotify_LeftSideStepDashConfirmTrue()
{
	__Character->GetPhysicsMovementEventComponent()->SetLeftSideStepDashConfirm(true);
}

void UEasternAnimInstance::AnimNotify_LeftSideStepDashConfirmFalse()
{
	__Character->GetPhysicsMovementEventComponent()->SetLeftSideStepDashConfirm(false);
}

void UEasternAnimInstance::AnimNotify_LeftSideStepConfirmTrue()
{
	__Character->GetPhysicsMovementEventComponent()->SetLeftSideStepConfirm(true);
}

void UEasternAnimInstance::AnimNotify_LeftSideStepConfirmFalse()
{
	__Character->GetPhysicsMovementEventComponent()->SetLeftSideStepConfirm(false);
}

void UEasternAnimInstance::AnimNotify_RightSideStepDashConfirmTrue()
{
	__Character->GetPhysicsMovementEventComponent()->SetRightSideStepDashConfirm(true);
}

void UEasternAnimInstance::AnimNotify_RightSideStepDashConfirmFalse()
{
	__Character->GetPhysicsMovementEventComponent()->SetRightSideStepDashConfirm(false);
}

void UEasternAnimInstance::AnimNotify_RightSideStepConfirmTrue()
{
	__Character->GetPhysicsMovementEventComponent()->SetRightSideStepConfirm(true);
}

void UEasternAnimInstance::AnimNotify_RightSideStepConfirmFalse()
{
	__Character->GetPhysicsMovementEventComponent()->SetRightSideStepConfirm(false);
}

void UEasternAnimInstance::PlaySprintBeginMontage()
{
	Super::UpdateMontageMotionCancelTransition(__SprintBeginMontage);

	Super::SetSkillState(ESceneCharacterSkillState::Nothing);
}

void UEasternAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
}

void UEasternAnimInstance::NativeUpdateAnimation(float _DeltaSeconds)
{
	Super::NativeUpdateAnimation(_DeltaSeconds);

	UpdateSprintState();
	UpdateSprintAnimation();
	UpdateLandingFinishState();
}
