// Fill out your copyright notice in the Description page of Project Settings.


#include "KungfuFighterAnimInstance.h"
#include "../Class/KungfuFighter.h"

#include "../../../../../Components/SceneEnabledSkillSequenceComponent.h"
#include "../../../../../Components/SceneSkillTimeManagerComponent.h"
#include "../../../../../Components/HitEventComponent.h"
#include "../../../../../Components/SocketComponent.h"
#include "../../../../../Components/LensEffectSystemComponent.h"
#include "../../../../../Components/PhysicsMovementEventComponent.h"
#include "../../../../../Components/StatusAssistComponent.h"

#include "../../../../../SystemData/SystemHelpers.h"
#include "../../../../../FXSystemEffect/FXParticlePoolingSubsystem.h"
#include "../../../../../FXSystemEffect/FXSystemEffect.h"

UKungfuFighterAnimInstance::UKungfuFighterAnimInstance()
{
	static ConstructorHelpers::FObjectFinder<UAnimMontage> nonCombatSwitchMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/NonCombatSwitch.NonCombatSwitch'"));
	if (nonCombatSwitchMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::NonCombatSwitchMontage, nonCombatSwitchMontage.Object);

	// 1
	static ConstructorHelpers::FObjectFinder<UAnimMontage> counterAttackMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/CounterAttack.CounterAttack'"));
	if (counterAttackMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::CounterAttack, counterAttackMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> counterAttackFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/CounterAttackFinish.CounterAttackFinish'"));
	if (counterAttackFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::CounterAttackFinish, counterAttackFinishMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> windmillMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/Windmill.Windmill'"));
	if (windmillMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::Windmill, windmillMontage.Object);

	// 2
	static ConstructorHelpers::FObjectFinder<UAnimMontage> windKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/WindKick.WindKick'"));
	if (windKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::WindKick, windKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> downCounterMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/DownCounter.DownCounter'"));
	if (downCounterMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::DownCounter, downCounterMontage.Object);

	// 3
	static ConstructorHelpers::FObjectFinder<UAnimMontage> lowKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/LowKick.LowKick'"));
	if (lowKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::LowKick, lowKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> chokeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/Choke.Choke'"));
	if (chokeMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::Choke, chokeMontage.Object);

	// 4
	static ConstructorHelpers::FObjectFinder<UAnimMontage> heavyPunchMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/HeavyPunch.HeavyPunch'"));
	if (heavyPunchMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::HeavyPunch, heavyPunchMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sideSpinKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/SideSpinKick.SideSpinKick'"));
	if (sideSpinKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SideSpinKick, sideSpinKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> armbarMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/Armbar.Armbar'"));
	if (armbarMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::Armbar, armbarMontage.Object);

	// Left Click
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sequenceAttack0(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/SequenceAttack0.SequenceAttack0'"));
	if (sequenceAttack0.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SequenceAttack0, sequenceAttack0.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sequenceAttack1(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/SequenceAttack1.SequenceAttack1'"));
	if (sequenceAttack1.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SequenceAttack1, sequenceAttack1.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sequenceAttack2(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/SequenceAttack2.SequenceAttack2'"));
	if (sequenceAttack2.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SequenceAttack2, sequenceAttack2.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> multiHitKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/MultiHitKick.MultiHitKick'"));
	if (multiHitKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::MultiHitKick, multiHitKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> dashUpperMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/DashUpper.DashUpper'"));
	if (dashUpperMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::DashUpper, dashUpperMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> dragonKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/DragonKick.DragonKick'"));
	if (dragonKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::DragonKick, dragonKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> aerialKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/AerialKick.AerialKick'"));
	if (aerialKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::AerialKick, aerialKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> skyKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/AerialKick.AerialKick'"));
	if (skyKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SkyKick, skyKickMontage.Object);

	// Right Click
	static ConstructorHelpers::FObjectFinder<UAnimMontage> dragonFistMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/DragonFist.DragonFist'"));
	if (dragonFistMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::DragonFist, dragonFistMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> redDragonFistMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/RedDragonFist.RedDragonFist'"));
	if (redDragonFistMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::RedDragonFist, redDragonFistMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> digStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/DigStep.DigStep'"));
	if (digStepMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::DigStep, digStepMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> upperKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/UpperKick.UpperKick'"));
	if (upperKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::UpperKick, upperKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> airMartialDanceMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/AirMartialDance.AirMartialDance'"));
	if (airMartialDanceMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::AirMartialDance, airMartialDanceMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> tripleKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/TripleKick.TripleKick'"));
	if (tripleKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::TripleKick, tripleKickMontage.Object);

	// Q
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sideStepLeftMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/SideStepLeft.SideStepLeft'"));
	if (sideStepLeftMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SideStepLeft, sideStepLeftMontage.Object);

	// E
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sideStepRightMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/SideStepRight.SideStepRight'"));
	if (sideStepRightMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SideStepRight, sideStepRightMontage.Object);

	// F
	static ConstructorHelpers::FObjectFinder<UAnimMontage> reSkyKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/ReSkyKick.ReSkyKick'"));
	if (reSkyKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::ReSkyKick, reSkyKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> finalAttackMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/FinalAttack.FinalAttack'"));
	if (finalAttackMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::FinalAttack, finalAttackMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> crushBlowMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/CrushBlow.CrushBlow'"));
	if (crushBlowMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::CrushBlow, crushBlowMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> abdomenAttackMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/AbdomenAttack.AbdomenAttack'"));
	if (abdomenAttackMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::AbdomenAttack, abdomenAttackMontage.Object);;
	static ConstructorHelpers::FObjectFinder<UAnimMontage> FrozenFistMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/FrozenFist.FrozenFist'"));
	if (FrozenFistMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::FrozenFist, FrozenFistMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> backwardRollMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/BackwardRoll.BackwardRoll'"));
	if (backwardRollMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::BackwardRoll, backwardRollMontage.Object);

	// Tab
	static ConstructorHelpers::FObjectFinder<UAnimMontage> darkSoulWaveMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/DarkSoulWave.DarkSoulWave'"));
	if (darkSoulWaveMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::DarkSoulWave, darkSoulWaveMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> openGateMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/OpenGate.OpenGate'"));
	if (openGateMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::OpenGate, openGateMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> subdueMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/Subdue.Subdue'"));
	if (subdueMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::Subdue, subdueMontage.Object);


	static ConstructorHelpers::FObjectFinder<UAnimMontage> subdueFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/SubdueFinish.SubdueFinish'"));
	if (subdueFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::SubduingFinish, subdueFinishMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> jumpAttackMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/JumpAttack.JumpAttack'"));
	if (jumpAttackMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::JumpAttack, jumpAttackMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> escapeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/Escape.Escape'"));
	if (escapeMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::Escape, escapeMontage.Object);

	// WW
	static ConstructorHelpers::FObjectFinder<UAnimMontage> forwardStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/ForwardStep.ForwardStep'"));
	if (forwardStepMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::ForwardStep, forwardStepMontage.Object);

	// SS
	static ConstructorHelpers::FObjectFinder<UAnimMontage> backStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/BackStep.BackStep'"));
	if (backStepMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::BackStep, backStepMontage.Object);

	// AA
	static ConstructorHelpers::FObjectFinder<UAnimMontage> leftStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/LeftStep.LeftStep'"));
	if (leftStepMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::LeftStep, leftStepMontage.Object);

	// DD
	static ConstructorHelpers::FObjectFinder<UAnimMontage> rightStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/RightStep.RightStep'"));
	if (rightStepMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::RightStep, rightStepMontage.Object);

	// Z
	static ConstructorHelpers::FObjectFinder<UAnimMontage> ascentDragonKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/AscentDragonKick.AscentDragonKick'"));
	if (ascentDragonKickMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::AscentDragonKick, ascentDragonKickMontage.Object);

	// X
	static ConstructorHelpers::FObjectFinder<UAnimMontage> burstAbdomenMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/BurstAbdomen.BurstAbdomen'"));
	if (burstAbdomenMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::BurstAbdomen, burstAbdomenMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> violencePunchMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/ViolencePunch.ViolencePunch'"));
	if (violencePunchMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::ViolencePunch, violencePunchMontage.Object);

	// C
	static ConstructorHelpers::FObjectFinder<UAnimMontage> martialDanceMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/MartialDance.MartialDance'"));
	if (martialDanceMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::MartialDance, martialDanceMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> crashEnergyMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/CrashEnergy.CrashEnergy'"));
	if (crashEnergyMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::CrashEnergy, crashEnergyMontage.Object);

	// V
	static ConstructorHelpers::FObjectFinder<UAnimMontage> crushGroundMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/CrushGround.CrushGround'"));
	if (crushGroundMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::CrushGround, crushGroundMontage.Object);

	// G
	static ConstructorHelpers::FObjectFinder<UAnimMontage> paJinMuMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/KungfuFighter/Animation/PaJinMu.PaJinMu'"));
	if (paJinMuMontage.Succeeded())
		__AnimationMontage.Emplace(EKungfuFighterAnimationList::PaJinMu, paJinMuMontage.Object);
}

void UKungfuFighterAnimInstance::AnimNotify_SceneHitEvent()
{
	if (!IsValid(__Player))
		return;

	std::tuple<FVector, FRotator, bool> ProjectileResult;
	auto StatusTable = __Player->GetStatusAssistComponent()->GetSkillDataTable();

	switch (static_cast<EKungfuFighterAnimationList>(__Player->GetSceneEnabledSkillSequenceComponent()->GetActiveSkillSequence()))
	{
	case EKungfuFighterAnimationList::CounterAttack:
		break;
	case EKungfuFighterAnimationList::CounterAttackFinish:
		break;
	case EKungfuFighterAnimationList::Windmill:
		// __Player->GetHitEventComponent()->ExecuteSkill(EFXSystemEffectList::Windmill, 10.f, FVector2D(0.f, 0.f), ESceneCollisionSweepByChannel::SweepMultiByChannel, ESceneCollisionShape::Capsule, FCollisionVolume(150.f));
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Windmill)]);
		break;
	case EKungfuFighterAnimationList::HeadButting:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::HeadButting)]);
		break;
	case EKungfuFighterAnimationList::WindKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::WindKick)]);
		break;
	case EKungfuFighterAnimationList::DownCounter:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DownCounter)]);
		break;
	case EKungfuFighterAnimationList::Fist:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Fist)]);
		break;
	case EKungfuFighterAnimationList::LowKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::LowKick)]);
		break;
	case EKungfuFighterAnimationList::Choke:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Choke)]);
		break;
	case EKungfuFighterAnimationList::HeavyPunch:
		// __Player->GetHitEventComponent()->ExecuteSkill(EFXSystemEffectList::HeavyPunch, 10.f, FVector2D(200.f, 2000.f), ESceneCollisionSweepByChannel::SweepMultiByChannel, ESceneCollisionShape::Capsule, FCollisionVolume(200.f));
		ProjectileResult = ProjectileMovementHelpers::ProjectileOutlook(__Player->GetInGameCamera(), __Player, false);
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemProjectile(EFXSystemEffectList::CastingHeavyPunch, ProjectileResult, FRotator(0.f, 0.f, FMath::FRandRange(0.f, 360.f)), __Player);
		break;
	case EKungfuFighterAnimationList::SideSpinKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SideSpinKick)]);
		break;
	case EKungfuFighterAnimationList::Armbar:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Armbar)]);
		break;
	case EKungfuFighterAnimationList::SequenceAttack:
	case EKungfuFighterAnimationList::SequenceAttack0:
	case EKungfuFighterAnimationList::SequenceAttack1:
	case EKungfuFighterAnimationList::SequenceAttack2:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)]);
		break;
	case EKungfuFighterAnimationList::MultiHitKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::MultiHitKick)]);
		break;
	case EKungfuFighterAnimationList::SubdueMultiHit:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SubdueMultiHit)]);
		break;
	case EKungfuFighterAnimationList::DashUpper:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DashUpper)]);
		break;
	case EKungfuFighterAnimationList::DragonKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DragonKick)]);
		break;
	case EKungfuFighterAnimationList::AerialKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AerialKick)]);
		break;
	case EKungfuFighterAnimationList::SkyKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::SkyKick)]);
		break;
	case EKungfuFighterAnimationList::DragonFist:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DragonFist)]);
		break;
	case EKungfuFighterAnimationList::RedDragonFist:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::RedDragonFist)]);
		break;
	case EKungfuFighterAnimationList::DigStep:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DigStep)]);
		break;
	case EKungfuFighterAnimationList::UpperKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::UpperKick)]);
		break;
	case EKungfuFighterAnimationList::AirMartialDance:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AirMartialDance)]);
		break;
	case EKungfuFighterAnimationList::TripleKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::TripleKick)]);
		break;
	case EKungfuFighterAnimationList::SideStepLeft:
		break;
	case EKungfuFighterAnimationList::SideStepRight:
		break;
	case EKungfuFighterAnimationList::ReSkyKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::ReSkyKick)]);
		break;
	case EKungfuFighterAnimationList::FinalAttack:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::FinalAttack)]);
		break;
	case EKungfuFighterAnimationList::CrushBlow:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::CrushBlow)]);
		break;
	case EKungfuFighterAnimationList::AbdomenAttack:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AbdomenAttack)]);
		break;
	case EKungfuFighterAnimationList::FrozenFist:
		// __Player->GetHitEventComponent()->ExecuteSkill(EFXSystemEffectList::FrozenFist, 10.f, FVector2D(500.f, 2000.f), ESceneCollisionSweepByChannel::SweepMultiByChannel, ESceneCollisionShape::Capsule, FCollisionVolume(500.f));
		ProjectileResult = ProjectileMovementHelpers::ProjectileOutlook(__Player->GetInGameCamera(), __Player, true);
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemProjectile(EFXSystemEffectList::CastingFrozenFist, ProjectileResult, FRotator(), __Player);
		break;
	case EKungfuFighterAnimationList::BackwardRoll:
		break;
	case EKungfuFighterAnimationList::DarkSoulWave:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::DarkSoulWave)]);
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
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Assault)]);
		break;
	case EKungfuFighterAnimationList::JumpAttack:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::JumpAttack)]);
		break;
	case EKungfuFighterAnimationList::Escape:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::Escape)]);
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
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::AscentDragonKick)]);
		break;
	case EKungfuFighterAnimationList::BurstAbdomen:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::BurstAbdomen)]);
		break;
	case EKungfuFighterAnimationList::ViolencePunch:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::ViolencePunch)]);
		break;
	case EKungfuFighterAnimationList::MartialDance:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::MartialDance)]);
		break;
	case EKungfuFighterAnimationList::CrashEnergy:
		ProjectileResult = ProjectileMovementHelpers::ProjectileOutlook(__Player->GetInGameCamera(), __Player, true);
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemProjectile(EFXSystemEffectList::CastingCrashEnergy, ProjectileResult, FRotator(0.f, 0.f, FMath::FRandRange(250.f, 300.f)), __Player);

		if (__Player->GetCharacterMovement()->IsFalling() == false)
		{
			// Direction 벡터 계산
			FVector SourceLocation = __Player->GetPhysicsMovementEventComponent()->GetSurfaceLocation(__Player->GetActorLocation());
			FVector DestinationLocation = __Player->GetPhysicsMovementEventComponent()->GetSurfaceLocation(__Player->GetActorLocation() + __Player->GetActorForwardVector() * 10.f);

			FVector Direction = (DestinationLocation - SourceLocation);

			float PitchAngle = FMath::Atan2(Direction.Z, Direction.Size2D()) * (180.f / PI);
			FRotator FinalRotation = Direction.Rotation();
			FinalRotation.Pitch = PitchAngle;  // Pitch 값을 경사도로 설정

			// 플레이어의 위치 및 방향 정보를 가져옴
			FVector EffectLocation = __Player->GetPhysicsMovementEventComponent()->GetSurfaceLocation(__Player->GetActorLocation() + __Player->GetActorForwardVector() * 100.f);

			// 이펙트 재생
			UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(EFXSystemEffectList::ProjectileDust, EffectLocation, FinalRotation, FRotator::ZeroRotator);
		}

		break;
	case EKungfuFighterAnimationList::CrushGround:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::CrushGround)]);
		__Player->GetLensEffectSystemComponent()->TriggerLensEngineSystem(ELensEffectSystemPattern::PerlinNoisePattern);

		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(EFXSystemEffectList::CastingCrushGround, __Player->GetPhysicsMovementEventComponent()->GetSurfaceInformation(), __Player->GetActorRotation());
		break;
	case EKungfuFighterAnimationList::PaJinMu:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EKungfuFighterAnimationList::PaJinMu)]);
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
}

void UKungfuFighterAnimInstance::AnimNotify_SequenceHit()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = false;
	__Player->SequenceHit();
}

void UKungfuFighterAnimInstance::AnimNotify_SequenceHitEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SequenceAttack)) = true;
	__Player->GetSceneSkillTimeManagerComponent()->SetSceneSkillElapsedTime(static_cast<int32>(EKungfuFighterAnimationList::SequenceAttack), NULL);

	__Player->SequenceHitEnd();
}

void UKungfuFighterAnimInstance::AnimNotify_DragonFist()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DragonFist)) = false;
	__Player->SequenceDragonFist();
}

void UKungfuFighterAnimInstance::AnimNotify_DragonFistEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::DragonFist)) = true;
	__Player->GetSceneSkillTimeManagerComponent()->SetSceneSkillElapsedTime(static_cast<int32>(EKungfuFighterAnimationList::DragonFist), NULL);

	__Player->SequenceHitEnd();
}

void UKungfuFighterAnimInstance::AnimNotify_RedDragonFist()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::RedDragonFist)) = false;
	__Player->SequenceRedDragonFist();
}

void UKungfuFighterAnimInstance::AnimNotify_RedDragonFistEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::RedDragonFist)) = true;
	__Player->GetSceneSkillTimeManagerComponent()->SetSceneSkillElapsedTime(static_cast<int32>(EKungfuFighterAnimationList::RedDragonFist), NULL);
	__Player->SequenceHitEnd();
}

void UKungfuFighterAnimInstance::AnimNotify_WindKick()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::WindKick)) = false;
	__Player->SequenceWindKick();
}

void UKungfuFighterAnimInstance::AnimNotify_WindKickEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::WindKick)) = true;
	__Player->GetSceneSkillTimeManagerComponent()->SetSceneSkillElapsedTime(static_cast<int32>(EKungfuFighterAnimationList::WindKick), NULL);
	__Player->SequenceHitEnd();
}

void UKungfuFighterAnimInstance::AnimNotify_SubdueMultiHit()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SubdueMultiHit)) = false;
	__Player->SequenceSubdueMultiHit();
}

void UKungfuFighterAnimInstance::AnimNotify_SubdueMultiHitEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::SubdueMultiHit)) = true;
	__Player->SequenceHitEnd();
}

void UKungfuFighterAnimInstance::AnimNotify_AirMartialDance()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::AirMartialDance)) = false;
	__Player->SequenceAirMartialDance();
}

void UKungfuFighterAnimInstance::AnimNotify_AirMartialDanceEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EKungfuFighterAnimationList::AirMartialDance)) = true;
	__Player->GetSceneSkillTimeManagerComponent()->SetSceneSkillElapsedTime(static_cast<int32>(EKungfuFighterAnimationList::AirMartialDance), NULL);
	__Player->SequenceHitEnd();
}

void UKungfuFighterAnimInstance::PlayNonCombatSwitchMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::NonCombatSwitchMontage]);

	Super::SetSkillState(ESceneCharacterSkillState::Nothing);
}

// 1
void UKungfuFighterAnimInstance::PlayCounterAttackMontage()
{
	Super::AnimMontageJumpToSection(TEXT("CounterAttackReady"), __AnimationMontage[EKungfuFighterAnimationList::CounterAttack]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlayCounterAttackFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::CounterAttackFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlayWindmillMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::Windmill]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayHeadButtingMontage()
{
	Super::AnimMontageJumpToSection(TEXT("HeadButting"), __AnimationMontage[EKungfuFighterAnimationList::Subdue]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// 2
void UKungfuFighterAnimInstance::PlayWindKickMontage()
{
	Super::AnimMontageJumpToSection(TEXT("WindKickExec"), __Player->GetSequenceHitIndex(), __AnimationMontage[EKungfuFighterAnimationList::WindKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UKungfuFighterAnimInstance::PlayDownCounterMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::DownCounter]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayFistMontage()
{
	Super::AnimMontageJumpToSection(TEXT("Fist"), __AnimationMontage[EKungfuFighterAnimationList::Subdue]);

	int32 FistSectionIndex = __AnimationMontage[EKungfuFighterAnimationList::Subdue]->GetSectionIndex(TEXT("Fist"));
	float FistSectionLength = __AnimationMontage[EKungfuFighterAnimationList::Subdue]->GetSectionLength(FistSectionIndex);

	// 현재 경과 효과 지속 시간을 얻음
	float CurrentElapsedMaintainTime = __Player->GetSceneSkillTimeManagerComponent()->GetSceneSkillElapsedMaintainReference(static_cast<uint8>(EKungfuFighterAnimationList::Subdue));

	if (CurrentElapsedMaintainTime < FistSectionLength)
		__Player->GetSceneSkillTimeManagerComponent()->SetSceneSkillElapsedMaintainReference(static_cast<uint8>(EKungfuFighterAnimationList::Subdue), FistSectionLength);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// 3
void UKungfuFighterAnimInstance::PlayLowKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::LowKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayChokeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::Choke]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// 4
void UKungfuFighterAnimInstance::PlayHeavyPunchMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::HeavyPunch]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlaySideSpinKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::SideSpinKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayArmbarMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::Armbar]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// Left Click
void UKungfuFighterAnimInstance::PlaySequenceAttack0Montage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::SequenceAttack0]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlaySequenceAttack1Montage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::SequenceAttack1]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlaySequenceAttack2Montage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::SequenceAttack2]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UKungfuFighterAnimInstance::PlayMultiHitKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::MultiHitKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlaySubdueMultiHitMontage()
{
	Super::AnimMontageJumpToSection(TEXT("SubdueMultiHit"), __Player->GetSequenceHitIndex(), __AnimationMontage[EKungfuFighterAnimationList::Subdue], 0.25f, false);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayDashUpperMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::DashUpper]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayDragonKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::DragonKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayAerialKickMontage()
{
	Super::AnimMontageJumpToSection(TEXT("AerialKick"), __AnimationMontage[EKungfuFighterAnimationList::AerialKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlaySkyKickMontage()
{
	Super::AnimMontageJumpToSection(TEXT("SkyKick"), __AnimationMontage[EKungfuFighterAnimationList::AerialKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// Right Click
void UKungfuFighterAnimInstance::PlayDragonFistMontage()
{
	Super::AnimMontageJumpToSection(TEXT("DragonFistSwing"), __Player->GetSequenceHitIndex(), __AnimationMontage[EKungfuFighterAnimationList::DragonFist]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlayRedDragonFistMontage()
{
	Super::AnimMontageJumpToSection(TEXT("1000HandPunchExec"), __Player->GetSequenceHitIndex(), __AnimationMontage[EKungfuFighterAnimationList::RedDragonFist]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayDigStepMontage()
{
	switch (FMath::RandRange(0, 1))
	{
	case 0:
		Super::AnimMontageJumpToSection(TEXT("DigStepLeft"), __AnimationMontage[EKungfuFighterAnimationList::DigStep]);
		break;
	case 1:
		Super::AnimMontageJumpToSection(TEXT("DigStepRight"), __AnimationMontage[EKungfuFighterAnimationList::DigStep]);
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayUpperKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::UpperKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayAirMartialDanceMontage()
{
	Super::AnimMontageJumpToSection(TEXT("AirMartialDance"), __Player->GetSequenceHitIndex(), __AnimationMontage[EKungfuFighterAnimationList::AirMartialDance]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayTripleKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::TripleKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// Q
void UKungfuFighterAnimInstance::PlaySideStepLeftMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::SideStepLeft]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// E
void UKungfuFighterAnimInstance::PlaySideStepRightMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::SideStepRight]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// F
void UKungfuFighterAnimInstance::PlayReSkyKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::ReSkyKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayFinalAttackMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::FinalAttack]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayCrushBlowMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::CrushBlow]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayAbdomenAttackMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::AbdomenAttack]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayFrozenFistMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::FrozenFist]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlayBackwardRollMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::BackwardRoll]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// Tab
void UKungfuFighterAnimInstance::PlayDarkSoulWaveMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::DarkSoulWave]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayOpenGateMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::OpenGate]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UKungfuFighterAnimInstance::PlaySubdueMontage()
{
	Super::AnimMontageJumpToSection(TEXT("Subdue"), __AnimationMontage[EKungfuFighterAnimationList::Subdue]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlaySubdueLoopingMontage()
{
	Super::AnimMontageJumpToSection(TEXT("SubdueLooping"), __AnimationMontage[EKungfuFighterAnimationList::Subdue]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayFlySubdueMontage()
{
	Super::AnimMontageJumpToSection(TEXT("FlySubdue"), __AnimationMontage[EKungfuFighterAnimationList::Subdue]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlaySubdueFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::SubduingFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayAssaultMontage()
{
	Super::AnimMontageJumpToSection(TEXT("Assault"), __AnimationMontage[EKungfuFighterAnimationList::Subdue]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayJumpAttackMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::JumpAttack]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayEscapeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::Escape]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// WW
void UKungfuFighterAnimInstance::PlayForwardStepMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::ForwardStep]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// SS
void UKungfuFighterAnimInstance::PlayBackStepMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::BackStep]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// AA
void UKungfuFighterAnimInstance::PlayLeftStepMontage(bool _LeftSideStepDash)
{
	FName Section;

	if (_LeftSideStepDash)
		Section = TEXT("SideStepDash");
	else
		Section = TEXT("Step");

	Super::AnimMontageJumpToSection(Section, __AnimationMontage[EKungfuFighterAnimationList::LeftStep]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// DD
void UKungfuFighterAnimInstance::PlayRightStepMontage(bool _RightSideStepDash)
{
	FName Section;

	if (_RightSideStepDash)
		Section = TEXT("SideStepDash");
	else
		Section = TEXT("Step");

	Super::AnimMontageJumpToSection(Section, __AnimationMontage[EKungfuFighterAnimationList::RightStep]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// Z
void UKungfuFighterAnimInstance::PlayAscentDragonKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::AscentDragonKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UKungfuFighterAnimInstance::PlayBurstAbdomenMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::BurstAbdomen]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// X
void UKungfuFighterAnimInstance::PlayViolencePunchMontage(bool _Immediately)
{
	if (_Immediately)
		Super::AnimMontageJumpToSection(TEXT("ViolencePunchExec"), __AnimationMontage[EKungfuFighterAnimationList::ViolencePunch]);
	else
		Super::AnimMontageJumpToSection(TEXT("ViolencePunchCast"), __AnimationMontage[EKungfuFighterAnimationList::ViolencePunch]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// C
void UKungfuFighterAnimInstance::PlayMartialDanceMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::MartialDance]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::PlayCrashEnergyMontage(bool _Immediately)
{
	if (_Immediately)
		Super::AnimMontageJumpToSection(TEXT("CrashEnergyExec"), __AnimationMontage[EKungfuFighterAnimationList::CrashEnergy]);
	else
		Super::AnimMontageJumpToSection(TEXT("CrashEnergyCast"), __AnimationMontage[EKungfuFighterAnimationList::CrashEnergy]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// V
void UKungfuFighterAnimInstance::PlayCrushGroundMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::CrushGround]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// G
void UKungfuFighterAnimInstance::PlayPaJinMuMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EKungfuFighterAnimationList::PaJinMu]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UKungfuFighterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
}

void UKungfuFighterAnimInstance::NativeUpdateAnimation(float _DeltaSeconds)
{
	Super::NativeUpdateAnimation(_DeltaSeconds);

	UpdateSprintAnimation();
}
