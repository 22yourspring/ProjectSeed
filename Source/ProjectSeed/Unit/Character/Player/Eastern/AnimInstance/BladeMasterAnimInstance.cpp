// Fill out your copyright notice in the Description page of Project Settings.


#include "BladeMasterAnimInstance.h"
#include "../Class/BladeMaster.h"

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

UBladeMasterAnimInstance::UBladeMasterAnimInstance()
{
	static ConstructorHelpers::FObjectFinder<UAnimMontage> nonCombatSwitchMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/NonCombatSwitch.NonCombatSwitch'"));
	if (nonCombatSwitchMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::NonCombatSwitchMontage, nonCombatSwitchMontage.Object);

	// 1
	static ConstructorHelpers::FObjectFinder<UAnimMontage> blockingStandardMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/BlockingStandard.BlockingStandard'"));
	if (blockingStandardMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::BlockingStandard, blockingStandardMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> legSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/LegSlash.LegSlash'"));
	if (legSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::LegSlash, legSlashMontage.Object);

	// 2
	static ConstructorHelpers::FObjectFinder<UAnimMontage> rushStandardMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/RushStandard.RushStandard'"));
	if (rushStandardMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::RushStandard, rushStandardMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> rushStandardFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/RushStandardFinish.RushStandardFinish'"));
	if (rushStandardFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::RushStandardFinish, rushStandardFinishMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> rushHidebladeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/RushHideblade.RushHideblade'"));
	if (rushHidebladeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::RushHideblade, rushHidebladeMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> rushHidebladeFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/RushHidebladeFinish.RushHidebladeFinish'"));
	if (rushHidebladeFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::RushHidebladeFinish, rushHidebladeFinishMontage.Object);

	// 3
	static ConstructorHelpers::FObjectFinder<UAnimMontage> turningStrikeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/TurningStrike.TurningStrike'"));
	if (turningStrikeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::TurningStrike, turningStrikeMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sixComboSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/SixComboSlash.SixComboSlash'"));
	if (sixComboSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::SixComboSlash, sixComboSlashMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sixComboSlashFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/SixComboSlashFinish.SixComboSlashFinish'"));
	if (sixComboSlashFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::SixComboSlashFinish, sixComboSlashFinishMontage.Object);;
	static ConstructorHelpers::FObjectFinder<UAnimMontage> counterSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/CounterSlash.CounterSlash'"));
	if (counterSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::CounterSlash, counterSlashMontage.Object);

	// 4
	static ConstructorHelpers::FObjectFinder<UAnimMontage> machSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/MachSlash.MachSlash'"));
	if (machSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::MachSlash, machSlashMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> downBlockingMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/DownBlocking.DownBlocking'"));
	if (downBlockingMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::DownBlocking, downBlockingMontage.Object);

	// Left Clicked
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sequenceAttack0(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/SequenceAttack0.SequenceAttack0'"));
	if (sequenceAttack0.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::SequenceAttack0, sequenceAttack0.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sequenceAttack1(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/SequenceAttack1.SequenceAttack1'"));
	if (sequenceAttack1.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::SequenceAttack1, sequenceAttack1.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> sequenceAttack2(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/SequenceAttack2.SequenceAttack2'"));
	if (sequenceAttack2.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::SequenceAttack2, sequenceAttack2.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> hackMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/Hack.Hack'"));
	if (hackMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::Hack, hackMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> hackFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/HackFinish.HackFinish'"));
	if (hackFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::HackFinish, hackFinishMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> takeWingMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/TakeWing.TakeWing'"));
	if (takeWingMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::TakeWing, takeWingMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> battoMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/Batto.Batto'"));
	if (battoMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::Batto, battoMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> bodyBladeUnityMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/BodyBladeUnity.BodyBladeUnity'"));
	if (bodyBladeUnityMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::BodyBladeUnity, bodyBladeUnityMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> bodyBladeUnityFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/BodyBladeUnityFinish.BodyBladeUnityFinish'"));
	if (bodyBladeUnityFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::BodyBladeUnityFinish, bodyBladeUnityFinishMontage.Object);

	// Right Clicked
	static ConstructorHelpers::FObjectFinder<UAnimMontage> stabMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/Stab.Stab'"));
	if (stabMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::Stab, stabMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> midAirFiveComboSlashSharingMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/MidAirFiveComboSlash.MidAirFiveComboSlash'"));
	if (midAirFiveComboSlashSharingMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::MidAirFiveComboSlash, midAirFiveComboSlashSharingMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> lightningSmashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/LightningSmash.LightningSmash'"));
	if (lightningSmashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::LightningSmash, lightningSmashMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> lightningSmashFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/LightningSmashFinish.LightningSmashFinish'"));
	if (lightningSmashFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::LightningSmashFinish, lightningSmashFinishMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> vitalSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/VitalSlash.VitalSlash'"));
	if (vitalSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::VitalSlash, vitalSlashMontage.Object);

	// Q
	static ConstructorHelpers::FObjectFinder<UAnimMontage> counterAttack_LMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/CounterAttack_L.CounterAttack_L'"));
	if (counterAttack_LMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::CounterAttack_L, counterAttack_LMontage.Object);

	// E
	static ConstructorHelpers::FObjectFinder<UAnimMontage> counterAttack_RMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/CounterAttack_R.CounterAttack_R'"));
	if (counterAttack_RMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::CounterAttack_R, counterAttack_RMontage.Object);

	// F
	static ConstructorHelpers::FObjectFinder<UAnimMontage> upperSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/UpperSlash.UpperSlash'"));
	if (upperSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::UpperSlash, upperSlashMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> blockingHidebladeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/BlockingHideblade.BlockingHideblade'"));
	if (blockingHidebladeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::BlockingHideblade, blockingHidebladeMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> breakDragonAnnihilationMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/BreakDragonAnnihilation.BreakDragonAnnihilation'"));
	if (breakDragonAnnihilationMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::BreakDragonAnnihilation, breakDragonAnnihilationMontage.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> backwardRollMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/BackwardRoll.BackwardRoll'"));
	if (backwardRollMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::BackwardRoll, backwardRollMontage.Object);

	// Tab
	static ConstructorHelpers::FObjectFinder<UAnimMontage> escapeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/Escape.Escape'"));
	if (escapeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::Escape, escapeMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> fullMoonSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/FullMoonSlash.FullMoonSlash'"));
	if (fullMoonSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::FullMoonSlash, fullMoonSlashMontage.Object);

	// WW
	static ConstructorHelpers::FObjectFinder<UAnimMontage> forwardStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/ForwardStep.ForwardStep'"));
	if (forwardStepMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::ForwardStep, forwardStepMontage.Object);

	// SS
	static ConstructorHelpers::FObjectFinder<UAnimMontage> backStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/BackStep.BackStep'"));
	if (backStepMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::BackStep, backStepMontage.Object);

	// AA
	static ConstructorHelpers::FObjectFinder<UAnimMontage> leftStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/LeftStep.LeftStep'"));
	if (leftStepMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::LeftStep, leftStepMontage.Object);

	// DD
	static ConstructorHelpers::FObjectFinder<UAnimMontage> rightStepMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/RightStep.RightStep'"));
	if (rightStepMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::RightStep, rightStepMontage.Object);

	// Z
	static ConstructorHelpers::FObjectFinder<UAnimMontage> flyingSwallowSwordMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/FlyingSwallowSword.FlyingSwallowSword'"));
	if (flyingSwallowSwordMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::FlyingSwallowSword, flyingSwallowSwordMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> groundSplitMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/GroundSplit.GroundSplit'"));
	if (groundSplitMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::GroundSplit, groundSplitMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> soulBlastMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/SoulBlast.SoulBlast'"));
	if (soulBlastMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::SoulBlast, soulBlastMontage.Object);

	// X
	static ConstructorHelpers::FObjectFinder<UAnimMontage> frontKickMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/FrontKick.FrontKick'"));
	if (frontKickMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::FrontKick, frontKickMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> guardSoulBladeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/GuardSoulBlade.GuardSoulBlade'"));
	if (guardSoulBladeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::GuardSoulBlade, guardSoulBladeMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> disturbSoulBladeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/DisturbSoulBlade.DisturbSoulBlade'"));
	if (disturbSoulBladeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::DisturbSoulBlade, disturbSoulBladeMontage.Object);

	// C
	static ConstructorHelpers::FObjectFinder<UAnimMontage> shoulderChargeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/ShoulderCharge.ShoulderCharge'"));
	if (shoulderChargeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::ShoulderCharge, shoulderChargeMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> windyMoonSlashMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/WindyMoonSlash.WindyMoonSlash'"));
	if (windyMoonSlashMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::WindyMoonSlash, windyMoonSlashMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> windyMoonSlashFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/WindyMoonSlashFinish.WindyMoonSlashFinish'"));
	if (windyMoonSlashFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::WindyMoonSlashFinish, windyMoonSlashFinishMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> soulStunLightMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/SoulStunLight.SoulStunLight'"));
	if (soulStunLightMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::SoulStunLight, soulStunLightMontage.Object);

	// V
	static ConstructorHelpers::FObjectFinder<UAnimMontage> diffusionSoulMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/DiffusionSoul.DiffusionSoul'"));
	if (diffusionSoulMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::DiffusionSoul, diffusionSoulMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> diffusionSoulFinishMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/DiffusionSoulFinish.DiffusionSoulFinish'"));
	if (diffusionSoulFinishMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::DiffusionSoulFinish, diffusionSoulFinishMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> pierceMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/Pierce.Pierce'"));
	if (pierceMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::Pierce, pierceMontage.Object);
	static ConstructorHelpers::FObjectFinder<UAnimMontage> rotateSoulBladeMontage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Character/Player/Eastern/BladeMaster/Animation/RotateGuardSoulBlade.RotateGuardSoulBlade'"));
	if (rotateSoulBladeMontage.Succeeded())
		__AnimationMontage.Emplace(EBladeMasterAnimationList::RotateSoulBlade, rotateSoulBladeMontage.Object);

	// G
}

void UBladeMasterAnimInstance::AnimNotify_SceneHitEvent()
{
	if (!IsValid(__Player))
		return;

	std::tuple<FVector, FRotator, bool> ProjectileResult;
	auto StatusTable = __Player->GetStatusAssistComponent()->GetSkillDataTable();

	switch (static_cast<EBladeMasterAnimationList>(__Player->GetSceneEnabledSkillSequenceComponent()->GetActiveSkillSequence()))
	{
	case EBladeMasterAnimationList::BlockingStandard:
		break;
	case EBladeMasterAnimationList::LegSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::LegSlash)]);
		break;
	case EBladeMasterAnimationList::RushStandard:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RushStandard)]);
		break;
	case EBladeMasterAnimationList::RushStandardFinish:
		break;
	case EBladeMasterAnimationList::RushHideblade:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RushHideblade)]);
		break;
	case EBladeMasterAnimationList::RushHidebladeFinish:
		break;
	case EBladeMasterAnimationList::TurningStrike:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::TurningStrike)]);
		break;
	case EBladeMasterAnimationList::SixComboSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SixComboSlash)]);
		break;
	case EBladeMasterAnimationList::SixComboSlashFinish:
		break;
	case EBladeMasterAnimationList::CounterSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::CounterSlash)]);
		break;
	case EBladeMasterAnimationList::MachSlash:
		// __Player->GetHitEventComponent()->ExecuteSkill(EFXSystemEffectList::MachSlash, 10.f, FVector2D(500.f, 2500.f), ESceneCollisionSweepByChannel::SweepMultiByChannel, ESceneCollisionShape::Capsule, FCollisionVolume(300.f));
		break;
	case EBladeMasterAnimationList::DownBlocking:
		break;
	case EBladeMasterAnimationList::SequenceAttack:
	case EBladeMasterAnimationList::SequenceAttack0:
	case EBladeMasterAnimationList::SequenceAttack1:
	case EBladeMasterAnimationList::SequenceAttack2:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)]);
		__Player->GetLensEffectSystemComponent()->TriggerLensEngineSystem(ELensEffectSystemPattern::HitDamagePattern);
		break;
	case EBladeMasterAnimationList::Hack:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Hack)]);
		break;
	case EBladeMasterAnimationList::HackFinish:
		break;
	case EBladeMasterAnimationList::TakeWing:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::TakeWing)]);
		break;
	case EBladeMasterAnimationList::Ascension:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Ascension)]);
		break;
	case EBladeMasterAnimationList::Batto:
		ProjectileResult = ProjectileMovementHelpers::ProjectileOutlook(__Player->GetInGameCamera(), __Player, false);
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->
			PlayFXSystemProjectile(EFXSystemEffectList::CastingBatto, ProjectileResult, FRotator(0.f, 0.f, FMath::FRandRange(290.f, 320.f)), __Player);
		break;
	case EBladeMasterAnimationList::BodyBladeUnity:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BodyBladeUnity)]);
		break;
	case EBladeMasterAnimationList::BodyBladeUnityFinish:
		break;
	case EBladeMasterAnimationList::Stab:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Stab)]);
		break;
	case EBladeMasterAnimationList::MidAirFiveComboSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::MidAirFiveComboSlash)]);
		break;
	case EBladeMasterAnimationList::Crash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Crash)]);
		break;
	case EBladeMasterAnimationList::LightningSmash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::LightningSmash)]);
		__Player->GetLensEffectSystemComponent()->TriggerLensEngineSystem(ELensEffectSystemPattern::PerlinNoisePattern);
		break;
	case EBladeMasterAnimationList::LightningSmashFinish:
		break;
	case EBladeMasterAnimationList::VitalSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::VitalSlash)]);
		break;
	case EBladeMasterAnimationList::CounterAttack_L:
		break;
	case EBladeMasterAnimationList::CounterAttack_R:
		break;
	case EBladeMasterAnimationList::UpperSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::UpperSlash)]);
		break;
	case EBladeMasterAnimationList::BlockingHideblade:
		break;
	case EBladeMasterAnimationList::AuhgumShield:
		break;
	case EBladeMasterAnimationList::BreakDragonAnnihilation:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::BreakDragonAnnihilation)]);
		break;
	case EBladeMasterAnimationList::BackwardRoll:
		break;
	case EBladeMasterAnimationList::Escape:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::Escape)]);
		break;
	case EBladeMasterAnimationList::FullMoonSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::FullMoonSlash)]);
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
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SoulBlast)]);
		break;
	case EBladeMasterAnimationList::GroundSplit:
		ProjectileResult = ProjectileMovementHelpers::ProjectileOutlook(__Player->GetInGameCamera(), __Player, true);
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->
			PlayFXSystemProjectile(EFXSystemEffectList::CastingGroundSplit, ProjectileResult, FRotator(0.f, 0.f, FMath::FRandRange(240.f, 310.f)), __Player);

		if (__Player->GetCharacterMovement()->IsFalling() == false)
		{
			// Direction 벡터 계산
			FVector SourceLocation = __Player->GetPhysicsMovementEventComponent()->GetSurfaceLocation(__Player->GetActorLocation());
			FVector DestinationLocation = __Player->GetPhysicsMovementEventComponent()->GetSurfaceLocation(__Player->GetActorLocation() + __Player->GetActorForwardVector() * 10.f);

			AFXSystemEffect::FXSystemEffectPlayAdjustPitch(EFXSystemEffectList::DashDust, (DestinationLocation - SourceLocation), __Player->GetActorForwardVector() * 10.f, __Player);
		}

		break;
	case EBladeMasterAnimationList::FlyingSwallowSword:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::FlyingSwallowSword)]);
		break;
	case EBladeMasterAnimationList::FrontKick:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::FrontKick)]);
		break;
	case EBladeMasterAnimationList::GuardSoulBlade:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::GuardSoulBlade)]);
		break;
	case EBladeMasterAnimationList::DisturbSoulBlade:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DisturbSoulBlade)]);
		break;
	case EBladeMasterAnimationList::ShoulderCharge:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::ShoulderCharge)]);
		break;
	case EBladeMasterAnimationList::WindyMoonSlash:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::WindyMoonSlash)]);
		break;
	case EBladeMasterAnimationList::WindyMoonSlashFinish:
		break;
	case EBladeMasterAnimationList::SoulStunLight:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::SoulStunLight)]);
		break;
	case EBladeMasterAnimationList::RotateSoulBlade:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::RotateSoulBlade)]);
		break;
	case EBladeMasterAnimationList::DiffusionSoul:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::DiffusionSoul)]);
		break;
	case EBladeMasterAnimationList::DiffusionSoulFinish:
		break;
	case EBladeMasterAnimationList::Pierce:
		// __Player->GetHitEventComponent()->ExecuteSkill(10.f, FVector2D(300.f, 3350.f), ESceneCollisionSweepByChannel::SweepMultiByChannel, FCollisionShape::Capsule(300.f), 300.f);
		break;
	case EBladeMasterAnimationList::Igiauhgum:
		break;
	case EBladeMasterAnimationList::YuSeongAnnihilation:
		__Player->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[static_cast<uint8>(EBladeMasterAnimationList::YuSeongAnnihilation)]);
		break;
	case EBladeMasterAnimationList::NonCombatSwitchMontage:
		break;
	case EBladeMasterAnimationList::Count:
		break;
	default:
		break;
	}
}

void UBladeMasterAnimInstance::AnimNotify_SceneMoveHitEventStart()
{
	if (!IsValid(__Player))
		return;

	__Player->GetCapsuleComponent()->SetCollisionProfileName(TEXT("SceneMovementSkill"));

	switch (static_cast<EBladeMasterAnimationList>(__Player->GetSceneEnabledSkillSequenceComponent()->GetActiveSkillSequence()))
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
		break;
	case EBladeMasterAnimationList::SequenceAttack0:
		break;
	case EBladeMasterAnimationList::SequenceAttack1:
		break;
	case EBladeMasterAnimationList::SequenceAttack2:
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
		__Player->GetHitEventComponent()->SetHitEventStartLocation(__Player->GetActorLocation());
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
}

void UBladeMasterAnimInstance::AnimNotify_SceneMoveHitEventEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetCapsuleComponent()->SetCollisionProfileName(TEXT("SceneCharacter"));


	switch (static_cast<EBladeMasterAnimationList>(__Player->GetSceneEnabledSkillSequenceComponent()->GetActiveSkillSequence()))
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
		break;
	case EBladeMasterAnimationList::SequenceAttack0:
		break;
	case EBladeMasterAnimationList::SequenceAttack1:
		break;
	case EBladeMasterAnimationList::SequenceAttack2:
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
		__Player->GetHitEventComponent()->SetHitEventEndLocation(__Player->GetActorLocation());
		__Player->GetHitEventComponent()->ExecuteSkill(EFXSystemEffectList::Pierce, 10.f, ESceneCollisionSweepByChannel::SweepMultiByChannel, ESceneCollisionShape::Capsule, FCollisionVolume(300.f));

		// if (__Player->GetCharacterMovement()->IsFalling() == false)
		/*
		{
			// Direction 벡터 계산
			FVector Direction = (__Player->GetHitEventComponent()->GetHitEventEndLocation() - __Player->GetHitEventComponent()->GetHitEventStartLocation()).GetSafeNormal();

			// 플레이어의 위치 및 방향 정보를 가져옴
			FVector EffectLocation = __Player->GetPhysicsMovementEventComponent()->GetSurfaceLocation(__Player->GetActorLocation() + __Player->GetActorForwardVector() * -1100.f);

			// 회전값을 최종적으로 설정 (Yaw 오프셋 적용 필요 시)
			FRotator FinalRotation = Direction.Rotation(); // 여기서 Yaw 오프셋을 추가할 수 있습니다.

			// 이펙트 재생
			UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(EFXSystemEffectList::DashDust, EffectLocation, FinalRotation, FRotator::ZeroRotator);
		}
		*/

		if (__Player->GetCharacterMovement()->IsFalling() == false)
		{
			// Direction 벡터 계산
			FVector Direction = (__Player->GetHitEventComponent()->GetHitEventEndLocation() - __Player->GetHitEventComponent()->GetHitEventStartLocation()).GetSafeNormal();

			AFXSystemEffect::FXSystemEffectPlayAdjustPitch(EFXSystemEffectList::DashDust, Direction, __Player->GetActorForwardVector() * -1100.f, __Player);
		}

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
}

void UBladeMasterAnimInstance::AnimNotify_PierceSequencesAnimationDisable()
{
	if (!IsValid(__Player))
		return;

	if (__Player->GetSceneEnabledSkillSequenceComponent()->IsSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) == false)
		__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillTimeUsedEnabled(static_cast<uint8>(EBladeMasterAnimationList::Pierce)) = true;
}

void UBladeMasterAnimInstance::AnimNotify_PierceConfirmTrue()
{
	if (!IsValid(__Player))
		return;

	// Moving State
	__Player->SetIsSetMovingState(false);
	__Player->SetPierceSequenceIntervalReady(false);
}

void UBladeMasterAnimInstance::AnimNotify_PierceConfirmFalse()
{
	if (!IsValid(__Player))
		return;

	// Moving State
	__Player->SetIsSetMovingState(true);
	__Player->SetPierceSequenceIntervalReady(true);
}

void UBladeMasterAnimInstance::AnimNotify_SequenceHit()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = false;

	__Player->SequenceHit();
}

void UBladeMasterAnimInstance::AnimNotify_SequenceHitEnd()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSceneEnabledSkillSequenceComponent()->SetSkillDisable(static_cast<uint8>(EBladeMasterAnimationList::SequenceAttack)) = true;
	__Player->GetSceneSkillTimeManagerComponent()->SetSceneSkillElapsedTime(static_cast<int32>(EBladeMasterAnimationList::SequenceAttack), NULL);

	__Player->SequenceHitEnd();
}

void UBladeMasterAnimInstance::AnimNotify_SocketSwapNonCombatPosition()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSocketComponent()->SocketAttach(NonCombatPositionSocketName);
}

void UBladeMasterAnimInstance::AnimNotify_SocketSwapStandardPosition()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSocketComponent()->SocketAttach(StandardPositionSocketName);
}

void UBladeMasterAnimInstance::AnimNotify_SocketSwapReversePosition()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSocketComponent()->SocketAttach(ReversePositionSocketName);
}

void UBladeMasterAnimInstance::AnimNotify_SocketSwapHidebladePosition()
{
	if (!IsValid(__Player))
		return;

	__Player->GetSocketComponent()->SocketAttach(HidebladeIdlePositionSocketName);
}

void UBladeMasterAnimInstance::AnimNotify_SprintRotationConfirmTrue()
{
	if (!IsValid(__Player))
		return;

	Super::AnimNotify_SprintRotationConfirmTrue();

	if (__Player->GetNonCombatState())
	{
		AnimNotify_SocketSwapNonCombatPosition();
	}
	else
	{
		switch (__Player->GetCombatStancePosition())
		{
		case EBladeMasterCombatStancePosition::StandardPosition:
			AnimNotify_SocketSwapStandardPosition();
			break;
		case EBladeMasterCombatStancePosition::HidebladePosition:
			AnimNotify_SocketSwapHidebladePosition();
			break;
		}
	}
}

void UBladeMasterAnimInstance::UpdateAnimationState()
{
	// Blocking
	if (Super::Montage_IsPlaying(__AnimationMontage[EBladeMasterAnimationList::BlockingStandard]) && Super::GetAnimMovementVelocity() >= 0.1f)
		Super::UpdateMontageMotionCancelTransition();
}

void UBladeMasterAnimInstance::UpdateAnimStancePosition()
{
	if (!IsValid(__Player))
		return;

	SetAnimInstanceCombatStancePosition(__Player->GetCombatStancePosition());
}

void UBladeMasterAnimInstance::PlayNonCombatSwitchMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::NonCombatSwitchMontage]);

	Super::SetSkillState(ESceneCharacterSkillState::Nothing);
}

// 1
void UBladeMasterAnimInstance::PlayBlockingStandardMontage()
{
	Super::AnimMontageJumpToSection(TEXT("BlockingIn"), __AnimationMontage[EBladeMasterAnimationList::BlockingStandard]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UBladeMasterAnimInstance::PlayLegSlashMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::LegSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// 2
void UBladeMasterAnimInstance::PlayRushStandardMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::RushStandard]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayRushStandardFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::RushStandardFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayRushHidebladeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::RushHideblade]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayRushHidebladeFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::RushHidebladeFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

// 3
void UBladeMasterAnimInstance::PlayTurningStrikeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::TurningStrike]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlaySixComboSlashMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::SixComboSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlaySixComboSlashFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::SixComboSlashFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayCounterSlashMontage()
{
	Super::AnimMontageJumpToSection(TEXT("CounterSlashIn"), __AnimationMontage[EBladeMasterAnimationList::CounterSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayCounterSlashFinishMontage()
{
	Super::AnimMontageJumpToSection(TEXT("CounterSlashOut"), __AnimationMontage[EBladeMasterAnimationList::CounterSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// 4
void UBladeMasterAnimInstance::PlayMachSlashMontage()
{
	switch (__Player->GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		Super::AnimMontageJumpToSection(TEXT("MachSlashStandard"), __AnimationMontage[EBladeMasterAnimationList::MachSlash]);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		Super::AnimMontageJumpToSection(TEXT("MachSlashHideblade"), __AnimationMontage[EBladeMasterAnimationList::MachSlash]);
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayDownBlockingMontage()
{
	Super::AnimMontageJumpToSection(TEXT("BlockingIn"), __AnimationMontage[EBladeMasterAnimationList::DownBlocking]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayDownBlockingFinishMontage()
{
	Super::AnimMontageJumpToSection(TEXT("BlockingOut"), __AnimationMontage[EBladeMasterAnimationList::DownBlocking]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// Left Click
void UBladeMasterAnimInstance::PlaySequenceAttack0Montage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::SequenceAttack0]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlaySequenceAttack1Montage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::SequenceAttack1]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlaySequenceAttack2Montage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::SequenceAttack2]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UBladeMasterAnimInstance::PlayHackMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::Hack]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UBladeMasterAnimInstance::PlayHackFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::HackFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayTakeWingMontage()
{
	Super::AnimMontageJumpToSection(TEXT("TakeWing"), __AnimationMontage[EBladeMasterAnimationList::TakeWing]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayAscensionMontage()
{
	Super::AnimMontageJumpToSection(TEXT("Ascension"), __AnimationMontage[EBladeMasterAnimationList::TakeWing]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayBattoMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::Batto]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayBodyBladeUnityMontage()
{
	switch (__Player->GetMovementComponent()->IsFalling())
	{
	case true:
		__Player->SetBodyBladeUnityAirState(true);
		Super::AnimMontageJumpToSection(TEXT("BodyBladeUnityAir"), __AnimationMontage[EBladeMasterAnimationList::BodyBladeUnity]);
		break;
	case false:
		__Player->SetBodyBladeUnityAirState(false);
		Super::AnimMontageJumpToSection(TEXT("BodyBladeUnitySprint"), __AnimationMontage[EBladeMasterAnimationList::BodyBladeUnity]);
		break;
	}

	__Player->GetMesh()->SetRelativeRotation(__Player->GetSpringArmInitRotation());
	__Player->GetUnitSpringArmComponent()->SetRelativeRotation(__Player->GetSpringArmInitRotation() * -1.f);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayBodyBladeUnityFinishMontage()
{
	switch (__Player->GetBodyBladeUnityAirState())
	{
	case true:
		Super::AnimMontageJumpToSection(TEXT("BodyBladeUnityAirFinish"), __AnimationMontage[EBladeMasterAnimationList::BodyBladeUnityFinish]);
		break;
	case false:
		Super::AnimMontageJumpToSection(TEXT("BodyBladeUnitySprintFinish"), __AnimationMontage[EBladeMasterAnimationList::BodyBladeUnityFinish]);
		break;
	}

	__Player->GetMesh()->SetRelativeRotation(__Player->GetSpringArmInitRotation() * -1.f);
	__Player->GetUnitSpringArmComponent()->SetRelativeRotation(__Player->GetSpringArmInitRotation());

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// Right Click
void UBladeMasterAnimInstance::PlayStabMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::Stab]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayMidAirFiveComboSlashMontage()
{
	Super::AnimMontageJumpToSection(TEXT("MidAirFiveComboSlash"), __AnimationMontage[EBladeMasterAnimationList::MidAirFiveComboSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayCrashMontage()
{
	Super::AnimMontageJumpToSection(TEXT("Crash"), __AnimationMontage[EBladeMasterAnimationList::MidAirFiveComboSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayLightningSmashMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::LightningSmash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayLightningSmashFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::LightningSmashFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayVitalSlashMontage()
{
	FName Section;
	if (__Player/*내력 여부 확인*/)
		Section = TEXT("VitalSlash_Hideblade");
	else
		Section = TEXT("VitalSlash_Standard");

	Super::AnimMontageJumpToSection(Section, __AnimationMontage[EBladeMasterAnimationList::VitalSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

// Q
void UBladeMasterAnimInstance::PlayCounterAttack_LMontage()
{
	// 내력 확인
	if (__Player)
		Super::AnimMontageJumpToSection(TEXT("CounterAttackHideblade_L"), __AnimationMontage[EBladeMasterAnimationList::CounterAttack_L]);
	else
		Super::AnimMontageJumpToSection(TEXT("CounterAttackStandard_L"), __AnimationMontage[EBladeMasterAnimationList::CounterAttack_L]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// E
void UBladeMasterAnimInstance::PlayCounterAttack_RMontage()
{
	Super::AnimMontageJumpToSection(TEXT("CounterAttackStandard_R"), __AnimationMontage[EBladeMasterAnimationList::CounterAttack_R]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// F
void UBladeMasterAnimInstance::PlayUpperSlashMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::UpperSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayBlockingHidebladeMontage()
{
	Super::AnimMontageJumpToSection(TEXT("BlockingLooping"), __AnimationMontage[EBladeMasterAnimationList::BlockingHideblade]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UBladeMasterAnimInstance::PlayBreakDragonAnnihilationMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::BreakDragonAnnihilation]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayBackwardRollMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::BackwardRoll]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

// Tab
void UBladeMasterAnimInstance::PlayEscapeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::Escape]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UBladeMasterAnimInstance::PlayFullMoonSlashMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::FullMoonSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

// WW
void UBladeMasterAnimInstance::PlayForwardStepMontage()
{
	switch (__Player->GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		Super::AnimMontageJumpToSection(TEXT("ForwardStepStandard"), __AnimationMontage[EBladeMasterAnimationList::ForwardStep]);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		Super::AnimMontageJumpToSection(TEXT("ForwardStepHideblade"), __AnimationMontage[EBladeMasterAnimationList::ForwardStep]);
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// SS
void UBladeMasterAnimInstance::PlayBackStepMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::BackStep]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// AA
void UBladeMasterAnimInstance::PlayLeftStepMontage(bool _LeftSideStepDash)
{
	FName Section;
	if (_LeftSideStepDash)
		Section = TEXT("SideStepDash");
	else
		Section = TEXT("Step");

	Super::AnimMontageJumpToSection(Section, __AnimationMontage[EBladeMasterAnimationList::LeftStep]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// DD
void UBladeMasterAnimInstance::PlayRightStepMontage(bool _RightSideStepDash)
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::RightStep]);

	FName Section;
	if (_RightSideStepDash)
		Section = TEXT("SideStepDash");
	else
		Section = TEXT("Step");

	AnimMontageJumpToSection(Section, __AnimationMontage[EBladeMasterAnimationList::RightStep]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

// Z
void UBladeMasterAnimInstance::PlayFlyingSwallowSwordMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::FlyingSwallowSword]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayGroundSplitMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::GroundSplit]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlaySoulBlastMontage()
{
	switch (__Player->GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		Super::AnimMontageJumpToSection(TEXT("SoulBlastStandard"), __AnimationMontage[EBladeMasterAnimationList::SoulBlast]);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		Super::AnimMontageJumpToSection(TEXT("SoulBlastHideblade"), __AnimationMontage[EBladeMasterAnimationList::SoulBlast]);
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

// X
void UBladeMasterAnimInstance::PlayFrontKickMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::FrontKick]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyUnmovable);
}

void UBladeMasterAnimInstance::PlayRotateSoulBladeMontage()
{
	switch (__Player->GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		Super::AnimMontageJumpToSection(TEXT("RotateSoulBladeStandard"), __AnimationMontage[EBladeMasterAnimationList::RotateSoulBlade]);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		Super::AnimMontageJumpToSection(TEXT("RotateSoulBladeHideblade"), __AnimationMontage[EBladeMasterAnimationList::RotateSoulBlade]);
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayDisturbSoulBladeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::DisturbSoulBlade]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

// C
void UBladeMasterAnimInstance::PlayShoulderChargeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::ShoulderCharge]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayWindyMoonSlashMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::WindyMoonSlash]);

	Super::SetSkillState(ESceneCharacterSkillState::FullBodyMovable);
}

void UBladeMasterAnimInstance::PlayWindyMoonSlashFinishMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::WindyMoonSlashFinish]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlaySoulStunLightMontage()
{
	switch (__Player->GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		Super::AnimMontageJumpToSection(TEXT("SoulStunLightStandard"), __AnimationMontage[EBladeMasterAnimationList::SoulStunLight]);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		Super::AnimMontageJumpToSection(TEXT("SoulStunLightHideblade"), __AnimationMontage[EBladeMasterAnimationList::SoulStunLight]);
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

// V
void UBladeMasterAnimInstance::PlayDiffusionSoulMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::DiffusionSoul]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayDiffusionSoulFinishMontage()
{
	switch (__Player->GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		Super::AnimMontageJumpToSection(TEXT("DiffusionSoulFinishStandard"), __AnimationMontage[EBladeMasterAnimationList::DiffusionSoulFinish]);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		Super::AnimMontageJumpToSection(TEXT("DiffusionSoulFinishHideblade"), __AnimationMontage[EBladeMasterAnimationList::DiffusionSoulFinish]);
		break;
	default:
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayPierceMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::Pierce]);

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

void UBladeMasterAnimInstance::PlayGuardSoulBladeMontage()
{
	Super::UpdateMontageMotionCancelTransition(__AnimationMontage[EBladeMasterAnimationList::GuardSoulBlade]);

	switch (__Player->GetCombatStancePosition())
	{
	case EBladeMasterCombatStancePosition::StandardPosition:
		Super::AnimMontageJumpToSection(TEXT("GuardSoulBladeStandard"), __AnimationMontage[EBladeMasterAnimationList::GuardSoulBlade]);
		break;
	case EBladeMasterCombatStancePosition::HidebladePosition:
		Super::AnimMontageJumpToSection(TEXT("GuardSoulBladeHideblade"), __AnimationMontage[EBladeMasterAnimationList::GuardSoulBlade]);
		break;
	}

	Super::SetSkillState(ESceneCharacterSkillState::UpperBodyMovable);
}

// G

void UBladeMasterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
}

void UBladeMasterAnimInstance::NativeUpdateAnimation(float _DeltaSeconds)
{
	Super::NativeUpdateAnimation(_DeltaSeconds);

	Super::UpdateSprintAnimation();
	UpdateAnimStancePosition();
	UpdateAnimationState();
}
