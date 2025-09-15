// Fill out your copyright notice in the Description page of Project Settings.


#include "BladeMaster.h"
#include "../AnimInstance/BladeMasterAnimInstance.h"
#include "../../../../../SystemData/ClassDetailInformation.h"
#include "../../../../../Components/SceneEnabledSkillSequenceComponent.h"
#include "../../../../../Components/SceneSkillTimeManagerComponent.h"
#include "../../../../../Components/PhysicsMovementEventComponent.h"
#include "../../../../../Components/SocketComponent.h"
#include "../../../../../Components/StatusAssistComponent.h"
#include "../../../../../SocketMount/SocketMountItem.h"
#include "../../../../SceneUnitState/SystemCCEffect.h"
#include "../../../../../FXSystemEffect/FXParticlePoolingSubsystem.h"
#include "../../../../../FXSystemEffect/FXSystemEffect.h"

// Sets default values
ABladeMaster::ABladeMaster()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// AnimaInstance
	{
		static ConstructorHelpers::FClassFinder<UAnimInstance>	AnimAsset(TEXT("/Script/Engine.AnimBlueprint'/Game/Unit/Character/Player/Eastern/BladeMaster/ABP_Animation.ABP_Animation_C'"));
		if (AnimAsset.Succeeded())
			Super::GetMesh()->SetAnimInstanceClass(AnimAsset.Class);
	}

	Super::SetClassType(EClassInform::BladeMaster);
}

void ABladeMaster::CharacterMovementLock()
{
	switch (__AnimInstance->GetSkillState())
	{
	case ESceneCharacterSkillState::FullBodyUnmovable:
		Super::SetSprintAction(false);
		//	Super::SetAimOffset(true);
		Super::SetMovement(false);
		break;
	case ESceneCharacterSkillState::FullBodyMovable:
	case ESceneCharacterSkillState::UpperBodyMovable:
	case ESceneCharacterSkillState::Nothing:
		Super::SetMovement(true);
		// 		Super::SetAimOffset(false);
	default:
		break;
	}
}

void ABladeMaster::DamageableAttack()
{
	if (Super::__IsAIAttacking)
		return;

	switch (static_cast<EBladeMasterAnimationList>(FMath::RandRange(static_cast<int32>(EBladeMasterAnimationList::BlockingStandard), static_cast<int32>(EBladeMasterAnimationList::Count) - 1)))
	{
	case EBladeMasterAnimationList::BlockingStandard:
		BlockingStandard();
		break;
	case EBladeMasterAnimationList::LegSlash:
		LegSlash();
		break;
	case EBladeMasterAnimationList::RushStandard:
		RushStandard();
		break;
	case EBladeMasterAnimationList::RushStandardFinish:
		break;
	case EBladeMasterAnimationList::RushHideblade:
		RushHideblade();
		break;
	case EBladeMasterAnimationList::RushHidebladeFinish:
		break;
	case EBladeMasterAnimationList::TurningStrike:
		TurningStrike();
		break;
	case EBladeMasterAnimationList::SixComboSlash:
		SixComboSlash();
		break;
	case EBladeMasterAnimationList::SixComboSlashFinish:
		break;
	case EBladeMasterAnimationList::CounterSlash:
		CounterSlash();
		break;
	case EBladeMasterAnimationList::MachSlash:
		MachSlash();
		break;
	case EBladeMasterAnimationList::DownBlocking:
		DownBlocking();
		break;
	case EBladeMasterAnimationList::SequenceAttack:
		SequenceAttack();
		break;
	case EBladeMasterAnimationList::SequenceAttack0:
		SequenceAttack0();
		break;
	case EBladeMasterAnimationList::SequenceAttack1:
		SequenceAttack1();
		break;
	case EBladeMasterAnimationList::SequenceAttack2:
		SequenceAttack2();
		break;
	case EBladeMasterAnimationList::Hack:
		Hack();
		break;
	case EBladeMasterAnimationList::HackFinish:
		break;
	case EBladeMasterAnimationList::TakeWing:
		TakeWing();
		break;
	case EBladeMasterAnimationList::Ascension:
		Ascension();
		break;
	case EBladeMasterAnimationList::Batto:
		Batto();
		break;
	case EBladeMasterAnimationList::BodyBladeUnity:
		BodyBladeUnity();
		break;
	case EBladeMasterAnimationList::BodyBladeUnityFinish:
		break;
	case EBladeMasterAnimationList::Stab:
		Stab();
		break;
	case EBladeMasterAnimationList::MidAirFiveComboSlash:
		MidAirFiveComboSlash();
		break;
	case EBladeMasterAnimationList::Crash:
		Crash();
		break;
	case EBladeMasterAnimationList::LightningSmash:
		LightningSmash();
		break;
	case EBladeMasterAnimationList::LightningSmashFinish:
		break;
	case EBladeMasterAnimationList::VitalSlash:
		VitalSlash();
		break;
	case EBladeMasterAnimationList::CounterAttack_L:
		CounterAttack_L();
		break;
	case EBladeMasterAnimationList::CounterAttack_R:
		CounterAttack_R();
		break;
	case EBladeMasterAnimationList::UpperSlash:
		UpperSlash();
		break;
	case EBladeMasterAnimationList::BlockingHideblade:
		BlockingHideblade();
		break;
	case EBladeMasterAnimationList::AuhgumShield:
		AuhgumShield();
		break;
	case EBladeMasterAnimationList::BreakDragonAnnihilation:
		BreakDragonAnnihilation();
		break;
	case EBladeMasterAnimationList::BackwardRoll:
		BackwardRoll();
		break;
	case EBladeMasterAnimationList::Escape:
		Escape();
		break;
	case EBladeMasterAnimationList::FullMoonSlash:
		FullMoonSlash();
		break;
	case EBladeMasterAnimationList::DropDown:
		DropDown();
		break;
	case EBladeMasterAnimationList::ForwardStep:
		ForwardStep();
		break;
	case EBladeMasterAnimationList::BackStep:
		BackStep();
		break;
	case EBladeMasterAnimationList::LeftStep:
		LeftStep(false);
		break;
	case EBladeMasterAnimationList::LeftStepDash:
		LeftStep(true);
		break;
	case EBladeMasterAnimationList::RightStep:
		RightStep(false);
		break;
	case EBladeMasterAnimationList::RightStepDash:
		RightStep(true);
		break;
	case EBladeMasterAnimationList::SoulBlast:
		SoulBlast();
		break;
	case EBladeMasterAnimationList::GroundSplit:
		GroundSplit();
		break;
	case EBladeMasterAnimationList::FlyingSwallowSword:
		FlyingSwallowSword();
		break;
	case EBladeMasterAnimationList::FrontKick:
		FrontKick();
		break;
	case EBladeMasterAnimationList::GuardSoulBlade:
		GuardSoulBlade();
		break;
	case EBladeMasterAnimationList::DisturbSoulBlade:
		DisturbSoulBlade();
		break;
	case EBladeMasterAnimationList::ShoulderCharge:
		ShoulderCharge();
		break;
	case EBladeMasterAnimationList::WindyMoonSlash:
		WindyMoonSlash();
		break;
	case EBladeMasterAnimationList::WindyMoonSlashFinish:
		break;
	case EBladeMasterAnimationList::SoulStunLight:
		SoulStunLight();
		break;
	case EBladeMasterAnimationList::RotateSoulBlade:
		RotateSoulBlade();
		break;
	case EBladeMasterAnimationList::DiffusionSoul:
		DiffusionSoul();
		break;
	case EBladeMasterAnimationList::DiffusionSoulFinish:
		break;
	case EBladeMasterAnimationList::Pierce:
		Pierce();
		break;
	case EBladeMasterAnimationList::Igiauhgum:
		Igiauhgum();
		break;
	case EBladeMasterAnimationList::YuSeongAnnihilation:
		YuSeongAnnihilation();
		break;
	case EBladeMasterAnimationList::NonCombatSwitchMontage:
		break;
	case EBladeMasterAnimationList::Count:
		break;
	default:
		break;
	}
}

void ABladeMaster::ReleaseCombatFunction()
{
	__AnimInstance->PlayNonCombatSwitchMontage();
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
}

inline bool ABladeMaster::ConfirmToPierceLimit()
{
	return GetPierceCount() < GetPierceLimit();
}

inline bool ABladeMaster::PierceSequenceConfirm()
{
	return !ConfirmToPierceLimit() || (__PierceCount > 0 && Super::GetSceneEnabledSkillSequenceComponent()->GetActiveSkillSequence() != static_cast<int32>(EBladeMasterAnimationList::Pierce));
}

void ABladeMaster::SequenceHit()
{
	SetSequenceHitIndex((GetSequenceHitIndex() + 1) % GetSequenceHitMax());
}

void ABladeMaster::SequenceHitEnd()
{
	SetSequenceHitIndex(NULL);
}

void ABladeMaster::AnimSequenceIndex(EBladeMasterAnimationList _AnimationList)
{
	if (UAnimMontage* AnimSequence = __AnimInstance->__AnimationMontage[_AnimationList])
	{
		Super::GetSceneEnabledSkillSequenceComponent()->ConfirmTransitionNextAnimatedState(AnimSequence->GetName());
		SetInterruptedMontage(AnimSequence);
	}
}

// 1
void ABladeMaster::BlockingStandard()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::BlockingStandard)))
		return;

	if (FindPlayingMontageSectionName(__AnimInstance, __AnimInstance->__AnimationMontage[EBladeMasterAnimationList::BlockingStandard], FName("BlockingLooping")))
		return;

	__AnimInstance->PlayBlockingStandardMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::BlockingStandard)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::BlockingStandard)) = true;
}

void ABladeMaster::LegSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::LegSlash)))
		return;

	__AnimInstance->PlayLegSlashMontage();

	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::LegSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::LegSlash)) = true;
}

// 2
void ABladeMaster::RushStandard()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::RushStandard)))
		return;

	__AnimInstance->PlayRushStandardMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::RushStandard)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::RushStandard)) = true;
}

void ABladeMaster::RushHideblade()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::RushHideblade)))
		return;

	__AnimInstance->PlayRushHidebladeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::RushHideblade)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::RushHideblade)) = true;
}

// 3
void ABladeMaster::TurningStrike()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::TurningStrike)))
		return;

	__AnimInstance->PlayTurningStrikeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::TurningStrike)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::TurningStrike)) = true;
}

void ABladeMaster::SixComboSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SixComboSlash)))
		return;

	__AnimInstance->PlaySixComboSlashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::SixComboSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::SixComboSlash)) = true;
}

void ABladeMaster::CounterSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::CounterSlash)))
		return;

	__AnimInstance->PlayCounterSlashMontage();

	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::CounterSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::CounterSlash)) = true;
}

// 4
void ABladeMaster::MachSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::MachSlash)))
		return;

	__AnimInstance->PlayMachSlashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);

	auto ProjectileResult = ProjectileMovementHelpers::ProjectileOutlook(Super::GetInGameCamera(), this, false);

	switch (GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemProjectile(EFXSystemEffectList::CastingMachSlash, ProjectileResult, FRotator(0.f, 0.f, FMath::FRandRange(290.f, 320.f)), this);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemProjectile(EFXSystemEffectList::CastingMachSlash, ProjectileResult, FRotator(0.f, 0.f, FMath::FRandRange(-25.f, 25.f)), this);
		break;
	}

	if (GetCharacterMovement()->IsFalling() == false)
	{
		// Direction 벡터 계산
		FVector SourceLocation = Super::GetPhysicsMovementEventComponent()->GetSurfaceLocation(Super::GetActorLocation());
		FVector DestinationLocation = Super::GetPhysicsMovementEventComponent()->GetSurfaceLocation(Super::GetActorLocation() + Super::GetActorForwardVector() * 10.f);

		AFXSystemEffect::FXSystemEffectPlayAdjustPitch(EFXSystemEffectList::DashDust, (DestinationLocation - SourceLocation), Super::GetActorForwardVector() * 100.f, this);
	}

	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::MachSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::MachSlash)) = true;
}

void ABladeMaster::DownBlocking()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::DownBlocking)))
		return;

	__AnimInstance->PlayDownBlockingMontage();

	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::DownBlocking)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::DownBlocking)) = true;
}

// Left Click
void ABladeMaster::SequenceAttack()
{
	switch (GetSequenceHitIndex())
	{
	case 0:
		SequenceAttack0();
		break;
	case 1:
		SequenceAttack1();
		break;
	case 2:
		SequenceAttack2();
		break;
	default:
		break;
	}
}

void ABladeMaster::SequenceAttack0()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)))
		return;

	__AnimInstance->PlaySequenceAttack0Montage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = true;
}

void ABladeMaster::SequenceAttack1()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)))
		return;

	__AnimInstance->PlaySequenceAttack1Montage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = true;
}

void ABladeMaster::SequenceAttack2()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)))
		return;

	__AnimInstance->PlaySequenceAttack2Montage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = true;
}

void ABladeMaster::Hack()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Hack)))
		return;

	__AnimInstance->PlayHackMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Hack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Hack)) = true;
}

void ABladeMaster::TakeWing()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::TakeWing)))
		return;

	__AnimInstance->PlayTakeWingMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::TakeWing)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::TakeWing)) = true;
}

void ABladeMaster::Ascension()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Ascension)))
		return;

	__AnimInstance->PlayAscensionMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Ascension)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Ascension)) = true;
}

void ABladeMaster::Batto()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Batto)))
		return;

	__AnimInstance->PlayBattoMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Batto)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Batto)) = true;
}

void ABladeMaster::BodyBladeUnity()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::BodyBladeUnity)))
		return;

	__AnimInstance->PlayBodyBladeUnityMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::BodyBladeUnity)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::BodyBladeUnity)) = true;
}

// Right Click
void ABladeMaster::Stab()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Stab)))
		return;

	__AnimInstance->PlayStabMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Stab)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Stab)) = true;
}

void ABladeMaster::MidAirFiveComboSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::MidAirFiveComboSlash)))
		return;

	__AnimInstance->PlayMidAirFiveComboSlashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::MidAirFiveComboSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::MidAirFiveComboSlash)) = true;
}

void ABladeMaster::Crash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Crash)))
		return;

	__AnimInstance->PlayCrashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Crash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Crash)) = true;
}

void ABladeMaster::LightningSmash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::LightningSmash)))
		return;

	__AnimInstance->PlayLightningSmashMontage();

	// Stop Physics Movement
	if (Super::GetPhysicsMovementEventComponent())
		Super::GetPhysicsMovementEventComponent()->InitiateGravityPlummet(GetSceneSkillTimeManagerComponent()->GetSceneSkillMaintainLimitElements(static_cast<uint8>(EBladeMasterAnimationList::LightningSmash)));

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::LightningSmash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::LightningSmash)) = true;
}

void ABladeMaster::VitalSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::VitalSlash)))
		return;

	__AnimInstance->PlayVitalSlashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::VitalSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::VitalSlash)) = true;
}

// Q
void ABladeMaster::CounterAttack_L()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_L)))
		return;

	__AnimInstance->PlayCounterAttack_LMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_L)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_L)) = true;
}

// E
void ABladeMaster::CounterAttack_R()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_R)))
		return;

	__AnimInstance->PlayCounterAttack_RMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_R)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_R)) = true;
}

void ABladeMaster::UpperSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::UpperSlash)))
		return;

	__AnimInstance->PlayUpperSlashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::UpperSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::UpperSlash)) = true;
}

// F
void ABladeMaster::AuhgumShield()
{
}

void ABladeMaster::BlockingHideblade()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::BlockingHideblade)))
		return;

	__AnimInstance->PlayBlockingHidebladeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::BlockingHideblade)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::BlockingHideblade)) = true;
}

void ABladeMaster::BreakDragonAnnihilation()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::BreakDragonAnnihilation)))
		return;

	__AnimInstance->PlayBreakDragonAnnihilationMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::BreakDragonAnnihilation)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::BreakDragonAnnihilation)) = true;
}

void ABladeMaster::BackwardRoll()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::BackwardRoll)))
		return;

	__AnimInstance->PlayBackwardRollMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::BackwardRoll)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::BackwardRoll)) = true;
}

// Tab
void ABladeMaster::Escape()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Escape)))
		return;

	__AnimInstance->PlayEscapeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Escape)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Escape)) = true;
}

void ABladeMaster::FullMoonSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::FullMoonSlash)))
		return;

	__AnimInstance->PlayFullMoonSlashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::FullMoonSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::FullMoonSlash)) = true;
}

// S
void ABladeMaster::DropDown()
{
}

// WW
void ABladeMaster::ForwardStep()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::ForwardStep)))
		return;

	Super::Input_KeySlot_WW();

	__AnimInstance->PlayForwardStepMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);

	Super::GetPhysicsMovementEventComponent()->SetFrontStepDashConfirm(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::ForwardStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::ForwardStep)) = true;
}

// SS
void ABladeMaster::BackStep()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::BackStep)))
		return;

	Super::Input_KeySlot_SS();

	__AnimInstance->PlayBackStepMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);

	Super::GetPhysicsMovementEventComponent()->SetRearStepDashConfirm(true);

	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::BackStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::BackStep)) = true;
}

// AA
void ABladeMaster::LeftStep(bool _LeftSideStepDash)
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::LeftStep)))
		return;

	Super::Input_KeySlot_AA();

	__AnimInstance->PlayLeftStepMontage(_LeftSideStepDash);

	Super::SetCharacterState(ESceneUnitState::Combat);

	FName Section;
	if (_LeftSideStepDash)
		Super::GetPhysicsMovementEventComponent()->SetLeftSideStepDashConfirm(true);
	else
		Super::GetPhysicsMovementEventComponent()->SetLeftSideStepConfirm(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::LeftStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::LeftStep)) = true;
}

// DD
void ABladeMaster::RightStep(bool _RightSideStepDash)
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::RightStep)))
		return;

	Super::Input_KeySlot_DD();

	__AnimInstance->PlayRightStepMontage(_RightSideStepDash);

	Super::SetCharacterState(ESceneUnitState::Combat);

	FName Section;
	if (_RightSideStepDash)
		Super::GetPhysicsMovementEventComponent()->SetRightSideStepDashConfirm(true);
	else
		Super::GetPhysicsMovementEventComponent()->SetRightSideStepConfirm(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::RightStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::RightStep)) = true;
}

// Z
void ABladeMaster::FlyingSwallowSword()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::FlyingSwallowSword)))
		return;

	__AnimInstance->PlayFlyingSwallowSwordMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::FlyingSwallowSword)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::FlyingSwallowSword)) = true;
}

void ABladeMaster::GroundSplit()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::GroundSplit)))
		return;

	__AnimInstance->PlayGroundSplitMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::GroundSplit)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::GroundSplit)) = true;
}

void ABladeMaster::SoulBlast()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SoulBlast)))
		return;

	__AnimInstance->PlaySoulBlastMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::SoulBlast)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::SoulBlast)) = true;
}

// X
void ABladeMaster::FrontKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::FrontKick)))
		return;

	__AnimInstance->PlayFrontKickMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::FrontKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::FrontKick)) = true;
}

void ABladeMaster::GuardSoulBlade()
{
	// Resource나 구조상 발도세자세도 가능하나 구조상 막음

	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::GuardSoulBlade)))
		return;

	__AnimInstance->PlayGuardSoulBladeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::GuardSoulBlade)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::GuardSoulBlade)) = true;
}

void ABladeMaster::DisturbSoulBlade()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::DisturbSoulBlade)))
		return;

	__AnimInstance->PlayDisturbSoulBladeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::DisturbSoulBlade)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::DisturbSoulBlade)) = true;
}

// C
void ABladeMaster::ShoulderCharge()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::ShoulderCharge)))
		return;

	__AnimInstance->PlayShoulderChargeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::ShoulderCharge)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::ShoulderCharge)) = true;
}

void ABladeMaster::WindyMoonSlash()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::WindyMoonSlash)))
		return;

	__AnimInstance->PlayWindyMoonSlashMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::WindyMoonSlash)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::WindyMoonSlash)) = true;
}

void ABladeMaster::SoulStunLight()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SoulStunLight)))
		return;

	__AnimInstance->PlaySoulStunLightMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::SoulStunLight)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::SoulStunLight)) = true;
}

// V
void ABladeMaster::DiffusionSoul()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)))
		return;

	__AnimInstance->PlayDiffusionSoulMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)) = true;
}

void ABladeMaster::Pierce()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) || __PierceIsSequenceIntervalReady == false)
		return;

	// __PierceCount가 3을 초과하거나, 이전 애니메이션이 Pierce가 아닌 경우 스킬 사용 불가
	if (PierceSequenceConfirm())
		return;

	Super::GetPhysicsMovementEventComponent()->Dash(EDashDirection::Forward, 4000.f, 0.3f);
	UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(EFXSystemEffectList::Sprint, Super::GetActorLocation() + Super::GetActorForwardVector() * 1000.f, FRotator::ZeroRotator, Super::GetActorRotation());

	__AnimInstance->PlayPierceMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) = true;

	__PierceCount++;

	// Other NonCollision is Skill Timer on
	if (true)	// 일섬 명중 시
	{
		if (ConfirmToPierceLimit())
		{
			Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) = false;
		}
		else
		{
			Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) = true;
		}

		__PierceHit++;
	}
	else
	{
		Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) = true;
	}
}

void ABladeMaster::RotateSoulBlade()
{
	// Resource나 구조상 발도세자세도 가능하나 구조상 막음

	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::RotateSoulBlade)))
		return;

	__AnimInstance->PlayRotateSoulBladeMontage();

	Super::SetCharacterState(ESceneUnitState::Combat);
	SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::RotateSoulBlade)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::RotateSoulBlade)) = true;
}

// G
void ABladeMaster::Igiauhgum()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Igiauhgum)))
		return;

	Super::SetCharacterState(ESceneUnitState::Combat);
	// __AnimInstance->PlayPaJinMuMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EBladeMasterAnimationList::Igiauhgum)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Igiauhgum)) = true;
}

// B
void ABladeMaster::YuSeongAnnihilation()
{
}

void ABladeMaster::Input_KeySlot_WW()
{
	if (Super::GetPhysicsMovementEventComponent()->GetFrontStepDashConfirm())
		return;

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		ForwardStep();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_SS()
{
	if (Super::GetPhysicsMovementEventComponent()->GetRearStepDashConfirm())
		return;

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		BackStep();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_AA()
{
	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		if ((GetCharacterMovement()->IsFalling() || Super::GetSprintAction()) && Super::GetPhysicsMovementEventComponent()->GetLeftSideStepConfirm() == false)
			LeftStep(false);

		else if (Super::GetPhysicsMovementEventComponent()->GetLeftSideStepDashConfirm() == false)
			LeftStep(true);

		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_DD()
{
	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		if ((GetCharacterMovement()->IsFalling() || Super::GetSprintAction()) && Super::GetPhysicsMovementEventComponent()->GetRightSideStepConfirm() == false)
			RightStep(false);

		else if (Super::GetPhysicsMovementEventComponent()->GetRightSideStepDashConfirm() == false)
			RightStep(true);

		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_1()
{
	Super::Input_KeySlot_1();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		BlockingStandard();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
		break;
	case ESceneUnitState::Down:
		LegSlash();
		break;
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_2()
{
	Super::Input_KeySlot_2();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		switch (GetCombatStancePosition())
		{
		case EBladeMasterCombatStancePosition::StandardPosition:
			// RushStandard();
			Hack();
			break;
		case EBladeMasterCombatStancePosition::HidebladePosition:
			RushHideblade();
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
		break;
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_3()
{
	Super::Input_KeySlot_3();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		switch (GetCombatStancePosition())
		{
		case EBladeMasterCombatStancePosition::StandardPosition:
			TurningStrike();
			break;
		case EBladeMasterCombatStancePosition::HidebladePosition:
			SixComboSlash();
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
		break;
	case ESceneUnitState::Down:
		CounterSlash();
		break;
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_4()
{
	Super::Input_KeySlot_4();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		MachSlash();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
		break;
	case ESceneUnitState::Down:
		DownBlocking();
		break;
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_LeftClick()
{
	Super::Input_KeySlot_LeftClick();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		switch (GetCombatStancePosition())
		{
		case EBladeMasterCombatStancePosition::StandardPosition:
			SequenceAttack();
			// Hack();
			// TakeWing();
			// Ascension();			
			// BodyBladeUnity();

			break;
		case EBladeMasterCombatStancePosition::HidebladePosition:
			Batto();
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_RightClick()
{
	Super::Input_KeySlot_RightClick();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		switch (GetCombatStancePosition())
		{
		case EBladeMasterCombatStancePosition::StandardPosition:
			if (GetMovementComponent()->IsFalling() && GetSprintAction())
				LightningSmash();
			else
				Stab();
			// MidAirFiveComboSlash();
			// Crash();
			break;
		case EBladeMasterCombatStancePosition::HidebladePosition:
			VitalSlash();
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_Q()
{
	Super::Input_KeySlot_Q();

	if (GetCharacterMovement()->IsFalling())	return;

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		CounterAttack_L();
		Super::SetSprintAction(false);
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_E()
{
	Super::Input_KeySlot_E();

	if (GetCharacterMovement()->IsFalling())	return;

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		CounterAttack_R();
		Super::SetSprintAction(false);
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_F()
{
	Super::Input_KeySlot_F();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		// BreakDragonAnnihilation();

		switch (GetCombatStancePosition())
		{
		case EBladeMasterCombatStancePosition::StandardPosition:
			UpperSlash();
			break;
		case EBladeMasterCombatStancePosition::HidebladePosition:
			BlockingHideblade();
			break;
		}
		break;

	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
		break;
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
		BackwardRoll();
		break;
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_Tab()
{
	Super::Input_KeySlot_Tab();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		FullMoonSlash();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
		break;
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		Escape();
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_Shift()
{
	Super::Input_KeySlot_Shift();
}

void ABladeMaster::Input_KeySlot_Space()
{
	// if (GetMovableState() && __AnimInstance->GetSkillState() != ESceneCharacterSkillState::FullBodyMovable)
	if (GetMovableState())
	{
		__AnimInstance->UpdateSprintPose();
		Super::Jump();
	}
}

void ABladeMaster::Input_KeySlot_Z()
{
	Super::Input_KeySlot_Z();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:

		switch (Super::GetSceneSkillTimeManagerComponent()->IsSceneSkillMaintaining(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)))
		{
		case true:
			SoulBlast();
			break;
		case false:

			switch (GetCombatStancePosition())
			{
			case EBladeMasterCombatStancePosition::StandardPosition:
				// FlyingSwallowSword();
				MidAirFiveComboSlash();
				return;
				break;
			case EBladeMasterCombatStancePosition::HidebladePosition:
				GroundSplit();
				break;
			}
			SetCombatStancePosition(EBladeMasterCombatStancePosition::HidebladePosition);
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_X()
{
	Super::Input_KeySlot_X();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:

		switch (Super::GetSceneSkillTimeManagerComponent()->IsSceneSkillMaintaining(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)))
		{
		case false:
			FrontKick();
			break;
		case true:
			switch (GetCombatStancePosition())
			{
			case EBladeMasterCombatStancePosition::StandardPosition:
				GuardSoulBlade();
				break;
			case EBladeMasterCombatStancePosition::HidebladePosition:
				DisturbSoulBlade();
				break;
			}
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_C()
{
	Super::Input_KeySlot_C();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:

		switch (Super::GetSceneSkillTimeManagerComponent()->IsSceneSkillMaintaining(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)))
		{
		case false:
			switch (GetCombatStancePosition())
			{
			case EBladeMasterCombatStancePosition::StandardPosition:
				ShoulderCharge();
				break;
			case EBladeMasterCombatStancePosition::HidebladePosition:
				WindyMoonSlash();
				break;
			}
			break;
		case true:
			SoulStunLight();
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_V()
{
	Super::Input_KeySlot_V();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:

		switch (GetCombatStancePosition())
		{
		case EBladeMasterCombatStancePosition::StandardPosition:
			switch (Super::GetSceneSkillTimeManagerComponent()->IsSceneSkillMaintaining(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)))
			{
			case true:
				RotateSoulBlade();
				break;
			case false:
				DiffusionSoul();
				break;
			}
			break;
		case EBladeMasterCombatStancePosition::HidebladePosition:
			Pierce();
			break;
		}
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_G()
{
	Super::Input_KeySlot_G();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		Igiauhgum();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
		break;
	default:
		break;
	}
}

void ABladeMaster::Input_KeySlot_B()
{
	Super::Input_KeySlot_B();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		YuSeongAnnihilation();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		SetCombatStancePosition(EBladeMasterCombatStancePosition::StandardPosition);
		break;
	default:
		break;
	}
}

// Called when the game starts or when spawned

void ABladeMaster::BeginPlay()
{
	Super::BeginPlay();
}

void ABladeMaster::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	__AnimInstance = Cast<UBladeMasterAnimInstance>(GetMesh()->GetAnimInstance());
	if (__AnimInstance)
	{
		// __AnimInstance->OnMontageEnded.AddDynamic(this, &ABladeMaster::OnAnimationMontageEnded);

		__AnimInstance->OnMontageStarted.AddDynamic(this, &ASceneCharacter::OnAnimationMontageStarted);		// AnimMontage Sequence Blending
		__AnimInstance->OnMontageBlendingOut.AddDynamic(this, &ASceneCharacter::OnAnimationMontageEnded);		// AnimMontage Sequence Blending

		__AnimInstance->SetAnimInstanceOwner(this);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AnimInstance is null. Animation events cannot be bound."));
	}



	// Socket
	if (auto SocketItem = GetWorld()->SpawnActor<ASocketMountItem>(ASocketMountItem::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator))
	{
		Super::GetSocketComponent()->SetSocketMountItem(SocketItem);
		Super::GetSocketComponent()->SocketAttach(GetAnimInstance()->NonCombatPositionSocketName);
		Super::GetSocketComponent()->GetSocketMountItem()->SetSkeletalMesh(TEXT("/Script/Engine.SkeletalMesh'/Game/Static_Mesh/Nier_Automata_Weapon/SK_StaticMeshActor_Blade_Skeletal_Mesh_SM_StaticMeshActor_Blade.SK_StaticMeshActor_Blade_Skeletal_Mesh_SM_StaticMeshActor_Blade'"));
	}
}

// Called every frame
void ABladeMaster::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CharacterMovementLock();

	if (GetNonCombatState())
		SetPierceCount(NULL);
}

// Called to bind functionality to input
void ABladeMaster::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

