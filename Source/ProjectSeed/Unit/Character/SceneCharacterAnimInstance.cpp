// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneCharacterAnimInstance.h"
#include "SceneCharacter.h"
#include "../SceneUnit.h"

USceneCharacterAnimInstance::USceneCharacterAnimInstance()
{
	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackDownMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Down.Down'"));
	if (feedbackDownMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Down, feedbackDownMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackGroggyMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Groggy.Groggy'"));
	if (feedbackGroggyMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Groggy, feedbackGroggyMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackKnockbackMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Knockback.Knockback'"));
	if (feedbackKnockbackMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Knockback, feedbackKnockbackMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackMidAirMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/MidAir.MidAir'"));
	if (feedbackMidAirMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::MidAir, feedbackMidAirMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackStunMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Stun.Stun'"));
	if (feedbackStunMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Stun, feedbackStunMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackDamageMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Damage.Damage'"));
	if (feedbackDamageMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Damage, feedbackDamageMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackBossKnockbackMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/BossKnockback.BossKnockback'"));
	if (feedbackBossKnockbackMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::BossKnockback, feedbackBossKnockbackMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackTripleKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/TripleKick.TripleKick'"));
	if (feedbackTripleKickMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::TripleKick, feedbackTripleKickMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackViolencePunchMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/ViolencePunch.ViolencePunch'"));
	if (feedbackViolencePunchMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::ViolencePunch, feedbackViolencePunchMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackSubdueMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Subdue.Subdue'"));
	if (feedbackSubdueMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Subdue, feedbackSubdueMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackSubdueMultiHitMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/SubdueMultiHit.SubdueMultiHit'"));
	if (feedbackSubdueMultiHitMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::SubdueMultiHit, feedbackSubdueMultiHitMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackSubdueFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/SubdueFinish.SubdueFinish'"));
	if (feedbackSubdueFinishMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::SubdueFinish, feedbackSubdueFinishMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackArmbarMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Armbar.Armbar'"));
	if (feedbackArmbarMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Armbar, feedbackArmbarMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackChokeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Choke.Choke'"));
	if (feedbackChokeMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Choke, feedbackChokeMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackPopupAirMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/PopupAir.PopupAir'"));
	if (feedbackPopupAirMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::PopupAir, feedbackPopupAirMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackDeadMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Dead.Dead'"));
	if (feedbackDeadMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Dead, feedbackDeadMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackCaptureMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Capture.Capture'"));
	if (feedbackCaptureMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Capture, feedbackCaptureMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackAscensionMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Ascension.Ascension'"));
	if (feedbackAscensionMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Ascension, feedbackAscensionMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackCrashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/Crash.Crash'"));
	if (feedbackCrashMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::Crash, feedbackCrashMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackAerialKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/AerialKick.AerialKick'"));
	if (feedbackAerialKickMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::AerialKick, feedbackAerialKickMontage.Object);
	
	static ConstructorHelpers::FObjectFinder<UAnimMontage> feedbackSkyKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/FeedBack/SkyKick.SkyKick'"));
	if (feedbackSkyKickMontage.Succeeded())
		__FeedBackMontage.Emplace(EFeedBackAnimationList::SkyKick, feedbackSkyKickMontage.Object);
}

void USceneCharacterAnimInstance::AnimNotify_Movement()
{
	if (Super::GetAnimMoveAnyKey())
	{
		SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
		SetSkillState(ESceneCharacterSkillState::Nothing);
	}
}

void USceneCharacterAnimInstance::UpdateMontageMotionCancelTransition(UAnimMontage* _AnimMontage, const float _MontageBlendingTime)
{
	Super::Montage_Stop(_MontageBlendingTime, __PrevEnableMontage);

	if (__PrevEnableMontage == _AnimMontage)
		Super::InitializeAnimation();

	__PrevEnableMontage = _AnimMontage;

	if (_AnimMontage)
		Super::Montage_Play(_AnimMontage);
}

void USceneCharacterAnimInstance::AnimMontage(const FName _SectionName, UAnimMontage* _AnimMontage, const float _MontageBlendingTime, bool _ForceUninitialzed)
{
	static FName PrevSectionName;

	if (_ForceUninitialzed && (__PrevEnableMontage == _AnimMontage && PrevSectionName == _SectionName))
		Super::InitializeAnimation();

	Super::Montage_Stop(_MontageBlendingTime, __PrevEnableMontage);
	Super::Montage_Play(_AnimMontage);

	__PrevEnableMontage = _AnimMontage;
	PrevSectionName = _SectionName;
}

void USceneCharacterAnimInstance::AnimMontageJumpToSection(const FName _SectionName, UAnimMontage* _AnimMontage, const float _MontageBlendingTime, bool _ForceUninitialzed)
{
	AnimMontage(_SectionName, _AnimMontage, _MontageBlendingTime, _ForceUninitialzed);

	Super::Montage_JumpToSection(_SectionName, _AnimMontage);
}

void USceneCharacterAnimInstance::AnimMontageJumpToSection(const FName _SectionName, const int32 _SectionIndex, UAnimMontage* _AnimMontage, const float _MontageBlendingTime, bool _ForceUninitialzed)
{
	AnimMontage(_SectionName, _AnimMontage, _MontageBlendingTime, _ForceUninitialzed);

	Super::Montage_JumpToSection(GetMontageSectionName(_SectionName, _SectionIndex), _AnimMontage);
}

FName USceneCharacterAnimInstance::GetMontageSectionName(const FName _SectionName, const int32 _SectionIndex)
{
	return FName(*_SectionName.ToString() + FString::FromInt(_SectionIndex));
}

void USceneCharacterAnimInstance::CharacterConfirm()
{
	UpdateSkillState();

	UpdateCombatState();

	UpdateGroundInteraction();

	UpdateInjured();
}

void USceneCharacterAnimInstance::UpdateSkillState()
{
	if (!IsValid(__Character))		return;

	switch (__SkillState)
	{
	case ESceneCharacterSkillState::FullBodyUnmovable:
		__Character->SetMovableState(false);
		__Character->SetActionCamLock(true);
		break;
	case ESceneCharacterSkillState::FullBodyMovable:
	case ESceneCharacterSkillState::UpperBodyMovable:
	case ESceneCharacterSkillState::Nothing:
		__Character->SetMovableState(true);
		__Character->SetActionCamLock(false);
		break;
	default:
		break;
	}
}

void USceneCharacterAnimInstance::UpdateGroundInteraction()
{
	if (Super::GetAnimMovementVelocity() <= 10.f && Super::GetAnimIsFalling() == false)
		SetAnimInteractionEnvironment(true);

	else
		SetAnimInteractionEnvironment(false);
}

void USceneCharacterAnimInstance::UpdateCombatState()
{
	if (!IsValid(__Character))		return;

	SetAnimNonCombatState(__Character->GetNonCombatState());
}

void USceneCharacterAnimInstance::UpdateInjured()
{
	if (!IsValid(__Character))		return;

	__AnimInjured = __Character->GetInjured();
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackLowLeftMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackLowLeft"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackLowRightMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackLowRight"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackMidLeftMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackMidLeft"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackMidRightMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackMidRight"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackTopLeftMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackTopLeft"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackTopRightMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackTopRight"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackLoopingMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackLooping"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownBackFinishMontage()
{
	AnimMontageJumpToSection(TEXT("DownBackFinish"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownFrontMontage()
{
	AnimMontageJumpToSection(TEXT("DownFront"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownFrontLoopingMontage()
{
	AnimMontageJumpToSection(TEXT("DownFrontLooping"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDownFrontFinishMontage()
{
	AnimMontageJumpToSection(TEXT("DownFrontFinish"), __FeedBackMontage[EFeedBackAnimationList::Down]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackGroggyBackMontage()
{
	AnimMontageJumpToSection(TEXT("GroggyBack"), __FeedBackMontage[EFeedBackAnimationList::Groggy]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackGroggyFrontMontage()
{
	AnimMontageJumpToSection(TEXT("GroggyFront"), __FeedBackMontage[EFeedBackAnimationList::Groggy]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackGroggyFromDownFrontMontage()
{
	AnimMontageJumpToSection(TEXT("GroggyFromDownFront"), __FeedBackMontage[EFeedBackAnimationList::Groggy]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackGroggyFromBounceMontage()
{
	AnimMontageJumpToSection(TEXT("GroggyFromBounce"), __FeedBackMontage[EFeedBackAnimationList::Groggy]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackGroggyLoopingMontage()
{
	AnimMontageJumpToSection(TEXT("GroggyLooping"), __FeedBackMontage[EFeedBackAnimationList::Groggy]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackGroggyFinishMontage()
{
	AnimMontageJumpToSection(TEXT("GroggyFinish"), __FeedBackMontage[EFeedBackAnimationList::Groggy]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackKnockbackToFrontDownBackMontage()
{
	AnimMontageJumpToSection(TEXT("KnockbackToFrontDownBack"), __FeedBackMontage[EFeedBackAnimationList::Knockback]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackKnockbackToFrontDownFrontMontage()
{
	AnimMontageJumpToSection(TEXT("KnockbackToFrontDownFront"), __FeedBackMontage[EFeedBackAnimationList::Knockback]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackKnockbackToGroggyBackMontage()
{
	AnimMontageJumpToSection(TEXT("KnockbackToGroggyBack"), __FeedBackMontage[EFeedBackAnimationList::Knockback]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackKnockbackToGroggyFrontMontage()
{
	AnimMontageJumpToSection(TEXT("KnockbackToGroggyFront"), __FeedBackMontage[EFeedBackAnimationList::Knockback]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackKnockbackFinishMontage()
{
	AnimMontageJumpToSection(TEXT("KnockbackFinish"), __FeedBackMontage[EFeedBackAnimationList::Knockback]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackMidAirFromUpperSlashMontage()
{
	AnimMontageJumpToSection(TEXT("MidAirFromUpperSlash"), __FeedBackMontage[EFeedBackAnimationList::MidAir]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackMidAirFromUpperKickMontage()
{
	AnimMontageJumpToSection(TEXT("MidAirFromUpperKick"), __FeedBackMontage[EFeedBackAnimationList::MidAir]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackStunMontage()
{
	AnimMontageJumpToSection(TEXT("Stun"), __FeedBackMontage[EFeedBackAnimationList::Stun]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackStunLoopingMontage()
{
	AnimMontageJumpToSection(TEXT("StunLooping"), __FeedBackMontage[EFeedBackAnimationList::Stun]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDamageFrontMontage()
{
	AnimMontageJumpToSection(TEXT("DamageFront"), __FeedBackMontage[EFeedBackAnimationList::Damage]);

	SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDamageBackMontage()
{
	AnimMontageJumpToSection(TEXT("DamageBack"), __FeedBackMontage[EFeedBackAnimationList::Damage]);

	SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void USceneCharacterAnimInstance::PlayFeedbackBossKnockbackMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::BossKnockback]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackTripleKickMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::TripleKick]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackViolencePunchMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::ViolencePunch]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackGroundSubdueMontage()
{
	AnimMontageJumpToSection(TEXT("GroundSubdue"), __FeedBackMontage[EFeedBackAnimationList::Subdue]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackFlySubdueMontage()
{
	AnimMontageJumpToSection(TEXT("FlySubdue"), __FeedBackMontage[EFeedBackAnimationList::Subdue]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackSubdueLoopingMontage()
{
	AnimMontageJumpToSection(TEXT("SubdueLooping"), __FeedBackMontage[EFeedBackAnimationList::Subdue]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackHeadButtingMontage()
{
	AnimMontageJumpToSection(TEXT("HeadButting"), __FeedBackMontage[EFeedBackAnimationList::Subdue]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackFistMontage()
{
	AnimMontageJumpToSection(TEXT("Fist"), __FeedBackMontage[EFeedBackAnimationList::Subdue]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackAssaultMontage()
{
	AnimMontageJumpToSection(TEXT("Assault"), __FeedBackMontage[EFeedBackAnimationList::Subdue]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackSubdueMultiHitMontage(uint32 _HitSequenceIndex)
{
	AnimMontageJumpToSection(TEXT("SubdueMultiHit"), _HitSequenceIndex, __FeedBackMontage[EFeedBackAnimationList::SubdueMultiHit]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackSubdueFinishMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::SubdueFinish]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackArmbarMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::Armbar]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackChokeMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::Choke]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackPopupAirToDownFrontMontage()
{
	AnimMontageJumpToSection(TEXT("PopupAirToDownFront0"), FMath::RandRange(0, 2), __FeedBackMontage[EFeedBackAnimationList::PopupAir]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDeadDownBackMontage()
{
	AnimMontageJumpToSection(TEXT("DeadDownBack"), __FeedBackMontage[EFeedBackAnimationList::Dead]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDeadDownFrontMontage()
{
	AnimMontageJumpToSection(TEXT("DeadDownFront"), __FeedBackMontage[EFeedBackAnimationList::Dead]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDeadKneeMontage()
{
	AnimMontageJumpToSection(TEXT("DeadKnee"), __FeedBackMontage[EFeedBackAnimationList::Dead]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackDeadMountMontage()
{
	AnimMontageJumpToSection(TEXT("DeadMount"), __FeedBackMontage[EFeedBackAnimationList::Dead]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackCaptureMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::Capture]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackAscensionMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::Ascension]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackCrashMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::Crash]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackAerialKickMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::AerialKick]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::PlayFeedbackSkyKickMontage()
{
	UpdateMontageMotionCancelTransition(__FeedBackMontage[EFeedBackAnimationList::SkyKick]);

	SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void USceneCharacterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	__Character = Cast<ASceneCharacter>(TryGetPawnOwner());
	__SkillState = ESceneCharacterSkillState::Nothing;
}

void USceneCharacterAnimInstance::NativeUpdateAnimation(float _DeltaSeconds)
{
	Super::NativeUpdateAnimation(_DeltaSeconds);

	CharacterConfirm();
}
