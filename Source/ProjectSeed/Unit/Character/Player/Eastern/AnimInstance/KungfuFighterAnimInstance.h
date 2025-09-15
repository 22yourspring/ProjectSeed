// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../../../../SystemData/ClassDetailInformation.h"
#include "../EasternAnimInstance.h"
#include "KungfuFighterAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UKungfuFighterAnimInstance : public UEasternAnimInstance
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	UKungfuFighterAnimInstance();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TMap<EKungfuFighterAnimationList, UAnimMontage*>	__AnimationMontage;

private:
	class AKungfuFighter* __Player = nullptr;

public:
	FORCEINLINE void SetAnimInstanceOwner(class AKungfuFighter* _Owner) { __Player = _Owner; }

public:
	UFUNCTION()
	void AnimNotify_SceneHitEvent();

	UFUNCTION()
	void AnimNotify_SequenceHit();
	UFUNCTION()
	void AnimNotify_SequenceHitEnd();

	UFUNCTION()
	void AnimNotify_DragonFist();
	UFUNCTION()
	void AnimNotify_DragonFistEnd();

	UFUNCTION()
	void AnimNotify_RedDragonFist();
	UFUNCTION()
	void AnimNotify_RedDragonFistEnd();

	UFUNCTION()
	void AnimNotify_WindKick();
	UFUNCTION()
	void AnimNotify_WindKickEnd();

	UFUNCTION()
	void AnimNotify_SubdueMultiHit();
	UFUNCTION()
	void AnimNotify_SubdueMultiHitEnd();
	
	UFUNCTION()
	void AnimNotify_AirMartialDance();
	UFUNCTION()
	void AnimNotify_AirMartialDanceEnd();

public:
	// ETC Anim
	void PlayNonCombatSwitchMontage();

	void PlayCounterAttackMontage();								// 1
	void PlayCounterAttackFinishMontage();
	void PlayWindmillMontage();
	void PlayHeadButtingMontage();

	void PlayWindKickMontage();									// 2
	void PlayDownCounterMontage();
	void PlayFistMontage();

	void PlayLowKickMontage();									// 3
	void PlayChokeMontage();
	void PlayHeavyPunchMontage();								// 4
	void PlaySideSpinKickMontage();		
	void PlayArmbarMontage();

	void PlaySequenceAttack0Montage();							// Left Click
	void PlaySequenceAttack1Montage();
	void PlaySequenceAttack2Montage();
	void PlayMultiHitKickMontage();								
	void PlaySubdueMultiHitMontage();
	void PlayDashUpperMontage();
	void PlayDragonKickMontage();
	void PlayAerialKickMontage();
	void PlaySkyKickMontage();

	void PlayDragonFistMontage();								// Right Click
	void PlayRedDragonFistMontage();
	void PlayDigStepMontage();
	void PlayUpperKickMontage();									
	void PlayAirMartialDanceMontage();
	void PlayTripleKickMontage();

	void PlaySideStepLeftMontage();								// Q
	void PlaySideStepRightMontage();								// E

	void PlayReSkyKickMontage();									// F
	void PlayFinalAttackMontage();
	void PlayCrushBlowMontage();
	void PlayAbdomenAttackMontage();
	void PlayFrozenFistMontage();

	void PlayBackwardRollMontage();

	void PlayDarkSoulWaveMontage();								// Tab
	void PlayOpenGateMontage();
	void PlaySubdueMontage();
	void PlaySubdueLoopingMontage();
	void PlayFlySubdueMontage();
	void PlaySubdueFinishMontage();
	void PlayAssaultMontage();
	void PlayJumpAttackMontage();
	void PlayEscapeMontage();		

	void PlayForwardStepMontage();								// WW
	void PlayBackStepMontage();									// SS
	void PlayLeftStepMontage(bool _LeftSideStepDash);			// AA
	void PlayRightStepMontage(bool _RightSideStepDash);			// DD

	void PlayAscentDragonKickMontage();							// Z

	void PlayBurstAbdomenMontage();								// X
	void PlayViolencePunchMontage(bool _Immediately);

	void PlayMartialDanceMontage();								// C
	void PlayCrashEnergyMontage(bool _Immediately);

	void PlayCrushGroundMontage();								// V

	void PlayPaJinMuMontage();									// G
//		   void PlayCounterAttackMontage();								// B

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation();

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds);

};
