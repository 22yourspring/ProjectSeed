// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../UnitAnimInstance.h"
#include "../SceneUnitState/SystemCCEffect.h"
#include "SceneCharacterAnimInstance.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class ESceneCharacterSkillState : uint8
{
	FullBodyUnmovable		UMETA(DisplayName = "FullBodyUnmovable"),
	FullBodyMovable			UMETA(DisplayName = "FullBodyMovable"),
	UpperBodyMovable		UMETA(DisplayName = "UpperBodyMovable"),
	Nothing					UMETA(DisplayName = "Nothing"),
};

UCLASS()
class PROJECTSEED_API USceneCharacterAnimInstance : public UUnitAnimInstance
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	USceneCharacterAnimInstance();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TMap<EFeedBackAnimationList, UAnimMontage*>	__FeedBackMontage;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	UAnimMontage* __PrevEnableMontage = nullptr;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimNonCombatState;					// Combat, Noncombat

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimInjured;							// injured

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool		__AnimInteractionEnvironment;			// AnimationBlend
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	ESceneCharacterSkillState		__SkillState = ESceneCharacterSkillState::Nothing;	// Character Skill Movable

	class ASceneCharacter*			__Character = nullptr;
	
public:
	FORCEINLINE UAnimMontage* GetPrevEnableMontage() { return __PrevEnableMontage; }

public:
	FORCEINLINE void SetAnimInteractionEnvironment(const bool _State) { __AnimInteractionEnvironment = _State; }
	FORCEINLINE bool GetAnimInteractionEnvironment() { return __AnimInteractionEnvironment; }

protected:
	FORCEINLINE void SetAnimNonCombatState(const bool _State) { __AnimNonCombatState = _State; }
	FORCEINLINE bool GetAnimNonCombatState() const { return __AnimNonCombatState; }

public:
	FORCEINLINE void SetSkillState(const ESceneCharacterSkillState _State) { __SkillState = _State; }
	FORCEINLINE ESceneCharacterSkillState GetSkillState() const { return __SkillState; }

	void UpdateMontageMotionCancelTransition(UAnimMontage* _AnimMontage = nullptr, const float _MontageBlendingTime = 0.25f);

private:
	UFUNCTION()
	void AnimNotify_Movement();

public:
	// Cast : 1		Swing : 2		Finish : 3		Exec : 0
	void	AnimMontage(const FName _SectionName, UAnimMontage* _AnimMontage, const float _MontageBlendingTime, bool _ForceUninitialzed);
	void	AnimMontageJumpToSection(const FName _SectionName, UAnimMontage* _AnimMontage, const float _MontageBlendingTime = 0.25f, bool _ForceUninitialzed = true);
	void	AnimMontageJumpToSection(const FName _SectionName, const int32 _SectionIndex, UAnimMontage* _AnimMontage, const float _MontageBlendingTime = 0.25f, bool _ForceUninitialzed = true);
	FName	GetMontageSectionName(const FName _SectionName, const int32 _SectionIndex);

public:
	void CharacterConfirm();
	void UpdateSkillState();
	void UpdateGroundInteraction();
	void UpdateCombatState();
	void UpdateInjured();

public:
	void PlayFeedbackDownBackLowLeftMontage();
	void PlayFeedbackDownBackLowRightMontage();
	void PlayFeedbackDownBackMidLeftMontage();
	void PlayFeedbackDownBackMidRightMontage();
	void PlayFeedbackDownBackTopLeftMontage();
	void PlayFeedbackDownBackTopRightMontage();
	void PlayFeedbackDownBackLoopingMontage();
	void PlayFeedbackDownBackFinishMontage();
	void PlayFeedbackDownFrontMontage();
	void PlayFeedbackDownFrontLoopingMontage();
	void PlayFeedbackDownFrontFinishMontage();

	void PlayFeedbackGroggyBackMontage();
	void PlayFeedbackGroggyFrontMontage();
	void PlayFeedbackGroggyFromDownFrontMontage();
	void PlayFeedbackGroggyFromBounceMontage();
	void PlayFeedbackGroggyLoopingMontage();
	void PlayFeedbackGroggyFinishMontage();

	void PlayFeedbackKnockbackToFrontDownBackMontage();
	void PlayFeedbackKnockbackToFrontDownFrontMontage();
	void PlayFeedbackKnockbackToGroggyBackMontage();
	void PlayFeedbackKnockbackToGroggyFrontMontage();
	void PlayFeedbackKnockbackFinishMontage();

	void PlayFeedbackMidAirFromUpperSlashMontage();
	void PlayFeedbackMidAirFromUpperKickMontage();

	void PlayFeedbackStunMontage();
	void PlayFeedbackStunLoopingMontage();

	void PlayFeedbackDamageFrontMontage();
	void PlayFeedbackDamageBackMontage();

	void PlayFeedbackBossKnockbackMontage();

	void PlayFeedbackTripleKickMontage();

	void PlayFeedbackViolencePunchMontage();

	void PlayFeedbackGroundSubdueMontage();
	void PlayFeedbackFlySubdueMontage();
	void PlayFeedbackSubdueLoopingMontage();
	void PlayFeedbackHeadButtingMontage();
	void PlayFeedbackFistMontage();
	void PlayFeedbackAssaultMontage();

	void PlayFeedbackSubdueMultiHitMontage(uint32 _HitSequenceIndex);

	void PlayFeedbackSubdueFinishMontage();

	void PlayFeedbackArmbarMontage();

	void PlayFeedbackChokeMontage();

	void PlayFeedbackPopupAirToDownFrontMontage();

	void PlayFeedbackDeadDownBackMontage();
	void PlayFeedbackDeadDownFrontMontage();
	void PlayFeedbackDeadKneeMontage();
	void PlayFeedbackDeadMountMontage();

	void PlayFeedbackCaptureMontage();

	void PlayFeedbackAscensionMontage();

	void PlayFeedbackCrashMontage();

	void PlayFeedbackAerialKickMontage();

	void PlayFeedbackSkyKickMontage();

public:
	// the below functions are the native overrides for each phase
	// Native initialization override point
	virtual void NativeInitializeAnimation();

	// Native update override point. It is usually a good idea to simply gather data in this step and 
	// for the bulk of the work to be done in NativeThreadSafeUpdateAnimation.
	virtual void NativeUpdateAnimation(float _DeltaSeconds);

};
