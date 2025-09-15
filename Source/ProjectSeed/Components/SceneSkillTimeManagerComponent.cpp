// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneSkillTimeManagerComponent.h"
#include "SceneEnabledSkillSequenceComponent.h"
#include "StatusAssistComponent.h"

#include "../SystemData/ClassDetailInformation.h"
#include "../Unit/Character/SceneCharacter.h"
#include "../Unit/Character/Player/Eastern/Class/BladeMaster.h"
#include "../Unit/Character/Player/Eastern/Class/KungfuFighter.h"
#include "../Unit/Character/Player/Eastern/AnimInstance/BladeMasterAnimInstance.h"
#include "../Unit/Character/Player/Eastern/AnimInstance/KungfuFighterAnimInstance.h"
#include "../Unit/Character/SceneCharacterAnimInstance.h"


// Sets default values for this component's properties
USceneSkillTimeManagerComponent::USceneSkillTimeManagerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

float& USceneSkillTimeManagerComponent::SetSceneSkillElapsedMaintainReference(int32 _Index, float _Value)
{
	GetSceneSkillElapsedMaintainReference(_Index) = _Value;

	return GetSceneSkillElapsedMaintainReference(_Index);
}

void USceneSkillTimeManagerComponent::SetTodoActionEnabledSkillTimer(const uint8 _Index) const
{
	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:
		switch (static_cast<EBladeMasterAnimationList>(_Index))
		{
		case EBladeMasterAnimationList::BlockingStandard:
			break;
		case EBladeMasterAnimationList::LegSlash:
			break;
		case EBladeMasterAnimationList::RushStandard:
			break;
		case EBladeMasterAnimationList::RushHideblade:
			break;
		case EBladeMasterAnimationList::TurningStrike:
			break;
		case EBladeMasterAnimationList::SixComboSlash:
			break;
		case EBladeMasterAnimationList::CounterSlash:
			break;
		case EBladeMasterAnimationList::MachSlash:
			break;
		case EBladeMasterAnimationList::DownBlocking:
			break;
		case EBladeMasterAnimationList::SequenceAttack:
			break;
		case EBladeMasterAnimationList::SequenceAttack0:
			break;
		case EBladeMasterAnimationList::SequenceAttack1:
			break;
		case EBladeMasterAnimationList::SequenceAttack2:
			break;
		case EBladeMasterAnimationList::Hack:
			break;
		case EBladeMasterAnimationList::TakeWing:
			break;
		case EBladeMasterAnimationList::Ascension:
			break;
		case EBladeMasterAnimationList::Batto:
			break;
		case EBladeMasterAnimationList::BodyBladeUnity:
			break;
		case EBladeMasterAnimationList::Stab:
			break;
		case EBladeMasterAnimationList::MidAirFiveComboSlash:
			break;
		case EBladeMasterAnimationList::Crash:
			break;
		case EBladeMasterAnimationList::LightningSmash:
			break;
		case EBladeMasterAnimationList::VitalSlash:
			break;
		case EBladeMasterAnimationList::CounterAttack_L:
			break;
		case EBladeMasterAnimationList::CounterAttack_R:
			break;
		case EBladeMasterAnimationList::UpperSlash:
			break;
		case EBladeMasterAnimationList::BlockingHideblade:
			break;
		case EBladeMasterAnimationList::AuhgumShield:
			break;
		case EBladeMasterAnimationList::BreakDragonAnnihilation:
			break;
		case EBladeMasterAnimationList::BackwardRoll:
			break;
		case EBladeMasterAnimationList::Escape:
			break;
		case EBladeMasterAnimationList::FullMoonSlash:
			break;
		case EBladeMasterAnimationList::DropDown:
			break;
		case EBladeMasterAnimationList::ForwardStep:
			break;
		case EBladeMasterAnimationList::BackStep:
			break;
		case EBladeMasterAnimationList::LeftStep:
			break;
		case EBladeMasterAnimationList::LeftStepDash:
			break;
		case EBladeMasterAnimationList::RightStep:
			break;
		case EBladeMasterAnimationList::RightStepDash:
			break;
		case EBladeMasterAnimationList::SoulBlast:
			break;
		case EBladeMasterAnimationList::GroundSplit:
			break;
		case EBladeMasterAnimationList::FlyingSwallowSword:
			break;
		case EBladeMasterAnimationList::FrontKick:
			break;
		case EBladeMasterAnimationList::GuardSoulBlade:
			break;
		case EBladeMasterAnimationList::DisturbSoulBlade:
			break;
		case EBladeMasterAnimationList::ShoulderCharge:
			break;
		case EBladeMasterAnimationList::WindyMoonSlash:
			break;
		case EBladeMasterAnimationList::SoulStunLight:
			break;
		case EBladeMasterAnimationList::RotateSoulBlade:
			break;
		case EBladeMasterAnimationList::DiffusionSoul:
			break;
		case EBladeMasterAnimationList::Pierce:
			break;
		case EBladeMasterAnimationList::Igiauhgum:
			break;
		case EBladeMasterAnimationList::YuSeongAnnihilation:
			break;
		case EBladeMasterAnimationList::Count:
			break;
		default:
			break;
		}

		break;
	case EClassInform::KungfuFighter:
		switch (static_cast<EKungfuFighterAnimationList>(_Index))
		{
		case EKungfuFighterAnimationList::CounterAttack:
			break;
		case EKungfuFighterAnimationList::CounterAttackFinish:
			break;
		case EKungfuFighterAnimationList::Windmill:
			break;
		case EKungfuFighterAnimationList::HeadButting:
			break;
		case EKungfuFighterAnimationList::WindKick:
			break;
		case EKungfuFighterAnimationList::DownCounter:
			break;
		case EKungfuFighterAnimationList::Fist:
			break;
		case EKungfuFighterAnimationList::LowKick:
			break;
		case EKungfuFighterAnimationList::Choke:
			break;
		case EKungfuFighterAnimationList::HeavyPunch:
			break;
		case EKungfuFighterAnimationList::SideSpinKick:
			break;
		case EKungfuFighterAnimationList::Armbar:
			break;
		case EKungfuFighterAnimationList::SequenceAttack:
			break;
		case EKungfuFighterAnimationList::SequenceAttack0:
			break;
		case EKungfuFighterAnimationList::SequenceAttack1:
			break;
		case EKungfuFighterAnimationList::SequenceAttack2:
			break;
		case EKungfuFighterAnimationList::MultiHitKick:
			break;
		case EKungfuFighterAnimationList::SubdueMultiHit:
			break;
		case EKungfuFighterAnimationList::DashUpper:
			break;
		case EKungfuFighterAnimationList::DragonKick:
			break;
		case EKungfuFighterAnimationList::AerialKick:
			break;
		case EKungfuFighterAnimationList::SkyKick:
			break;
		case EKungfuFighterAnimationList::DragonFist:
			break;
		case EKungfuFighterAnimationList::RedDragonFist:
			break;
		case EKungfuFighterAnimationList::DigStep:
			break;
		case EKungfuFighterAnimationList::UpperKick:
			break;
		case EKungfuFighterAnimationList::AirMartialDance:
			break;
		case EKungfuFighterAnimationList::TripleKick:
			break;
		case EKungfuFighterAnimationList::SideStepLeft:
			break;
		case EKungfuFighterAnimationList::SideStepRight:
			break;
		case EKungfuFighterAnimationList::ReSkyKick:
			break;
		case EKungfuFighterAnimationList::FinalAttack:
			break;
		case EKungfuFighterAnimationList::CrushBlow:
			break;
		case EKungfuFighterAnimationList::AbdomenAttack:
			break;
		case EKungfuFighterAnimationList::FrozenFist:
			break;
		case EKungfuFighterAnimationList::BackwardRoll:
			break;
		case EKungfuFighterAnimationList::DarkSoulWave:
			break;
		case EKungfuFighterAnimationList::OpenGate:
			break;
		case EKungfuFighterAnimationList::Subdue:
			break;
		case EKungfuFighterAnimationList::FlySubdue:
			break;
		case EKungfuFighterAnimationList::SubduingFinish:
			break;
		case EKungfuFighterAnimationList::Assault:
			break;
		case EKungfuFighterAnimationList::JumpAttack:
			break;
		case EKungfuFighterAnimationList::Escape:
			break;
		case EKungfuFighterAnimationList::DropDown:
			break;
		case EKungfuFighterAnimationList::ForwardStep:
			break;
		case EKungfuFighterAnimationList::BackStep:
			break;
		case EKungfuFighterAnimationList::LeftStep:
			break;
		case EKungfuFighterAnimationList::LeftStepDash:
			break;
		case EKungfuFighterAnimationList::RightStep:
			break;
		case EKungfuFighterAnimationList::RightStepDash:
			break;
		case EKungfuFighterAnimationList::AscentDragonKick:
			break;
		case EKungfuFighterAnimationList::BurstAbdomen:
			break;
		case EKungfuFighterAnimationList::ViolencePunch:
			break;
		case EKungfuFighterAnimationList::MartialDance:
			break;
		case EKungfuFighterAnimationList::CrashEnergy:
			break;
		case EKungfuFighterAnimationList::CrushGround:
			break;
		case EKungfuFighterAnimationList::PaJinMu:
			break;
		case EKungfuFighterAnimationList::YeomHwangPo:
			break;
		case EKungfuFighterAnimationList::NonCombatSwitchMontage:
			break;
		case EKungfuFighterAnimationList::Count:
			break;
		default:
			break;
		}

		break;
	}
}

void USceneSkillTimeManagerComponent::SetTodoActionElapsedSkillTimer(const uint8 _Index, float& _ReferenceTime) const
{
	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:

		switch (static_cast<EBladeMasterAnimationList>(_Index))
		{
		case EBladeMasterAnimationList::BlockingStandard:
			break;
		case EBladeMasterAnimationList::LegSlash:
			break;
		case EBladeMasterAnimationList::RushStandard:
			break;
		case EBladeMasterAnimationList::RushHideblade:
			break;
		case EBladeMasterAnimationList::TurningStrike:
			break;
		case EBladeMasterAnimationList::SixComboSlash:
			break;
		case EBladeMasterAnimationList::CounterSlash:
			break;
		case EBladeMasterAnimationList::MachSlash:
			break;
		case EBladeMasterAnimationList::DownBlocking:
			break;
		case EBladeMasterAnimationList::SequenceAttack:
			break;
		case EBladeMasterAnimationList::SequenceAttack0:
			break;
		case EBladeMasterAnimationList::SequenceAttack1:
			break;
		case EBladeMasterAnimationList::SequenceAttack2:
			break;
		case EBladeMasterAnimationList::Hack:
			break;
		case EBladeMasterAnimationList::TakeWing:
			break;
		case EBladeMasterAnimationList::Ascension:
			break;
		case EBladeMasterAnimationList::Batto:
			break;
		case EBladeMasterAnimationList::BodyBladeUnity:
			break;
		case EBladeMasterAnimationList::Stab:
			break;
		case EBladeMasterAnimationList::MidAirFiveComboSlash:
			break;
		case EBladeMasterAnimationList::Crash:
			break;
		case EBladeMasterAnimationList::LightningSmash:
			break;
		case EBladeMasterAnimationList::VitalSlash:
			break;
		case EBladeMasterAnimationList::CounterAttack_L:
			break;
		case EBladeMasterAnimationList::CounterAttack_R:
			break;
		case EBladeMasterAnimationList::UpperSlash:
			break;
		case EBladeMasterAnimationList::BlockingHideblade:
			break;
		case EBladeMasterAnimationList::AuhgumShield:
			break;
		case EBladeMasterAnimationList::BreakDragonAnnihilation:
			break;
		case EBladeMasterAnimationList::BackwardRoll:
			break;
		case EBladeMasterAnimationList::Escape:
			break;
		case EBladeMasterAnimationList::FullMoonSlash:
			break;
		case EBladeMasterAnimationList::DropDown:
			break;
		case EBladeMasterAnimationList::ForwardStep:
			break;
		case EBladeMasterAnimationList::BackStep:
			break;
		case EBladeMasterAnimationList::LeftStep:
			break;
		case EBladeMasterAnimationList::LeftStepDash:
			break;
		case EBladeMasterAnimationList::RightStep:
			break;
		case EBladeMasterAnimationList::RightStepDash:
			break;
		case EBladeMasterAnimationList::SoulBlast:
			break;
		case EBladeMasterAnimationList::GroundSplit:
			break;
		case EBladeMasterAnimationList::FlyingSwallowSword:
			break;
		case EBladeMasterAnimationList::FrontKick:
			break;
		case EBladeMasterAnimationList::GuardSoulBlade:
			break;
		case EBladeMasterAnimationList::DisturbSoulBlade:
			break;
		case EBladeMasterAnimationList::ShoulderCharge:
			break;
		case EBladeMasterAnimationList::WindyMoonSlash:
			break;
		case EBladeMasterAnimationList::SoulStunLight:
			break;
		case EBladeMasterAnimationList::RotateSoulBlade:
			break;
		case EBladeMasterAnimationList::DiffusionSoul:
			break;
		case EBladeMasterAnimationList::Pierce:
			_ReferenceTime -= Cast<ABladeMaster>(GetOwner())->GetPierceHit() * 5.f;
			Cast<ABladeMaster>(GetOwner())->SetPierceHit(0);
			Cast<ABladeMaster>(GetOwner())->SetPierceCount(0);
			break;
		case EBladeMasterAnimationList::Igiauhgum:
			break;
		case EBladeMasterAnimationList::YuSeongAnnihilation:
			break;
		case EBladeMasterAnimationList::Count:
			break;
		default:
			break;
		}
		break;

	case EClassInform::KungfuFighter:

		switch (static_cast<EKungfuFighterAnimationList>(_Index))
		{
		case EKungfuFighterAnimationList::CounterAttack:
			break;
		case EKungfuFighterAnimationList::CounterAttackFinish:
			break;
		case EKungfuFighterAnimationList::Windmill:
			break;
		case EKungfuFighterAnimationList::HeadButting:
			break;
		case EKungfuFighterAnimationList::WindKick:
			break;
		case EKungfuFighterAnimationList::DownCounter:
			break;
		case EKungfuFighterAnimationList::Fist:
			break;
		case EKungfuFighterAnimationList::LowKick:
			break;
		case EKungfuFighterAnimationList::Choke:
			break;
		case EKungfuFighterAnimationList::HeavyPunch:
			break;
		case EKungfuFighterAnimationList::SideSpinKick:
			break;
		case EKungfuFighterAnimationList::Armbar:
			break;
		case EKungfuFighterAnimationList::SequenceAttack:
			break;
		case EKungfuFighterAnimationList::SequenceAttack0:
			break;
		case EKungfuFighterAnimationList::SequenceAttack1:
			break;
		case EKungfuFighterAnimationList::SequenceAttack2:
			break;
		case EKungfuFighterAnimationList::MultiHitKick:
			break;
		case EKungfuFighterAnimationList::SubdueMultiHit:
			break;
		case EKungfuFighterAnimationList::DashUpper:
			break;
		case EKungfuFighterAnimationList::DragonKick:
			break;
		case EKungfuFighterAnimationList::AerialKick:
			break;
		case EKungfuFighterAnimationList::SkyKick:
			break;
		case EKungfuFighterAnimationList::DragonFist:
			break;
		case EKungfuFighterAnimationList::RedDragonFist:
			break;
		case EKungfuFighterAnimationList::DigStep:
			break;
		case EKungfuFighterAnimationList::UpperKick:
			break;
		case EKungfuFighterAnimationList::AirMartialDance:
			break;
		case EKungfuFighterAnimationList::TripleKick:
			break;
		case EKungfuFighterAnimationList::SideStepLeft:
			break;
		case EKungfuFighterAnimationList::SideStepRight:
			break;
		case EKungfuFighterAnimationList::ReSkyKick:
			break;
		case EKungfuFighterAnimationList::FinalAttack:
			break;
		case EKungfuFighterAnimationList::CrushBlow:
			break;
		case EKungfuFighterAnimationList::AbdomenAttack:
			break;
		case EKungfuFighterAnimationList::FrozenFist:
			break;
		case EKungfuFighterAnimationList::BackwardRoll:
			break;
		case EKungfuFighterAnimationList::DarkSoulWave:
			break;
		case EKungfuFighterAnimationList::OpenGate:
			break;
		case EKungfuFighterAnimationList::Subdue:
			break;
		case EKungfuFighterAnimationList::FlySubdue:
			break;
		case EKungfuFighterAnimationList::SubduingFinish:
			break;
		case EKungfuFighterAnimationList::Assault:
			break;
		case EKungfuFighterAnimationList::JumpAttack:
			break;
		case EKungfuFighterAnimationList::Escape:
			break;
		case EKungfuFighterAnimationList::DropDown:
			break;
		case EKungfuFighterAnimationList::ForwardStep:
			break;
		case EKungfuFighterAnimationList::BackStep:
			break;
		case EKungfuFighterAnimationList::LeftStep:
			break;
		case EKungfuFighterAnimationList::LeftStepDash:
			break;
		case EKungfuFighterAnimationList::RightStep:
			break;
		case EKungfuFighterAnimationList::RightStepDash:
			break;
		case EKungfuFighterAnimationList::AscentDragonKick:
			break;
		case EKungfuFighterAnimationList::BurstAbdomen:
			break;
		case EKungfuFighterAnimationList::ViolencePunch:
			break;
		case EKungfuFighterAnimationList::MartialDance:
			break;
		case EKungfuFighterAnimationList::CrushGround:
			break;
		case EKungfuFighterAnimationList::PaJinMu:
			break;
		case EKungfuFighterAnimationList::YeomHwangPo:
			break;
		case EKungfuFighterAnimationList::Count:
			break;
		default:
			break;
		}
		break;
	}
}

void USceneSkillTimeManagerComponent::SetTodoMaintainElapsedSkillTimer(const uint8 _Index) const
{
	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:

		switch (static_cast<EBladeMasterAnimationList>(_Index))
		{
		case EBladeMasterAnimationList::BlockingStandard:
			break;
		case EBladeMasterAnimationList::LegSlash:
			break;
		case EBladeMasterAnimationList::RushStandard:
			break;
		case EBladeMasterAnimationList::RushHideblade:
			break;
		case EBladeMasterAnimationList::TurningStrike:
			break;
		case EBladeMasterAnimationList::SixComboSlash:
			break;
		case EBladeMasterAnimationList::CounterSlash:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayCounterSlashFinishMontage();
			break;
		case EBladeMasterAnimationList::MachSlash:
			break;
		case EBladeMasterAnimationList::DownBlocking:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayDownBlockingFinishMontage();
			break;
		case EBladeMasterAnimationList::SequenceAttack:
			break;
		case EBladeMasterAnimationList::SequenceAttack0:
			break;
		case EBladeMasterAnimationList::SequenceAttack1:
			break;
		case EBladeMasterAnimationList::SequenceAttack2:
			break;
		case EBladeMasterAnimationList::Hack:
			break;
		case EBladeMasterAnimationList::TakeWing:
			break;
		case EBladeMasterAnimationList::Ascension:
			break;
		case EBladeMasterAnimationList::Batto:
			break;
		case EBladeMasterAnimationList::BodyBladeUnity:
			break;
		case EBladeMasterAnimationList::Stab:
			break;
		case EBladeMasterAnimationList::MidAirFiveComboSlash:
			break;
		case EBladeMasterAnimationList::Crash:
			break;
		case EBladeMasterAnimationList::LightningSmash:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayLightningSmashFinishMontage();
			break;
		case EBladeMasterAnimationList::VitalSlash:
			break;
		case EBladeMasterAnimationList::CounterAttack_L:
			break;
		case EBladeMasterAnimationList::CounterAttack_R:
			break;
		case EBladeMasterAnimationList::UpperSlash:
			break;
		case EBladeMasterAnimationList::BlockingHideblade:
			break;
		case EBladeMasterAnimationList::AuhgumShield:
			break;
		case EBladeMasterAnimationList::BreakDragonAnnihilation:
			break;
		case EBladeMasterAnimationList::BackwardRoll:
			break;
		case EBladeMasterAnimationList::Escape:
			break;
		case EBladeMasterAnimationList::FullMoonSlash:
			break;
		case EBladeMasterAnimationList::DropDown:
			break;
		case EBladeMasterAnimationList::ForwardStep:
			break;
		case EBladeMasterAnimationList::BackStep:
			break;
		case EBladeMasterAnimationList::LeftStep:
			break;
		case EBladeMasterAnimationList::LeftStepDash:
			break;
		case EBladeMasterAnimationList::RightStep:
			break;
		case EBladeMasterAnimationList::RightStepDash:
			break;
		case EBladeMasterAnimationList::SoulBlast:
			break;
		case EBladeMasterAnimationList::GroundSplit:
			break;
		case EBladeMasterAnimationList::FlyingSwallowSword:
			break;
		case EBladeMasterAnimationList::FrontKick:
			break;
		case EBladeMasterAnimationList::GuardSoulBlade:
			break;
		case EBladeMasterAnimationList::DisturbSoulBlade:
			break;
		case EBladeMasterAnimationList::ShoulderCharge:
			break;
		case EBladeMasterAnimationList::WindyMoonSlash:
			break;
		case EBladeMasterAnimationList::SoulStunLight:
			break;
		case EBladeMasterAnimationList::RotateSoulBlade:
			break;
		case EBladeMasterAnimationList::DiffusionSoul:
			if (__SceneEnabledSkillSequenceComponent->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SoulBlast)) == false)
				Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayDiffusionSoulFinishMontage();
			break;
		case EBladeMasterAnimationList::Pierce:
			break;
		case EBladeMasterAnimationList::Igiauhgum:
			break;
		case EBladeMasterAnimationList::YuSeongAnnihilation:
			break;
		case EBladeMasterAnimationList::Count:
			break;
		default:
			break;
		}
		break;

	case EClassInform::KungfuFighter:

		switch (static_cast<EKungfuFighterAnimationList>(_Index))
		{
		case EKungfuFighterAnimationList::CounterAttack:
			Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->PlayCounterAttackFinishMontage();
			break;
		case EKungfuFighterAnimationList::CounterAttackFinish:
			break;
		case EKungfuFighterAnimationList::Windmill:
			break;
		case EKungfuFighterAnimationList::HeadButting:
			break;
		case EKungfuFighterAnimationList::WindKick:
			break;
		case EKungfuFighterAnimationList::DownCounter:
			break;
		case EKungfuFighterAnimationList::Fist:
			break;
		case EKungfuFighterAnimationList::LowKick:
			break;
		case EKungfuFighterAnimationList::Choke:
			break;
		case EKungfuFighterAnimationList::HeavyPunch:
			break;
		case EKungfuFighterAnimationList::SideSpinKick:
			break;
		case EKungfuFighterAnimationList::Armbar:
			break;
		case EKungfuFighterAnimationList::SequenceAttack:
			break;
		case EKungfuFighterAnimationList::SequenceAttack0:
			break;
		case EKungfuFighterAnimationList::SequenceAttack1:
			break;
		case EKungfuFighterAnimationList::SequenceAttack2:
			break;
		case EKungfuFighterAnimationList::MultiHitKick:
			break;
		case EKungfuFighterAnimationList::SubdueMultiHit:
			break;
		case EKungfuFighterAnimationList::DashUpper:
			break;
		case EKungfuFighterAnimationList::DragonKick:
			break;
		case EKungfuFighterAnimationList::AerialKick:
			break;
		case EKungfuFighterAnimationList::SkyKick:
			break;
		case EKungfuFighterAnimationList::DragonFist:
			break;
		case EKungfuFighterAnimationList::RedDragonFist:
			break;
		case EKungfuFighterAnimationList::DigStep:
			break;
		case EKungfuFighterAnimationList::UpperKick:
			break;
		case EKungfuFighterAnimationList::AirMartialDance:
			break;
		case EKungfuFighterAnimationList::TripleKick:
			break;
		case EKungfuFighterAnimationList::SideStepLeft:
			break;
		case EKungfuFighterAnimationList::SideStepRight:
			break;
		case EKungfuFighterAnimationList::ReSkyKick:
			break;
		case EKungfuFighterAnimationList::FinalAttack:
			break;
		case EKungfuFighterAnimationList::CrushBlow:
			break;
		case EKungfuFighterAnimationList::AbdomenAttack:
			break;
		case EKungfuFighterAnimationList::FrozenFist:
			break;
		case EKungfuFighterAnimationList::BackwardRoll:
			break;
		case EKungfuFighterAnimationList::DarkSoulWave:
			break;
		case EKungfuFighterAnimationList::OpenGate:
			break;
		case EKungfuFighterAnimationList::Subdue:
			if (__SceneEnabledSkillSequenceComponent->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Choke)) == false &&
				__SceneEnabledSkillSequenceComponent->IsSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::Armbar)) == false)
				Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->PlaySubdueFinishMontage();
			break;
		case EKungfuFighterAnimationList::FlySubdue:
			break;
		case EKungfuFighterAnimationList::SubduingFinish:
			break;
		case EKungfuFighterAnimationList::Assault:
			break;
		case EKungfuFighterAnimationList::JumpAttack:
			break;
		case EKungfuFighterAnimationList::Escape:
			break;
		case EKungfuFighterAnimationList::DropDown:
			break;
		case EKungfuFighterAnimationList::ForwardStep:
			break;
		case EKungfuFighterAnimationList::BackStep:
			break;
		case EKungfuFighterAnimationList::LeftStep:
			break;
		case EKungfuFighterAnimationList::LeftStepDash:
			break;
		case EKungfuFighterAnimationList::RightStep:
			break;
		case EKungfuFighterAnimationList::RightStepDash:
			break;
		case EKungfuFighterAnimationList::AscentDragonKick:
			break;
		case EKungfuFighterAnimationList::BurstAbdomen:
			break;
		case EKungfuFighterAnimationList::ViolencePunch:
			break;
		case EKungfuFighterAnimationList::MartialDance:
			break;
		case EKungfuFighterAnimationList::CrushGround:
			break;
		case EKungfuFighterAnimationList::PaJinMu:
			break;
		case EKungfuFighterAnimationList::YeomHwangPo:
			break;
		case EKungfuFighterAnimationList::Count:
			break;
		default:
			break;
		}
		break;
	}
}

void USceneSkillTimeManagerComponent::SetTodoCrowdControlDebuffElapsedMaintainSkillTimer(const uint8 _Index)
{
	if (Cast<ASceneCharacter>(GetOwner())->GetCharacterState() == ESceneUnitState::Combat ||
		Cast<ASceneCharacter>(GetOwner())->GetCharacterState() == ESceneUnitState::NonCombat ||
		Cast<ASceneCharacter>(GetOwner())->GetCharacterState() != static_cast<ESceneUnitState>(_Index))
		return;

	switch (static_cast<ESceneUnitState>(_Index))
	{
	case ESceneUnitState::NonCombat:
		break;
	case ESceneUnitState::Combat:
		break;
	case ESceneUnitState::Air:
		Cast<USceneCharacterAnimInstance>(Cast<ASceneUnit>(GetOwner())->GetMesh()->GetAnimInstance())->PlayFeedbackDownBackLoopingMontage();
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Down, 1.f);
		break;
	case ESceneUnitState::Knockback:
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Down, 1.f);
		break;
	case ESceneUnitState::Meditation:
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Combat);
		break;
	case ESceneUnitState::Die:
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Combat);
		break;
	case ESceneUnitState::Subdue:		// Debuff°¡ ¾Æ´Ô
		break;
	case ESceneUnitState::Subdued:
		Cast<USceneCharacterAnimInstance>(Cast<ASceneUnit>(GetOwner())->GetMesh()->GetAnimInstance())->PlayFeedbackSubdueFinishMontage();
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Combat);
		break;
	case ESceneUnitState::Down:
		Cast<USceneCharacterAnimInstance>(Cast<ASceneUnit>(GetOwner())->GetMesh()->GetAnimInstance())->PlayFeedbackDownBackFinishMontage();
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Combat);
		break;
	case ESceneUnitState::Groggy:
		Cast<USceneCharacterAnimInstance>(Cast<ASceneUnit>(GetOwner())->GetMesh()->GetAnimInstance())->PlayFeedbackGroggyFinishMontage();
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Combat);
		break;
	case ESceneUnitState::Stun:
		SetCharacterStateAndCCElapsedTime(ESceneUnitState::Combat);
		break;
	case ESceneUnitState::Count:
		break;
	default:
		break;
	}
}

void USceneSkillTimeManagerComponent::SetCharacterStateAndCCElapsedTime(ESceneUnitState _State, float _CCDebuffTime)
{
	Cast<ASceneCharacter>(GetOwner())->SetCharacterState(_State);
	SetSceneCCDebuffElapsedMaintainTimeReference(static_cast<uint32>(_State), _CCDebuffTime);
}

// Called when the game starts
void USceneSkillTimeManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	__SceneEnabledSkillSequenceComponent = Cast<ASceneUnit>(GetOwner())->GetSceneEnabledSkillSequenceComponent();

	PostInitialization();
}


// Called every frame
void USceneSkillTimeManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateSkillSequenceTimer(DeltaTime);
}

void USceneSkillTimeManagerComponent::BladeMasterInitialize()
{
	__SceneSkillLimitTime.Init(0.f, static_cast<uint8>(EBladeMasterAnimationList::Count));
	__SceneSkillElapsedTime.Init(0.f, static_cast<uint8>(EBladeMasterAnimationList::Count));
	__SceneSkillMaintainLimit.Init(0.f, static_cast<uint8>(EBladeMasterAnimationList::Count));
	__SceneSkillElapsedMaintain.Init(0.f, static_cast<uint8>(EBladeMasterAnimationList::Count));
	__SceneSkillMaintainFinishePlayedAnimation.Init(false, static_cast<uint8>(EBladeMasterAnimationList::Count));

	auto StatusTable = Cast<ASceneUnit>(GetOwner())->GetStatusAssistComponent()->GetSkillDataTable();

	for (int32 i = 0; i < __SceneSkillLimitTime.Num(); i++)
	{
		switch (static_cast<EBladeMasterAnimationList>(i))
		{
		case EBladeMasterAnimationList::BlockingStandard:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BlockingStandard)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::LegSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::LegSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::RushStandard:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RushStandard)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::RushHideblade:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RushHideblade)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::TurningStrike:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::TurningStrike)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::SixComboSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SixComboSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::CounterSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::CounterSlash)].__SceneSkillLimitAndMaintainLimit.X;
			__SceneSkillMaintainLimit[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::CounterSlash)].__SceneSkillLimitAndMaintainLimit.Y;
			break;
		case EBladeMasterAnimationList::MachSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::MachSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::DownBlocking:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DownBlocking)].__SceneSkillLimitAndMaintainLimit.X;
			__SceneSkillMaintainLimit[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DownBlocking)].__SceneSkillLimitAndMaintainLimit.Y;
			break;
		case EBladeMasterAnimationList::SequenceAttack:
		case EBladeMasterAnimationList::SequenceAttack0:
		case EBladeMasterAnimationList::SequenceAttack1:
		case EBladeMasterAnimationList::SequenceAttack2:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Hack:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Hack)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::TakeWing:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::TakeWing)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Ascension:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Ascension)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Batto:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Batto)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::BodyBladeUnity:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BodyBladeUnity)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Stab:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Stab)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::MidAirFiveComboSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::MidAirFiveComboSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Crash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Crash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::LightningSmash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::LightningSmash)].__SceneSkillLimitAndMaintainLimit.X;
			__SceneSkillMaintainLimit[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::LightningSmash)].__SceneSkillLimitAndMaintainLimit.Y;
			break;
		case EBladeMasterAnimationList::VitalSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::VitalSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::CounterAttack_L:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_L)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::CounterAttack_R:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::CounterAttack_R)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::UpperSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::UpperSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::BlockingHideblade:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BlockingHideblade)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::AuhgumShield:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::AuhgumShield)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::BreakDragonAnnihilation:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BreakDragonAnnihilation)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::BackwardRoll:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BackwardRoll)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Escape:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Escape)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::FullMoonSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::FullMoonSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::DropDown:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DropDown)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::ForwardStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::ForwardStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::BackStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BackStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::LeftStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::LeftStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::LeftStepDash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::LeftStepDash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::RightStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RightStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::RightStepDash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RightStepDash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::SoulBlast:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SoulBlast)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::GroundSplit:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::GroundSplit)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::FlyingSwallowSword:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::FlyingSwallowSword)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::FrontKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::FrontKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::GuardSoulBlade:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::GuardSoulBlade)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::DisturbSoulBlade:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DisturbSoulBlade)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::ShoulderCharge:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::ShoulderCharge)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::WindyMoonSlash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::WindyMoonSlash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::SoulStunLight:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SoulStunLight)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::RotateSoulBlade:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RotateSoulBlade)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::DiffusionSoul:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)].__SceneSkillLimitAndMaintainLimit.X;
			__SceneSkillMaintainLimit[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)].__SceneSkillLimitAndMaintainLimit.Y;
			break;
		case EBladeMasterAnimationList::Pierce:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Pierce)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Igiauhgum:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Igiauhgum)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::YuSeongAnnihilation:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::YuSeongAnnihilation)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EBladeMasterAnimationList::Count:
			break;
		default:
			break;
		}
	}
}

void USceneSkillTimeManagerComponent::KungfuFighterInitialize()
{
	__SceneSkillLimitTime.Init(0.f, static_cast<uint8>(EKungfuFighterAnimationList::Count));
	__SceneSkillElapsedTime.Init(0.f, static_cast<uint8>(EKungfuFighterAnimationList::Count));
	__SceneSkillMaintainLimit.Init(0.f, static_cast<uint8>(EKungfuFighterAnimationList::Count));
	__SceneSkillElapsedMaintain.Init(0.f, static_cast<uint8>(EKungfuFighterAnimationList::Count));
	__SceneSkillMaintainFinishePlayedAnimation.Init(false, static_cast<uint8>(EKungfuFighterAnimationList::Count));

	auto StatusTable = Cast<ASceneUnit>(GetOwner())->GetStatusAssistComponent()->GetSkillDataTable();

	for (int32 i = 0; i < __SceneSkillLimitTime.Num(); i++)
	{
		switch (static_cast<EKungfuFighterAnimationList>(i))
		{
		case EKungfuFighterAnimationList::CounterAttack:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::CounterAttack)].__SceneSkillLimitAndMaintainLimit.X;
			__SceneSkillMaintainLimit[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::CounterAttack)].__SceneSkillLimitAndMaintainLimit.Y;
			break;
		case EKungfuFighterAnimationList::Windmill:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Windmill)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::HeadButting:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::HeadButting)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::WindKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::WindKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::DownCounter:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DownCounter)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::Fist:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Fist)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::LowKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::LowKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::Choke:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Choke)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::HeavyPunch:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::HeavyPunch)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::SideSpinKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SideSpinKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::Armbar:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Armbar)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::SequenceAttack:
		case EKungfuFighterAnimationList::SequenceAttack0:
		case EKungfuFighterAnimationList::SequenceAttack1:
		case EKungfuFighterAnimationList::SequenceAttack2:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::MultiHitKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::MultiHitKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::SubdueMultiHit:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SubdueMultiHit)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::DashUpper:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DashUpper)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::DragonKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DragonKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::AerialKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AerialKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::SkyKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SkyKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::DragonFist:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DragonFist)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::RedDragonFist:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::RedDragonFist)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::DigStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DigStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::UpperKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::UpperKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::AirMartialDance:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AirMartialDance)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::TripleKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::TripleKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::SideStepLeft:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SideStepLeft)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::SideStepRight:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SideStepRight)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::ReSkyKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::ReSkyKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::FinalAttack:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::FinalAttack)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::CrushBlow:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::CrushBlow)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::AbdomenAttack:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AbdomenAttack)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::FrozenFist:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::FrozenFist)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::BackwardRoll:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::BackwardRoll)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::DarkSoulWave:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DarkSoulWave)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::OpenGate:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::OpenGate)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::Subdue:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Subdue)].__SceneSkillLimitAndMaintainLimit.X;
			__SceneSkillMaintainLimit[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Subdue)].__SceneSkillLimitAndMaintainLimit.Y;
			break;
		case EKungfuFighterAnimationList::FlySubdue:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::FlySubdue)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::SubduingFinish:
			break;
		case EKungfuFighterAnimationList::Assault:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Assault)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::JumpAttack:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::JumpAttack)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::Escape:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Escape)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::DropDown:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DropDown)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::ForwardStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::ForwardStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::BackStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::BackStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::LeftStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::LeftStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::LeftStepDash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::LeftStepDash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::RightStep:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::RightStep)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::RightStepDash:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::RightStepDash)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::AscentDragonKick:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AscentDragonKick)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::BurstAbdomen:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::BurstAbdomen)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::ViolencePunch:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::ViolencePunch)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::MartialDance:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::MartialDance)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::CrushGround:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::CrushGround)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::PaJinMu:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::PaJinMu)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::YeomHwangPo:
			__SceneSkillLimitTime[i] = StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::YeomHwangPo)].__SceneSkillLimitAndMaintainLimit.X;
			break;
		case EKungfuFighterAnimationList::Count:
			break;
		default:
			break;
		}
	}
}

void USceneSkillTimeManagerComponent::PostInitialization()
{
	__SceneCCDebuffElapsedMaintain.Init(0.f, static_cast<uint8>(ESceneUnitState::Count));

	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:
		BladeMasterInitialize();
		break;
	case EClassInform::KungfuFighter:
		KungfuFighterInitialize();
		break;
	default:
		break;
	}
}

void USceneSkillTimeManagerComponent::UpdateSkillSequenceTimer(const float _DeltaTime)
{
	for (int32 i = 0; i < Cast<ASceneUnit>(GetOwner())->GetSceneEnabledSkillSequenceComponent()->GetSkillDisable().Num(); i++)
	{
		if (Cast<ASceneUnit>(GetOwner())->GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(i))
		{
			// Skill CoolTime
			if (__SceneSkillElapsedTime[i] > 0.f)
			{
				// DeltaTime Skill, Maintain Decrease
				SetTodoActionElapsedSkillTimer(i, __SceneSkillElapsedTime[i]);
				__SceneSkillElapsedTime[i] -= _DeltaTime;
			}
			else
			{
				SetSceneSkillElapsedTime(i, 0.f);
				Cast<ASceneUnit>(GetOwner())->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(i) = false;
				SystemLogMessage(TEXT("Skill Enable"));
			}

			// Buff Effect
			if (__SceneSkillElapsedMaintain[i] > 0.f)
			{
				__SceneSkillElapsedMaintain[i] -= _DeltaTime;
			}
			else
			{
				// Maintain Buff Finished Timing
				if (IsSceneSkillMaintainFinishedPlayingAnimation(i) == false)
				{
					SetTodoMaintainElapsedSkillTimer(i);
					SceneSkillMaintainFinishedPlayingAnimationReference(i) = true;
				}
				SetSceneSkillElapsedMaintainReference(i, 0.f);
			}
		}
		else
		{
			SetSceneSkillElapsedTime(i, 0.f);
			SceneSkillMaintainFinishedPlayingAnimationReference(i) = false;
		}
	}

	for (int32 i = 0; i < __SceneCCDebuffElapsedMaintain.Num(); i++)
	{
		// CC Debuff Maintain
		if (__SceneCCDebuffElapsedMaintain[i] > 0.f)
		{
			__SceneCCDebuffElapsedMaintain[i] -= _DeltaTime;
		}
		else
		{
			SetTodoCrowdControlDebuffElapsedMaintainSkillTimer(i);
			SetSceneCCDebuffElapsedMaintainTimeReference(i, 0.f);
		}
	}
}
