// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../../../../SystemData/ClassDetailInformation.h"
#include "../EasternAnimInstance.h"
#include "BladeMasterAnimInstance.generated.h"

/**
 *
 */

UCLASS()
class PROJECTSEED_API UBladeMasterAnimInstance : public UEasternAnimInstance
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	UBladeMasterAnimInstance();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TMap<EBladeMasterAnimationList, UAnimMontage*>	__AnimationMontage;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	EBladeMasterCombatStancePosition	__AnimCombatStancePosition;

private:
	class ABladeMaster*	__Player = nullptr;

public:
	FName NonCombatPositionSocketName = TEXT("spine_03_Socket_BladeMaster");
	FName StandardPositionSocketName = TEXT("Hand_R_Socket_BladeMasterStandard");
	FName ReversePositionSocketName = TEXT("Hand_R_Socket_BladeMasterReverse");
	FName HidebladeIdlePositionSocketName = TEXT("Hand_L_Socket_BladeMasterHideblade");

	FORCEINLINE void SetAnimInstanceOwner(class ABladeMaster* _Owner) { __Player = _Owner; }

public:
	UFUNCTION()
	void AnimNotify_SceneHitEvent();

	UFUNCTION()
	void AnimNotify_SceneMoveHitEventStart();

	UFUNCTION()
	void AnimNotify_SceneMoveHitEventEnd();

	UFUNCTION()
	void AnimNotify_PierceSequencesAnimationDisable();
	UFUNCTION()
	void AnimNotify_PierceConfirmTrue();	
	UFUNCTION()
	void AnimNotify_PierceConfirmFalse();

	UFUNCTION()
	void AnimNotify_SequenceHit();
	UFUNCTION()
	void AnimNotify_SequenceHitEnd();
	
	UFUNCTION()
	void AnimNotify_SocketSwapNonCombatPosition();
	UFUNCTION()
	void AnimNotify_SocketSwapStandardPosition();
	UFUNCTION()
	void AnimNotify_SocketSwapReversePosition();
	UFUNCTION()
	void AnimNotify_SocketSwapHidebladePosition();

	virtual void AnimNotify_SprintRotationConfirmTrue() override;

public:
	FORCEINLINE EBladeMasterCombatStancePosition GetAnimInstanceCombatStancePosition() { return __AnimCombatStancePosition; }
	FORCEINLINE void SetAnimInstanceCombatStancePosition(EBladeMasterCombatStancePosition _StancePosition) { __AnimCombatStancePosition = _StancePosition; }


public:	// Blade Master Animation
	inline void UpdateAnimStancePosition();
	void UpdateAnimationState();

public:
	// ETC Anim
	void PlayNonCombatSwitchMontage();
	
	void PlayBlockingStandardMontage();						// 1
	void PlayLegSlashMontage();	

	void PlayRushStandardMontage();							// 2
	void PlayRushStandardFinishMontage();
	void PlayRushHidebladeMontage();
	void PlayRushHidebladeFinishMontage();
	
	void PlayTurningStrikeMontage();							// 3
	void PlaySixComboSlashMontage();
	void PlaySixComboSlashFinishMontage();
	void PlayCounterSlashMontage();
	void PlayCounterSlashFinishMontage();

	void PlayMachSlashMontage();								// 4
	void PlayDownBlockingMontage();
	void PlayDownBlockingFinishMontage();

	void PlaySequenceAttack0Montage();						// Left Click
	void PlaySequenceAttack1Montage();
	void PlaySequenceAttack2Montage();
	void PlayHackMontage();
	void PlayHackFinishMontage();
	void PlayTakeWingMontage();
	void PlayAscensionMontage();
	void PlayBattoMontage();	
	void PlayBodyBladeUnityMontage();
	void PlayBodyBladeUnityFinishMontage();

	void PlayStabMontage();									// Right Click
	void PlayMidAirFiveComboSlashMontage();
	void PlayCrashMontage();
	void PlayLightningSmashMontage();
	void PlayLightningSmashFinishMontage();
	void PlayVitalSlashMontage();			

	void PlayCounterAttack_LMontage();						// Q
	void PlayCounterAttack_RMontage();						// E

	void PlayUpperSlashMontage();							// F
	void PlayBlockingHidebladeMontage();
	void PlayBreakDragonAnnihilationMontage();

	void PlayBackwardRollMontage();

	void PlayEscapeMontage();								// Tab
	void PlayFullMoonSlashMontage();

	void PlayForwardStepMontage();							// WW
	void PlayBackStepMontage();								// SS
	void PlayLeftStepMontage(bool _LeftSideStepDash);		// AA
	void PlayRightStepMontage(bool _RightSideStepDash);		// DD

	void PlayFlyingSwallowSwordMontage();					// Z
	void PlayGroundSplitMontage();
	void PlaySoulBlastMontage();

	void PlayFrontKickMontage();							// X
	void PlayRotateSoulBladeMontage();						
	void PlayDisturbSoulBladeMontage();

	void PlayShoulderChargeMontage();						// C
	void PlayWindyMoonSlashMontage();
	void PlayWindyMoonSlashFinishMontage();
	void PlaySoulStunLightMontage();

	void PlayDiffusionSoulMontage();						// V
	void PlayDiffusionSoulFinishMontage();
	void PlayPierceMontage();				
	void PlayGuardSoulBladeMontage();

//	inline void PlayCounterAttackMontage();					// B

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation();

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds);

};
