// Fill out your copyright notice in the Description page of Project Settings.


#include "KungfuFighter.h"
#include "../AnimInstance/KungfuFighterAnimInstance.h"
#include "../../../../../SystemData/ClassDetailInformation.h"
#include "../../../../../Components/SceneEnabledSkillSequenceComponent.h"
#include "../../../../../Components/SceneSkillTimeManagerComponent.h"
#include "../../../../../Components/PhysicsMovementEventComponent.h"
#include "../../../../../Components/StatusAssistComponent.h"
#include "../../../../SceneUnitState/SystemCCEffect.h"
#include "../../../../../FXSystemEffect/FXParticlePoolingSubsystem.h"
#include "../../../../../FXSystemEffect/FXSystemEffect.h"

// Sets default values
AKungfuFighter::AKungfuFighter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// AnimaInstance
	{
		static ConstructorHelpers::FClassFinder<UAnimInstance>	AnimAsset(TEXT("/Script/Engine.AnimBlueprint'/Game/Unit/Character/Player/Eastern/KungfuFighter/ABP_Animation.ABP_Animation_C'"));
		if (AnimAsset.Succeeded())
			Super::GetMesh()->SetAnimInstanceClass(AnimAsset.Class);
	}

	Super::SetClassType(EClassInform::KungfuFighter);
}

void AKungfuFighter::CharacterMovementLock()
{
	switch (__AnimInstance->GetSkillState())
	{
	case ESceneCharacterSkillState::FullBodyUnmovable:
		Super::SetSprintAction(false);
		// 		Super::SetAimOffset(true);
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

void AKungfuFighter::DamageableAttack()
{
	if (Super::__IsAIAttacking)
		return;

	switch (static_cast<EKungfuFighterAnimationList>(FMath::RandRange(static_cast<int32>(EKungfuFighterAnimationList::CounterAttack), static_cast<int32>(EKungfuFighterAnimationList::Count) - 1)))
	{
	case EKungfuFighterAnimationList::CounterAttack:
		CounterAttack();
		break;
	case EKungfuFighterAnimationList::CounterAttackFinish:
		break;
	case EKungfuFighterAnimationList::Windmill:
		Windmill();
		break;
	case EKungfuFighterAnimationList::HeadButting:
		HeadButting();
		break;
	case EKungfuFighterAnimationList::WindKick:
		WindKick();
		break;
	case EKungfuFighterAnimationList::DownCounter:
		DownCounter();
		break;
	case EKungfuFighterAnimationList::Fist:
		Fist();
		break;
	case EKungfuFighterAnimationList::LowKick:
		LowKick();
		break;
	case EKungfuFighterAnimationList::Choke:
		Choke();
		break;
	case EKungfuFighterAnimationList::HeavyPunch:
		HeavyPunch();
		break;
	case EKungfuFighterAnimationList::SideSpinKick:
		SideSpinKick();
		break;
	case EKungfuFighterAnimationList::Armbar:
		Armbar();
		break;
	case EKungfuFighterAnimationList::SequenceAttack:
		SequenceAttack();
		break;
	case EKungfuFighterAnimationList::SequenceAttack0:
		SequenceAttack0();
		break;
	case EKungfuFighterAnimationList::SequenceAttack1:
		SequenceAttack1();
		break;
	case EKungfuFighterAnimationList::SequenceAttack2:
		SequenceAttack2();
		break;
	case EKungfuFighterAnimationList::MultiHitKick:
		MultiHitKick();
		break;
	case EKungfuFighterAnimationList::SubdueMultiHit:
		SubdueMultiHit();
		break;
	case EKungfuFighterAnimationList::DashUpper:
		DashUpper();
		break;
	case EKungfuFighterAnimationList::DragonKick:
		DragonKick();
		break;
	case EKungfuFighterAnimationList::AerialKick:
		AerialKick();
		break;
	case EKungfuFighterAnimationList::SkyKick:
		SkyKick();
		break;
	case EKungfuFighterAnimationList::DragonFist:
		DragonFist();
		break;
	case EKungfuFighterAnimationList::RedDragonFist:
		RedDragonFist();
		break;
	case EKungfuFighterAnimationList::DigStep:
		DigStep();
		break;
	case EKungfuFighterAnimationList::UpperKick:
		UpperKick();
		break;
	case EKungfuFighterAnimationList::AirMartialDance:
		AirMartialDance();
		break;
	case EKungfuFighterAnimationList::TripleKick:
		TripleKick();
		break;
	case EKungfuFighterAnimationList::SideStepLeft:
		SideStepLeft();
		break;
	case EKungfuFighterAnimationList::SideStepRight:
		SideStepRight();
		break;
	case EKungfuFighterAnimationList::ReSkyKick:
		ReSkyKick();
		break;
	case EKungfuFighterAnimationList::FinalAttack:
		FinalAttack();
		break;
	case EKungfuFighterAnimationList::CrushBlow:
		CrushBlow();
		break;
	case EKungfuFighterAnimationList::AbdomenAttack:
		AbdomenAttack();
		break;
	case EKungfuFighterAnimationList::FrozenFist:
		FrozenFist();
		break;
	case EKungfuFighterAnimationList::BackwardRoll:
		BackwardRoll();
		break;
	case EKungfuFighterAnimationList::DarkSoulWave:
		DarkSoulWave();
		break;
	case EKungfuFighterAnimationList::OpenGate:
		OpenGate();
		break;
	case EKungfuFighterAnimationList::Subdue:
		Subdue();
		break;
	case EKungfuFighterAnimationList::FlySubdue:
		FlySubdue();
		break;
	case EKungfuFighterAnimationList::SubduingFinish:
		break;
	case EKungfuFighterAnimationList::Assault:
		Assault();
		break;
	case EKungfuFighterAnimationList::JumpAttack:
		JumpAttack();
		break;
	case EKungfuFighterAnimationList::Escape:
		Escape();
		break;
	case EKungfuFighterAnimationList::DropDown:
		DropDown();
		break;
	case EKungfuFighterAnimationList::ForwardStep:
		ForwardStep();
		break;
	case EKungfuFighterAnimationList::BackStep:
		BackStep();
		break;
	case EKungfuFighterAnimationList::LeftStep:
		LeftStep(true);
		break;
	case EKungfuFighterAnimationList::LeftStepDash:
		LeftStep(false);
		break;
	case EKungfuFighterAnimationList::RightStep:
		RightStep(true);
		break;
	case EKungfuFighterAnimationList::RightStepDash:
		RightStep(false);
		break;
	case EKungfuFighterAnimationList::AscentDragonKick:
		AscentDragonKick();
		break;
	case EKungfuFighterAnimationList::BurstAbdomen:
		BurstAbdomen();
		break;
	case EKungfuFighterAnimationList::ViolencePunch:
		ViolencePunch();
		break;
	case EKungfuFighterAnimationList::MartialDance:
		MartialDance();
		break;
	case EKungfuFighterAnimationList::CrashEnergy:
		CrashEnergy();
		break;
	case EKungfuFighterAnimationList::CrushGround:
		CrushGround();
		break;
	case EKungfuFighterAnimationList::PaJinMu:
		PaJinMu();
		break;
	case EKungfuFighterAnimationList::YeomHwangPo:
		YeomHwangPo();
		break;
	case EKungfuFighterAnimationList::NonCombatSwitchMontage:
		break;
	case EKungfuFighterAnimationList::Count:
		break;
	default:
		break;
	}
}

void AKungfuFighter::ReleaseCombatFunction()
{
	__AnimInstance->PlayNonCombatSwitchMontage();
}

void AKungfuFighter::SequenceHit()
{
	SetSequenceHitIndex((GetSequenceHitIndex() + 1) % GetSequenceHitMax());
}

void AKungfuFighter::SequenceHitEnd()
{
	SetSequenceHitIndex(NULL);
}

void AKungfuFighter::SequenceDragonFist()
{
	SetSequenceHitIndex((GetSequenceHitIndex() + 1) % GetSequenceDragonFistMax());
}

void AKungfuFighter::SequenceRedDragonFist()
{
	SetSequenceHitIndex((GetSequenceHitIndex() + 1) % GetSequenceRedDragonFistMax());
}

void AKungfuFighter::SequenceWindKick()
{
	SetSequenceHitIndex((GetSequenceHitIndex() + 1) % GetSequenceWindKickMax());
}

void AKungfuFighter::SequenceSubdueMultiHit()
{
	SetSequenceHitIndex((GetSequenceHitIndex() + 1) % GetSequenceSubdueMultiHitMax());
}

void AKungfuFighter::SequenceAirMartialDance()
{
	SetSequenceHitIndex((GetSequenceHitIndex() + 1) % GetSequenceAirMartialDanceMax());

	UE_LOG(LogTemp, Warning, TEXT("Play Notify: %d"), GetSequenceAirMartialDanceMax());
}

void AKungfuFighter::AnimSequenceIndex(EKungfuFighterAnimationList _AnimationList)
{
	if (UAnimMontage* AnimSequence = __AnimInstance->__AnimationMontage[_AnimationList])
	{
		Super::GetSceneEnabledSkillSequenceComponent()->ConfirmTransitionNextAnimatedState(AnimSequence->GetName());
		SetInterruptedMontage(AnimSequence);
	}
}

void AKungfuFighter::JumpAttack()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::JumpAttack)))
		return;

	__AnimInstance->PlayJumpAttackMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::JumpAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::JumpAttack)) = true;
}

void AKungfuFighter::Escape()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Escape)))
		return;

	__AnimInstance->PlayEscapeMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Escape)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Escape)) = true;
}

// 1
void AKungfuFighter::CounterAttack()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::CounterAttack)))
		return;

	if (FindPlayingMontageSectionName(__AnimInstance, __AnimInstance->GetCurrentActiveMontage(), FName("CounterAttackReady")) ||
		FindPlayingMontageSectionName(__AnimInstance, __AnimInstance->GetCurrentActiveMontage(), FName("CounterAttackStandby")) ||
		FindPlayingMontageSectionName(__AnimInstance, __AnimInstance->GetCurrentActiveMontage(), FName("CounterAttackFinish")) ||
		FindPlayingMontageSectionName(__AnimInstance, __AnimInstance->GetCurrentActiveMontage(), FName("CounterAttackExec")))
		return;

	__AnimInstance->PlayCounterAttackMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::CounterAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::CounterAttack)) = true;
}

void AKungfuFighter::Windmill()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Windmill)))
		return;

	__AnimInstance->PlayWindmillMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Windmill)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Windmill)) = true;
}

void AKungfuFighter::HeadButting()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::HeadButting)))
		return;

	__AnimInstance->PlayHeadButtingMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::HeadButting)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::HeadButting)) = true;
}

// 2
void AKungfuFighter::WindKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::WindKick)))
		return;

	AnimSequenceIndex(EKungfuFighterAnimationList::WindKick);

	__AnimInstance->PlayWindKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::WindKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::WindKick)) = true;
}

void AKungfuFighter::DownCounter()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DownCounter)))
		return;

	__AnimInstance->PlayDownCounterMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::DownCounter)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::DownCounter)) = true;
}

void AKungfuFighter::Fist()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Fist)))
		return;

	__AnimInstance->PlayFistMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Fist)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Fist)) = true;
}

// 3
void AKungfuFighter::LowKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::LowKick)))
		return;

	__AnimInstance->PlayLowKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::LowKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::LowKick)) = true;
}

void AKungfuFighter::Choke()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Choke)))
		return;

	__AnimInstance->PlayChokeMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Choke)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Choke)) = true;
}

// 4
void AKungfuFighter::HeavyPunch()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::HeavyPunch)))
		return;

	__AnimInstance->PlayHeavyPunchMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::HeavyPunch)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::HeavyPunch)) = true;
}

void AKungfuFighter::SideSpinKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SideSpinKick)))
		return;

	__AnimInstance->PlaySideSpinKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SideSpinKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SideSpinKick)) = true;
}

void AKungfuFighter::Armbar()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Armbar)))
		return;

	__AnimInstance->PlayArmbarMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Armbar)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Armbar)) = true;
}

// Left Click
void AKungfuFighter::SequenceAttack()
{
	AnimSequenceIndex(EKungfuFighterAnimationList::SequenceAttack0);
	AnimSequenceIndex(EKungfuFighterAnimationList::SequenceAttack1);
	AnimSequenceIndex(EKungfuFighterAnimationList::SequenceAttack2);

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

void AKungfuFighter::SequenceAttack0()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)))
		return;

	__AnimInstance->PlaySequenceAttack0Montage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = true;
}

void AKungfuFighter::SequenceAttack1()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)))
		return;

	__AnimInstance->PlaySequenceAttack1Montage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = true;
}

void AKungfuFighter::SequenceAttack2()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)))
		return;

	__AnimInstance->PlaySequenceAttack2Montage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = true;
}

void AKungfuFighter::MultiHitKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::MultiHitKick)))
		return;

	__AnimInstance->PlayMultiHitKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::MultiHitKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::MultiHitKick)) = true;
}

void AKungfuFighter::SubdueMultiHit()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SubdueMultiHit)))
		return;

	AnimSequenceIndex(EKungfuFighterAnimationList::SubdueMultiHit);

	__AnimInstance->PlaySubdueMultiHitMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SubdueMultiHit)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SubdueMultiHit)) = true;
}

void AKungfuFighter::DashUpper()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DashUpper)))
		return;

	__AnimInstance->PlayDashUpperMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::DashUpper)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::DashUpper)) = true;
}

void AKungfuFighter::DragonKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DragonKick)))
		return;

	__AnimInstance->PlayDragonKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::DragonKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::DragonKick)) = true;
}

void AKungfuFighter::AerialKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::AerialKick)))
		return;

	__AnimInstance->PlayAerialKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::AerialKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::AerialKick)) = true;
}

void AKungfuFighter::SkyKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SkyKick)))
		return;

	__AnimInstance->PlaySkyKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SkyKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SkyKick)) = true;
}

// Right Click
void AKungfuFighter::DragonFist()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DragonFist)))
		return;

	AnimSequenceIndex(EKungfuFighterAnimationList::DragonFist);

	__AnimInstance->PlayDragonFistMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::DragonFist)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::DragonFist)) = true;
}

void AKungfuFighter::RedDragonFist()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::RedDragonFist)))
		return;

	AnimSequenceIndex(EKungfuFighterAnimationList::RedDragonFist);

	__AnimInstance->PlayRedDragonFistMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::RedDragonFist)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::RedDragonFist)) = true;
}

void AKungfuFighter::DigStep()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DigStep)))
		return;

	__AnimInstance->PlayDigStepMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::DigStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::DigStep)) = true;
}

void AKungfuFighter::UpperKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::UpperKick)))
		return;

	__AnimInstance->PlayUpperKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::UpperKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::UpperKick)) = true;
}

void AKungfuFighter::AirMartialDance()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::AirMartialDance)))
		return;

	AnimSequenceIndex(EKungfuFighterAnimationList::AirMartialDance);

	__AnimInstance->PlayAirMartialDanceMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::AirMartialDance)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::AirMartialDance)) = true;
}

void AKungfuFighter::TripleKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::TripleKick)))
		return;

	__AnimInstance->PlayTripleKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::TripleKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::TripleKick)) = true;
}

// Q
void AKungfuFighter::SideStepLeft()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SideStepLeft)))
		return;

	__AnimInstance->PlaySideStepLeftMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SideStepLeft)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SideStepLeft)) = true;
}

// E
void AKungfuFighter::SideStepRight()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SideStepRight)))
		return;

	__AnimInstance->PlaySideStepRightMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::SideStepRight)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::SideStepRight)) = true;
}

void AKungfuFighter::ReSkyKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::ReSkyKick)))
		return;

	__AnimInstance->PlayReSkyKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::ReSkyKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::ReSkyKick)) = true;
}

void AKungfuFighter::FinalAttack()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::FinalAttack)))
		return;

	__AnimInstance->PlayFinalAttackMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::FinalAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::FinalAttack)) = true;
}

void AKungfuFighter::CrushBlow()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::CrushBlow)))
		return;

	__AnimInstance->PlayCrushBlowMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::CrushBlow)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::CrushBlow)) = true;
}

void AKungfuFighter::AbdomenAttack()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::AbdomenAttack)))
		return;

	__AnimInstance->PlayAbdomenAttackMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::AbdomenAttack)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::AbdomenAttack)) = true;
}

void AKungfuFighter::FrozenFist()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::FrozenFist)))
		return;

	__AnimInstance->PlayFrozenFistMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::FrozenFist)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::FrozenFist)) = true;
}

void AKungfuFighter::BackwardRoll()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::BackwardRoll)))
		return;

	__AnimInstance->PlayBackwardRollMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::BackwardRoll)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::BackwardRoll)) = true;
}

// Tab
void AKungfuFighter::DarkSoulWave()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DarkSoulWave)))
		return;

	__AnimInstance->PlayDarkSoulWaveMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::DarkSoulWave)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::DarkSoulWave)) = true;
}

void AKungfuFighter::OpenGate()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::OpenGate)))
		return;

	__AnimInstance->PlayOpenGateMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::OpenGate)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::OpenGate)) = true;
}

void AKungfuFighter::Subdue()
{
	if (true)
		GroundSubdue();
	else
		FlySubdue();

	Super::SetCharacterState(ESceneUnitState::Subdue);
}

void AKungfuFighter::GroundSubdue()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Subdue)))
		return;

	__AnimInstance->PlaySubdueMontage();


	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Subdue)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Subdue)) = true;
}

void AKungfuFighter::FlySubdue()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Subdue)))
		return;

	__AnimInstance->PlayFlySubdueMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Armbar)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Subdue)) = true;
}

void AKungfuFighter::Assault()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Assault)))
		return;

	__AnimInstance->PlayAssaultMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::Assault)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::Assault)) = true;
}

// S
void AKungfuFighter::DropDown()
{
}

void AKungfuFighter::ForwardStep()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::ForwardStep)))
		return;

	Super::Input_KeySlot_WW();

	__AnimInstance->PlayForwardStepMontage();

	Super::GetPhysicsMovementEventComponent()->SetFrontStepDashConfirm(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::ForwardStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::ForwardStep)) = true;
}

// SS
void AKungfuFighter::BackStep()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::BackStep)))
		return;

	Super::Input_KeySlot_SS();

	__AnimInstance->PlayBackStepMontage();

	Super::GetPhysicsMovementEventComponent()->SetRearStepDashConfirm(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::BackStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::BackStep)) = true;
}

// AA
void AKungfuFighter::LeftStep(bool _LeftSideStepDash)
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::LeftStep)))
		return;

	Super::Input_KeySlot_AA();

	__AnimInstance->PlayLeftStepMontage(_LeftSideStepDash);

	if (_LeftSideStepDash)
		Super::GetPhysicsMovementEventComponent()->SetLeftSideStepDashConfirm(true);
	else
		Super::GetPhysicsMovementEventComponent()->SetLeftSideStepConfirm(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::LeftStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::LeftStep)) = true;
}

// DD
void AKungfuFighter::RightStep(bool _RightSideStepDash)
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::RightStep)))
		return;

	Super::Input_KeySlot_DD();

	__AnimInstance->PlayRightStepMontage(_RightSideStepDash);

	if (_RightSideStepDash)
		Super::GetPhysicsMovementEventComponent()->SetRightSideStepDashConfirm(true);
	else
		Super::GetPhysicsMovementEventComponent()->SetRightSideStepConfirm(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::RightStep)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::RightStep)) = true;
}

// Z
void AKungfuFighter::AscentDragonKick()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::AscentDragonKick)))
		return;

	__AnimInstance->PlayAscentDragonKickMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::AscentDragonKick)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::AscentDragonKick)) = true;
}

// X
void AKungfuFighter::BurstAbdomen()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::BurstAbdomen)))
		return;

	__AnimInstance->PlayBurstAbdomenMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::BurstAbdomen)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::BurstAbdomen)) = true;
}

void AKungfuFighter::ViolencePunch()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::ViolencePunch)))
		return;

	__AnimInstance->PlayViolencePunchMontage(true);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::ViolencePunch)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::ViolencePunch)) = true;
}

// C
void AKungfuFighter::MartialDance()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::MartialDance)))
		return;

	__AnimInstance->PlayMartialDanceMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::MartialDance)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::MartialDance)) = true;
}

void AKungfuFighter::CrashEnergy()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::CrashEnergy)))
		return;

	__AnimInstance->PlayCrashEnergyMontage(false);

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::CrashEnergy)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::CrashEnergy)) = true;
}

// V
void AKungfuFighter::CrushGround()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::CrushGround)))
		return;

	// Stop Physics Movement
	Super::GetPhysicsMovementEventComponent()->InitiateGravityPlummet(__AnimInstance->__AnimationMontage[EKungfuFighterAnimationList::CrushGround]->GetPlayLength() * 0.3f);

	__AnimInstance->PlayCrushGroundMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::CrushGround)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::CrushGround)) = true;
}

// G
void AKungfuFighter::PaJinMu()
{
	if (Super::GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::PaJinMu)))
		return;

	__AnimInstance->PlayPaJinMuMontage();

	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillUsed(static_cast<uint8>(EKungfuFighterAnimationList::PaJinMu)) = true;
	Super::GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EKungfuFighterAnimationList::PaJinMu)) = true;
}

// B
void AKungfuFighter::YeomHwangPo()
{
}

void AKungfuFighter::Input_KeySlot_WW()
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
		break;
	default:
		break;
	}
}

void AKungfuFighter::Input_KeySlot_SS()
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

void AKungfuFighter::Input_KeySlot_AA()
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

void AKungfuFighter::Input_KeySlot_DD()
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

void AKungfuFighter::Input_KeySlot_1()
{
	Super::Input_KeySlot_1();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		CounterAttack();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
		break;
	case ESceneUnitState::Subdue:
		HeadButting();
		break;
	case ESceneUnitState::Subdued:
		break;
	case ESceneUnitState::Down:
		Windmill();
		break;
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void AKungfuFighter::Input_KeySlot_2()
{
	Super::Input_KeySlot_2();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		WindKick();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
		break;
	case ESceneUnitState::Subdue:
		Fist();
		break;
	case ESceneUnitState::Subdued:
		break;
	case ESceneUnitState::Down:
		DownCounter();
		break;
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void AKungfuFighter::Input_KeySlot_3()
{
	Super::Input_KeySlot_3();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		LowKick();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
		break;
	case ESceneUnitState::Subdue:
		Choke();
		break;
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void AKungfuFighter::Input_KeySlot_4()
{
	Super::Input_KeySlot_4();

	// GetSceneSkillTimeManagerComponent()->SetCharacterStateAndCCElapsedTime(ESceneUnitState::Groggy, 5.f);
	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		HeavyPunch();
		// SideSpinKick();
		// Armbar();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
	case ESceneUnitState::Subdue:
		Armbar();
		break;
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void AKungfuFighter::Input_KeySlot_LeftClick()
{
	Super::Input_KeySlot_LeftClick();

	switch (Super::GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		SequenceAttack();
		// MultiHitKick();
		// DragonKick();
		// AerialKick();
		// DashUpper();
		// SkyKick();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
		break;
	case ESceneUnitState::Subdue:
		SubdueMultiHit();
		break;
	case ESceneUnitState::Subdued:
	case ESceneUnitState::Down:
	case ESceneUnitState::Groggy:
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void AKungfuFighter::Input_KeySlot_RightClick()
{
	Super::Input_KeySlot_RightClick();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		// DragonFist();
		// RedDragonFist();
		// UpperKick();
		// AirMartialDance();
		TripleKick();
		// DigStep();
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

void AKungfuFighter::Input_KeySlot_Q()
{
	Super::Input_KeySlot_Q();

	if (GetCharacterMovement()->IsFalling())
		return;

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		SideStepLeft();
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

void AKungfuFighter::Input_KeySlot_E()
{
	Super::Input_KeySlot_E();

	if (GetCharacterMovement()->IsFalling())
		return;

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		SideStepRight();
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

void AKungfuFighter::Input_KeySlot_F()
{
	Super::Input_KeySlot_F();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		// ReSkyKick();
		// CrushBlow();
		// FinalAttack();
		// BackwardRoll();
		// AbdomenAttack();
		FrozenFist();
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
	case ESceneUnitState::Stun:
		break;
	default:
		break;
	}
}

void AKungfuFighter::Input_KeySlot_Tab()
{
	Super::Input_KeySlot_Tab();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		// DarkSoulWave();
		// JumpAttack();
		// OpenGate();
		Subdue();
		// Escape();
		break;
	case ESceneUnitState::Air:
	case ESceneUnitState::Knockback:
	case ESceneUnitState::Meditation:
	case ESceneUnitState::Die:
		break;
	case ESceneUnitState::Subdue:
		Assault();
		break;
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

void AKungfuFighter::Input_KeySlot_Shift()
{
	Super::Input_KeySlot_Shift();
}

void AKungfuFighter::Input_KeySlot_Space()
{
	if (GetMovableState() && __AnimInstance->GetSkillState() != ESceneCharacterSkillState::FullBodyMovable)
	{
		__AnimInstance->UpdateSprintPose();
		Jump();
	}
}

void AKungfuFighter::Input_KeySlot_Z()
{
	Super::Input_KeySlot_Z();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		AscentDragonKick();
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

void AKungfuFighter::Input_KeySlot_X()
{
	Super::Input_KeySlot_X();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		// BurstAbdomen();
		ViolencePunch();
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

void AKungfuFighter::Input_KeySlot_C()
{
	Super::Input_KeySlot_C();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		// MartialDance();
		CrashEnergy();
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

void AKungfuFighter::Input_KeySlot_V()
{
	Super::Input_KeySlot_V();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		CrushGround();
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

void AKungfuFighter::Input_KeySlot_G()
{
	Super::Input_KeySlot_G();

	switch (GetCharacterState())
	{
	case ESceneUnitState::NonCombat:
	case ESceneUnitState::Combat:
		PaJinMu();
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

void AKungfuFighter::Input_KeySlot_B()
{
	Super::Input_KeySlot_B();
}

// Called when the game starts or when spawned

void AKungfuFighter::BeginPlay()
{
	Super::BeginPlay();

	/*
		Super::GetSceneUnitInform().__UnitClass = EClassInform::KungfuFighter;
		Super::GetSceneUnitInform().__DamageDealt = 80.f;
		Super::GetSceneUnitInform().__DamageMitigation = 70.f;
		Super::GetSceneUnitInform().__CurrentHP = 1000.f;
		Super::GetSceneUnitInform().__MaximumHP = 1000.f;
		Super::GetSceneUnitInform().__CurrentMP = 1200.f;
		Super::GetSceneUnitInform().__MaximumMP = 1200.f;
	*/
}

void AKungfuFighter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	__AnimInstance = Cast<UKungfuFighterAnimInstance>(GetMesh()->GetAnimInstance());
	if (__AnimInstance)
	{
		__AnimInstance->OnMontageStarted.AddDynamic(this, &ASceneCharacter::OnAnimationMontageStarted);		// AnimMontage Sequence Blending
		__AnimInstance->OnMontageEnded.AddDynamic(this, &ASceneCharacter::OnAnimationMontageEnded);			// AnimMontage Sequence Blending

		__AnimInstance->SetAnimInstanceOwner(this);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AnimInstance is null. Animation events cannot be bound."));
	}
}

// Called every frame
void AKungfuFighter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CharacterMovementLock();
}

// Called to bind functionality to input
void AKungfuFighter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

