// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneEnabledSkillSequenceComponent.h"
#include "SceneSkillTimeManagerComponent.h"
#include "PhysicsMovementEventComponent.h"
#include "SocketComponent.h"
#include "../SystemData/ClassDetailInformation.h"

#include "../Unit/Character/SceneCharacter.h"
#include "../Unit/Character/Player/Eastern/Class/BladeMaster.h"
#include "../Unit/Character/Player/Eastern/Class/KungfuFighter.h"
#include "../Unit/Character/Player/Eastern/AnimInstance/BladeMasterAnimInstance.h"
#include "../Unit/Character/Player/Eastern/AnimInstance/KungfuFighterAnimInstance.h"

// Sets default values for this component's properties
USceneEnabledSkillSequenceComponent::USceneEnabledSkillSequenceComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void USceneEnabledSkillSequenceComponent::BeginPlay()
{
	Super::BeginPlay();

	__SceneSkillTimeManagerComponent = Cast<ASceneUnit>(GetOwner())->GetSceneSkillTimeManagerComponent();

	PostInitialization();
	InitRegisteredAnimationInform();
}


// Called every frame
void USceneEnabledSkillSequenceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateSkillUsedEnable();

	UpdateSkillAnimationDisable();
	UpdateMovingSkillAnimationDisable();
}

int32 USceneEnabledSkillSequenceComponent::GetActiveSkillSequence()
{
	UpdateSkillUsedEnable();

	int32 CurrentSkillSequence = 0;

	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:
		CurrentSkillSequence = static_cast<int32>(GetRegisteredPlayingBladeMasterAnimation());
		break;
	case EClassInform::KungfuFighter:
		CurrentSkillSequence = static_cast<int32>(GetRegisteredPlayingKungfuFighterAnimation());
		break;
	default:
		break;
	}

	return CurrentSkillSequence;
}

void USceneEnabledSkillSequenceComponent::InitRegisteredAnimationInform()
{
	SetRegisteredPlayingBladeMasterAnimation(EBladeMasterAnimationList::Count);
	SetRegisteredPlayingKungfuFighterAnimation(EKungfuFighterAnimationList::Count);
}

void USceneEnabledSkillSequenceComponent::InterruptedMontageConfirm(EClassInform _ClassInform, const FString& _NextStartMontageName)
{
	UAnimMontage* AnimMontage(nullptr);

	switch (_ClassInform)
	{
	case EClassInform::BladeMaster:
		AnimMontage = Cast<ABladeMaster>(GetOwner())->GetInterruptedMontage();
		break;
	case EClassInform::KungfuFighter:
		AnimMontage = Cast<AKungfuFighter>(GetOwner())->GetInterruptedMontage();
		break;
	default:
		break;
	}

	if (IsValid(AnimMontage))
	{
		if (AnimMontage->GetName().LeftChop(1) != _NextStartMontageName.LeftChop(1))
			Cast<APlayerCharacter>(GetOwner())->SetSequenceHitIndex(NULL);
	}
}

void USceneEnabledSkillSequenceComponent::PostInitialization()
{
	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:
		__SkillDisable.Init(false, static_cast<uint8>(EBladeMasterAnimationList::Count));
		__SkillTimeUsedEnabled.Init(false, static_cast<uint8>(EBladeMasterAnimationList::Count));
		__SkillUsed.Init(false, static_cast<uint8>(EBladeMasterAnimationList::Count));
		break;
	case EClassInform::KungfuFighter:
		__SkillDisable.Init(false, static_cast<uint8>(EKungfuFighterAnimationList::Count));
		__SkillTimeUsedEnabled.Init(false, static_cast<uint8>(EKungfuFighterAnimationList::Count));
		__SkillUsed.Init(false, static_cast<uint8>(EKungfuFighterAnimationList::Count));
		break;
	default:
		break;
	}

	RegistSkillAnimatedKeyValue();
}

void USceneEnabledSkillSequenceComponent::RegistSkillAnimatedKeyValue()
{
	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:
		// 1
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("BlockingStandard"), EBladeMasterAnimationList::BlockingStandard);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("LegSlash"), EBladeMasterAnimationList::LegSlash);

		// 2
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("RushStandard"), EBladeMasterAnimationList::RushStandard);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("RushHideblade"), EBladeMasterAnimationList::RushHideblade);

		// 3
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("TurningStrike"), EBladeMasterAnimationList::TurningStrike);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("SixComboSlash"), EBladeMasterAnimationList::SixComboSlash);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("CounterSlash"), EBladeMasterAnimationList::CounterSlash);

		// 4
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("MachSlash"), EBladeMasterAnimationList::MachSlash);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("DownBlocking"), EBladeMasterAnimationList::DownBlocking);

		// Left Click
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("SequenceAttack"), EBladeMasterAnimationList::SequenceAttack);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("SequenceAttack0"), EBladeMasterAnimationList::SequenceAttack0);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("SequenceAttack1"), EBladeMasterAnimationList::SequenceAttack1);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("SequenceAttack2"), EBladeMasterAnimationList::SequenceAttack2);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Hack"), EBladeMasterAnimationList::Hack);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("TakeWing"), EBladeMasterAnimationList::TakeWing);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Ascension"), EBladeMasterAnimationList::Ascension);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Batto"), EBladeMasterAnimationList::Batto);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("BodyBladeUnity"), EBladeMasterAnimationList::BodyBladeUnity);

		// Right Click
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Stab"), EBladeMasterAnimationList::Stab);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("MidAirFiveComboSlash"), EBladeMasterAnimationList::MidAirFiveComboSlash);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Crash"), EBladeMasterAnimationList::Crash);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("LightningSmash"), EBladeMasterAnimationList::LightningSmash);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("LightningSmashFinish"), EBladeMasterAnimationList::LightningSmashFinish);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("VitalSlash"), EBladeMasterAnimationList::VitalSlash);

		// Q
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("CounterAttack_L"), EBladeMasterAnimationList::CounterAttack_L);

		// E
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("CounterAttack_R"), EBladeMasterAnimationList::CounterAttack_R);

		// F
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("UpperSlash"), EBladeMasterAnimationList::UpperSlash);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("BlockingHideblade"), EBladeMasterAnimationList::BlockingHideblade);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("AuhgumShield"), EBladeMasterAnimationList::AuhgumShield);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("BreakDragonAnnihilation"), EBladeMasterAnimationList::BreakDragonAnnihilation);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("BackwardRoll"), EBladeMasterAnimationList::BackwardRoll);

		// Tab
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Escape"), EBladeMasterAnimationList::Escape);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("FullMoonSlash"), EBladeMasterAnimationList::FullMoonSlash);

		// S
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("DropDown"), EBladeMasterAnimationList::DropDown);

		// WW
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("ForwardStep"), EBladeMasterAnimationList::ForwardStep);

		// SS
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("BackStep"), EBladeMasterAnimationList::BackStep);

		// AA
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("LeftStep"), EBladeMasterAnimationList::LeftStep);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("LeftStepDash"), EBladeMasterAnimationList::LeftStepDash);

		// DD
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("RightStep"), EBladeMasterAnimationList::RightStep);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("RightStepDash"), EBladeMasterAnimationList::RightStepDash);

		// Z
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("SoulBlast"), EBladeMasterAnimationList::SoulBlast);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("GroundSplit"), EBladeMasterAnimationList::GroundSplit);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("FlyingSwallowSword"), EBladeMasterAnimationList::FlyingSwallowSword);

		// X
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("FrontKick"), EBladeMasterAnimationList::FrontKick);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("GuardSoulBlade"), EBladeMasterAnimationList::GuardSoulBlade);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("DisturbSoulBlade"), EBladeMasterAnimationList::DisturbSoulBlade);

		// C
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("ShoulderCharge"), EBladeMasterAnimationList::ShoulderCharge);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("WindyMoonSlash"), EBladeMasterAnimationList::WindyMoonSlash);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("SoulStunLight"), EBladeMasterAnimationList::SoulStunLight);

		// V
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("RotateSoulBlade"), EBladeMasterAnimationList::RotateSoulBlade);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("DiffusionSoul"), EBladeMasterAnimationList::DiffusionSoul);
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Pierce"), EBladeMasterAnimationList::Pierce);

		// G
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("Igiauhgum"), EBladeMasterAnimationList::Igiauhgum);

		// B
		__SkillAnimationKeyValueForBladeMaster.Emplace(TEXT("YuSeongAnnihilation"), EBladeMasterAnimationList::YuSeongAnnihilation);
		break;
	case EClassInform::KungfuFighter:
		// 1
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("CounterAttack"), EKungfuFighterAnimationList::CounterAttack);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("CounterAttackFinish"), EKungfuFighterAnimationList::CounterAttackFinish);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("Windmill"), EKungfuFighterAnimationList::Windmill);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("HeadButting"), EKungfuFighterAnimationList::HeadButting);

		// 2
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("DashUpper"), EKungfuFighterAnimationList::DashUpper);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("WindKick"), EKungfuFighterAnimationList::WindKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("DownCounter"), EKungfuFighterAnimationList::DownCounter);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("Fist"), EKungfuFighterAnimationList::Fist);

		// 3
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("LowKick"), EKungfuFighterAnimationList::LowKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("Choke"), EKungfuFighterAnimationList::Choke);

		// 4
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("HeavyPunch"), EKungfuFighterAnimationList::HeavyPunch);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SideSpinKick"), EKungfuFighterAnimationList::SideSpinKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("Armbar"), EKungfuFighterAnimationList::Armbar);

		// Left Click
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SequenceAttack"), EKungfuFighterAnimationList::SequenceAttack);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SequenceAttack0"), EKungfuFighterAnimationList::SequenceAttack0);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SequenceAttack1"), EKungfuFighterAnimationList::SequenceAttack1);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SequenceAttack2"), EKungfuFighterAnimationList::SequenceAttack2);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("MultiHitKick"), EKungfuFighterAnimationList::MultiHitKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SubdueMultiHit"), EKungfuFighterAnimationList::SubdueMultiHit);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("DragonKick"), EKungfuFighterAnimationList::DragonKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("AerialKick"), EKungfuFighterAnimationList::AerialKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SkyKick"), EKungfuFighterAnimationList::SkyKick);

		// Right Click
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("DragonFist"), EKungfuFighterAnimationList::DragonFist);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("RedDragonFist"), EKungfuFighterAnimationList::RedDragonFist);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("DigStep"), EKungfuFighterAnimationList::DigStep);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("UpperKick"), EKungfuFighterAnimationList::UpperKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("AirMartialDance"), EKungfuFighterAnimationList::AirMartialDance);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("TripleKick"), EKungfuFighterAnimationList::TripleKick);

		// Q
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SideStepLeft"), EKungfuFighterAnimationList::SideStepLeft);

		// E
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("SideStepRight"), EKungfuFighterAnimationList::SideStepRight);

		// F
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("ReSkyKick"), EKungfuFighterAnimationList::ReSkyKick);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("FinalAttack"), EKungfuFighterAnimationList::FinalAttack);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("CrushBlow"), EKungfuFighterAnimationList::CrushBlow);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("AbdomenAttack"), EKungfuFighterAnimationList::AbdomenAttack);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("FrozenFist"), EKungfuFighterAnimationList::FrozenFist);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("BackwardRoll"), EKungfuFighterAnimationList::BackwardRoll);

		// Tab
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("DarkSoulWave"), EKungfuFighterAnimationList::DarkSoulWave);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("OpenGate"), EKungfuFighterAnimationList::OpenGate);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("Subdue"), EKungfuFighterAnimationList::Subdue);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("FlySubdue"), EKungfuFighterAnimationList::FlySubdue);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("Assault"), EKungfuFighterAnimationList::Assault);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("JumpAttack"), EKungfuFighterAnimationList::JumpAttack);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("Escape"), EKungfuFighterAnimationList::Escape);

		// S
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("DropDown"), EKungfuFighterAnimationList::DropDown);

		// WW
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("ForwardStep"), EKungfuFighterAnimationList::ForwardStep);

		// SS
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("BackStep"), EKungfuFighterAnimationList::BackStep);

		// AA
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("LeftStep"), EKungfuFighterAnimationList::LeftStep);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("LeftStepDash"), EKungfuFighterAnimationList::LeftStepDash);

		// DD
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("RightStep"), EKungfuFighterAnimationList::RightStep);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("RightStepDash"), EKungfuFighterAnimationList::RightStepDash);

		// Z
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("AscentDragonKick"), EKungfuFighterAnimationList::AscentDragonKick);

		// X
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("BurstAbdomen"), EKungfuFighterAnimationList::BurstAbdomen);

		// C
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("ViolencePunch"), EKungfuFighterAnimationList::ViolencePunch);
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("MartialDance"), EKungfuFighterAnimationList::MartialDance);

		// V
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("CrushGround"), EKungfuFighterAnimationList::CrushGround);

		// G
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("PaJinMu"), EKungfuFighterAnimationList::PaJinMu);

		// B
		__SkillAnimationKeyValueForKungfuFighter.Emplace(TEXT("YeomHwangPo"), EKungfuFighterAnimationList::YeomHwangPo);
		break;
	}
}

void USceneEnabledSkillSequenceComponent::UpdateSkillAnimationDisable()
{
	for (auto disable : __SkillDisable)
	{
		if (disable)
		{
			Cast<ASceneCharacter>(GetOwner())->SetNonCombatState(false);
			Cast<ASceneCharacter>(GetOwner())->SetReleaseCombatConfirmTime(0.f);
			break;
		}
	}
}

void USceneEnabledSkillSequenceComponent::UpdateMovingSkillAnimationDisable()
{
	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:
		Cast<ASceneCharacter>(GetOwner())->SetMovingSkillAction(true);

		if (__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::ForwardStep)] == false &&
			__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::BackStep)] == false &&
			__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::LeftStep)] == false &&
			__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::RightStep)] == false)
		{
			Cast<ASceneCharacter>(GetOwner())->SetMovingSkillAction(false);
		}
		break;
	case EClassInform::KungfuFighter:
		Cast<ASceneCharacter>(GetOwner())->SetMovingSkillAction(true);

		if (__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::ForwardStep)] == false &&
			__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::BackStep)] == false &&
			__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::LeftStep)] == false &&
			__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::RightStep)] == false)
		{
			Cast<ASceneCharacter>(GetOwner())->SetMovingSkillAction(false);
		}
		break;
	default:
		break;
	}
}

void USceneEnabledSkillSequenceComponent::UpdateMontageFinish(const FString& _string)
{
	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:
		if (__SkillAnimationKeyValueForBladeMaster.Find(_string) == nullptr)		return;

		switch (*(__SkillAnimationKeyValueForBladeMaster.Find(_string)))
		{
		case EBladeMasterAnimationList::BlockingStandard:
			break;
		case EBladeMasterAnimationList::LegSlash:
			break;
		case EBladeMasterAnimationList::RushStandard:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayRushStandardFinishMontage();
			break;
		case EBladeMasterAnimationList::RushHideblade:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayRushStandardFinishMontage();
			break;
		case EBladeMasterAnimationList::TurningStrike:
			break;
		case EBladeMasterAnimationList::SixComboSlash:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlaySixComboSlashFinishMontage();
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
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayHackFinishMontage();
			break;
		case EBladeMasterAnimationList::TakeWing:
			break;
		case EBladeMasterAnimationList::Ascension:
			break;
		case EBladeMasterAnimationList::Batto:
			break;
		case EBladeMasterAnimationList::BodyBladeUnity:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayBodyBladeUnityFinishMontage();
			break;
		case EBladeMasterAnimationList::Stab:
			break;
		case EBladeMasterAnimationList::MidAirFiveComboSlash:
			break;
		case EBladeMasterAnimationList::Crash:
			break;
		case EBladeMasterAnimationList::LightningSmash:
			break;
		case EBladeMasterAnimationList::LightningSmashFinish:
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
			//	__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::ForwardStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetFrontStepDashConfirm(false);
			break;
		case EBladeMasterAnimationList::BackStep:
			//	__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::BackStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetRearStepDashConfirm(false);
			break;
		case EBladeMasterAnimationList::LeftStep:
			//	__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::LeftStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetLeftSideStepConfirm(false);
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetLeftSideStepDashConfirm(false);
			break;
		case EBladeMasterAnimationList::LeftStepDash:
			//	__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::LeftStepDash)] = false;
			break;
		case EBladeMasterAnimationList::RightStep:
			//	__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::RightStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetRightSideStepConfirm(false);
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetRightSideStepDashConfirm(false);
			break;
		case EBladeMasterAnimationList::RightStepDash:
			//	__SkillDisable[static_cast<uint8>(EBladeMasterAnimationList::RightStepDash)] = false;
			break;
		case EBladeMasterAnimationList::SoulBlast:
			__SceneSkillTimeManagerComponent->SetSceneSkillElapsedMaintainReference(static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul), NULL);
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
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->PlayWindyMoonSlashFinishMontage();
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
		if (__SkillAnimationKeyValueForKungfuFighter.Find(_string) == nullptr)		return;

		switch (*(__SkillAnimationKeyValueForKungfuFighter.Find(_string)))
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
			__SceneSkillTimeManagerComponent->SetSceneSkillElapsedMaintainReference(static_cast<uint8>(EKungfuFighterAnimationList::Subdue), NULL);
			Cast<ASceneCharacter>(GetOwner())->SetCharacterState(ESceneUnitState::Combat);
			break;
		case EKungfuFighterAnimationList::HeavyPunch:
			break;
		case EKungfuFighterAnimationList::SideSpinKick:
			break;
		case EKungfuFighterAnimationList::Armbar:
			__SceneSkillTimeManagerComponent->SetSceneSkillElapsedMaintainReference(static_cast<uint8>(EKungfuFighterAnimationList::Subdue), NULL);
			Cast<ASceneCharacter>(GetOwner())->SetCharacterState(ESceneUnitState::Combat);
			break;
		case EKungfuFighterAnimationList::SequenceAttack:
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
			//	__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::ForwardStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetFrontStepDashConfirm(false);
			break;
		case EKungfuFighterAnimationList::BackStep:
			//	__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::BackStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetRearStepDashConfirm(false);
			break;
		case EKungfuFighterAnimationList::LeftStep:
			//	__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::LeftStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetLeftSideStepConfirm(false);
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetLeftSideStepDashConfirm(false);
			break;
		case EKungfuFighterAnimationList::LeftStepDash:
			//	__skillEnabled[static_cast<uint8>(EKungfuFighterAnimationList::LeftStepDash)] = false;
			break;
		case EKungfuFighterAnimationList::RightStep:
			//	__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::RightStep)] = false;
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetRightSideStepConfirm(false);
			Cast<ASceneUnit>(GetOwner())->GetPhysicsMovementEventComponent()->SetRightSideStepDashConfirm(false);
			break;
		case EKungfuFighterAnimationList::RightStepDash:
			//	__SkillDisable[static_cast<uint8>(EKungfuFighterAnimationList::RightStepDash)] = false;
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
	default:
		break;
	}
}

bool USceneEnabledSkillSequenceComponent::ConfirmTransitionNextAnimatedState(const FString& _NextStartMontageName)
{
	bool returnValue = true;

	if (UAnimMontage* InterruptedAnimInstance = Cast<ASceneCharacter>(GetOwner())->GetInterruptedMontage())
	{
		FString InterruptedMontageName = InterruptedAnimInstance->GetName();

		switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
		{
		case EClassInform::BladeMaster:
			if (__SkillAnimationKeyValueForBladeMaster.Find(InterruptedMontageName) == nullptr)		break;

			switch (*(__SkillAnimationKeyValueForBladeMaster.Find(InterruptedMontageName)))
			{
			case EBladeMasterAnimationList::BlockingStandard:
				break;
			case EBladeMasterAnimationList::LegSlash:
				break;
			case EBladeMasterAnimationList::RushStandard:
				break;
			case EBladeMasterAnimationList::RushStandardFinish:
				break;
			case EBladeMasterAnimationList::RushHideblade:
				break;
			case EBladeMasterAnimationList::RushHidebladeFinish:
				break;
			case EBladeMasterAnimationList::TurningStrike:
				break;
			case EBladeMasterAnimationList::SixComboSlash:
				break;
			case EBladeMasterAnimationList::SixComboSlashFinish:
				break;
			case EBladeMasterAnimationList::CounterSlash:
				break;
			case EBladeMasterAnimationList::MachSlash:
				break;
			case EBladeMasterAnimationList::DownBlocking:
				break;
			case EBladeMasterAnimationList::SequenceAttack:
			case EBladeMasterAnimationList::SequenceAttack0:
			case EBladeMasterAnimationList::SequenceAttack1:
			case EBladeMasterAnimationList::SequenceAttack2:
				InterruptedMontageConfirm(EClassInform::BladeMaster, _NextStartMontageName);
				break;
			case EBladeMasterAnimationList::Hack:
				break;
			case EBladeMasterAnimationList::HackFinish:
				break;
			case EBladeMasterAnimationList::TakeWing:
				break;
			case EBladeMasterAnimationList::Ascension:
				break;
			case EBladeMasterAnimationList::Batto:
				break;
			case EBladeMasterAnimationList::BodyBladeUnity:
				break;
			case EBladeMasterAnimationList::BodyBladeUnityFinish:
				break;
			case EBladeMasterAnimationList::Stab:
				break;
			case EBladeMasterAnimationList::MidAirFiveComboSlash:
				break;
			case EBladeMasterAnimationList::Crash:
				break;
			case EBladeMasterAnimationList::LightningSmash:
				break;
			case EBladeMasterAnimationList::LightningSmashFinish:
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
			case EBladeMasterAnimationList::WindyMoonSlashFinish:
				break;
			case EBladeMasterAnimationList::SoulStunLight:
				break;
			case EBladeMasterAnimationList::RotateSoulBlade:
				break;
			case EBladeMasterAnimationList::DiffusionSoul:
				break;
			case EBladeMasterAnimationList::DiffusionSoulFinish:
				break;
			case EBladeMasterAnimationList::Pierce:
				break;
			case EBladeMasterAnimationList::Igiauhgum:
				break;
			case EBladeMasterAnimationList::YuSeongAnnihilation:
				break;
			case EBladeMasterAnimationList::NonCombatSwitchMontage:
				break;
			case EBladeMasterAnimationList::Count:
				break;
			default:
				break;
			}

			break;
		case EClassInform::KungfuFighter:
			if (__SkillAnimationKeyValueForKungfuFighter.Find(InterruptedMontageName) == nullptr)		break;

			switch (*(__SkillAnimationKeyValueForKungfuFighter.Find(InterruptedMontageName)))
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
				InterruptedMontageConfirm(EClassInform::KungfuFighter, _NextStartMontageName);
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
			case EKungfuFighterAnimationList::SequenceAttack0:
			case EKungfuFighterAnimationList::SequenceAttack1:
			case EKungfuFighterAnimationList::SequenceAttack2:
				InterruptedMontageConfirm(EClassInform::KungfuFighter, _NextStartMontageName);
				break;
			case EKungfuFighterAnimationList::MultiHitKick:
				break;
			case EKungfuFighterAnimationList::SubdueMultiHit:
				InterruptedMontageConfirm(EClassInform::KungfuFighter, _NextStartMontageName);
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
				InterruptedMontageConfirm(EClassInform::KungfuFighter, _NextStartMontageName);
				break;
			case EKungfuFighterAnimationList::RedDragonFist:
				InterruptedMontageConfirm(EClassInform::KungfuFighter, _NextStartMontageName);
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
		default:
			break;
		}

	}

	return returnValue;
}

bool USceneEnabledSkillSequenceComponent::ConfirmTransitionPrevAnimatedState(const FString& _PrevEndedMontageName)
{
	bool returnValue = true;

	switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
	{
	case EClassInform::BladeMaster:

		if (__SkillAnimationKeyValueForBladeMaster.Find(_PrevEndedMontageName) == nullptr)		break;

		switch (*(__SkillAnimationKeyValueForBladeMaster.Find(_PrevEndedMontageName)))
		{
		case EBladeMasterAnimationList::BlockingStandard:
			break;
		case EBladeMasterAnimationList::LegSlash:
			break;
		case EBladeMasterAnimationList::RushStandard:
			returnValue = false;
			break;
		case EBladeMasterAnimationList::RushStandardFinish:
			break;
		case EBladeMasterAnimationList::RushHideblade:
			returnValue = false;
			break;
		case EBladeMasterAnimationList::RushHidebladeFinish:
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
		case EBladeMasterAnimationList::SequenceAttack0:
		case EBladeMasterAnimationList::SequenceAttack1:
		case EBladeMasterAnimationList::SequenceAttack2:
			break;
		case EBladeMasterAnimationList::Hack:
			returnValue = false;
			break;
		case EBladeMasterAnimationList::HackFinish:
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
		case EBladeMasterAnimationList::LightningSmashFinish:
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
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->AnimNotify_ForwardStepDashConfirmFalse();
			break;
		case EBladeMasterAnimationList::BackStep:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->AnimNotify_RearStepDashConfirmFalse();
			break;
		case EBladeMasterAnimationList::LeftStep:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->AnimNotify_LeftSideStepConfirmFalse();
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->AnimNotify_LeftSideStepDashConfirmFalse();
			break;
		case EBladeMasterAnimationList::LeftStepDash:
			break;
		case EBladeMasterAnimationList::RightStep:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->AnimNotify_RightSideStepConfirmFalse();
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->AnimNotify_RightSideStepDashConfirmFalse();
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
			returnValue = false;
			break;
		case EBladeMasterAnimationList::WindyMoonSlashFinish:
			break;
		case EBladeMasterAnimationList::SoulStunLight:
			break;
		case EBladeMasterAnimationList::RotateSoulBlade:
			break;
		case EBladeMasterAnimationList::DiffusionSoul:
			break;
		case EBladeMasterAnimationList::Pierce:
			Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->AnimNotify_PierceConfirmFalse();

			if (Cast<ABladeMaster>(GetOwner())->GetAnimInstance()->GetPrevEnableMontage() == nullptr ||
				_PrevEndedMontageName != TEXT("Pierce"))
			{
				SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) = true;
			}

			returnValue = false;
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

		if (__SkillAnimationKeyValueForKungfuFighter.Find(_PrevEndedMontageName) == nullptr)	break;

		switch (*(__SkillAnimationKeyValueForKungfuFighter.Find(_PrevEndedMontageName)))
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
		case EKungfuFighterAnimationList::SequenceAttack0:
		case EKungfuFighterAnimationList::SequenceAttack1:
		case EKungfuFighterAnimationList::SequenceAttack2:
			break;
		case EKungfuFighterAnimationList::MultiHitKick:
			break;
		case EKungfuFighterAnimationList::SubdueMultiHit:
			returnValue = false;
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
			returnValue = false;
			break;
		case EKungfuFighterAnimationList::FlySubdue:
			returnValue = false;
			break;
		case EKungfuFighterAnimationList::SubduingFinish:
			break;
		case EKungfuFighterAnimationList::Assault:
			returnValue = false;
			break;
		case EKungfuFighterAnimationList::JumpAttack:
			break;
		case EKungfuFighterAnimationList::Escape:
			break;
		case EKungfuFighterAnimationList::DropDown:
			break;
		case EKungfuFighterAnimationList::ForwardStep:
			Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->AnimNotify_ForwardStepDashConfirmFalse();
			break;
		case EKungfuFighterAnimationList::BackStep:
			Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->AnimNotify_RearStepDashConfirmFalse();
			break;
		case EKungfuFighterAnimationList::LeftStep:
			Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->AnimNotify_LeftSideStepConfirmFalse();
			Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->AnimNotify_LeftSideStepDashConfirmFalse();
			break;
		case EKungfuFighterAnimationList::LeftStepDash:
			break;
		case EKungfuFighterAnimationList::RightStep:
			Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->AnimNotify_RightSideStepConfirmFalse();
			Cast<AKungfuFighter>(GetOwner())->GetAnimInstance()->AnimNotify_RightSideStepDashConfirmFalse();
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
	default:
		break;
	}

	return returnValue;
}

void USceneEnabledSkillSequenceComponent::UpdateSkillUsedEnable()
{
	for (uint8 i = 0; i < GetSkillTimeUsedEnabled().Num(); i++)
	{
		if (__SkillTimeUsedEnabled[i])
		{
			__SceneSkillTimeManagerComponent->ActiveSkillSequenceTimer(i);
			__SceneSkillTimeManagerComponent->ActiveSkillMaintainTimer(i);
			__SkillTimeUsedEnabled[i] = false;

			SetSkillDisable(i) = true;
		}
	}

	for (uint8 i = 0; i < __SkillUsed.Num(); i++)
	{
		if (__SkillUsed[i])
		{
			switch (Cast<ASceneCharacter>(GetOwner())->GetClassType())
			{
			case EClassInform::BladeMaster:
				SetRegisteredPlayingBladeMasterAnimation(static_cast<EBladeMasterAnimationList>(i));
				break;
			case EClassInform::KungfuFighter:
				SetRegisteredPlayingKungfuFighterAnimation(static_cast<EKungfuFighterAnimationList>(i));
				break;
			}

			__SkillUsed[i] = false;
		}
	}
}