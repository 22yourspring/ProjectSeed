// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneUnit.h"
#include "SceneCharacter.generated.h"

/**
 *
 */



UCLASS()
class PROJECTSEED_API ASceneCharacter : public ASceneUnit
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASceneCharacter();

public:
	const float		__FORWARD_NORMAL_SPEED = 600.f;
	const float		__REAR_NORMAL_SPEED = 300.f;
	const float		__FORWARD_SPRINT_SPEED = 2000.f;
	const float		__MAX_ACCELERATION = 2048.f;
	const float		__JUMP_Z_NORMAL_VELOCITY = 600.f;
	const float		__JUMP_Z_SPRINT_VELOCITY = 2000.f;


protected:
	void MoveSpeedControl();

private:
	UAnimMontage*	__InterruptedMontage = nullptr;


public:
	virtual void OnAnimationMontageEnded(UAnimMontage* _Montage, bool _interrupted) override;
	
	UFUNCTION()
	void OnAnimationMontageStarted(UAnimMontage* _Montage);

public:
	FORCEINLINE UAnimMontage* GetInterruptedMontage() const { return __InterruptedMontage; }
	FORCEINLINE void SetInterruptedMontage(UAnimMontage* _Montage) { __InterruptedMontage = _Montage; }

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	ESceneUnitState		__CharacterState;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool				__NonCombatState = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool				__Injured = false;

protected:
	UPROPERTY(VisibleAnywhere, Category = Pawn)
	bool	__UsedMovingSkillAction = false;		// WSAD Skill Action Used
	bool	__LandingFinishState = false;

protected:
	bool ConfirmSprintAnimationTransitionToStateNothing(UAnimMontage* _Montage);

public:
	FORCEINLINE ESceneUnitState GetCharacterState() const { return __CharacterState; }
	FORCEINLINE void SetCharacterState(const ESceneUnitState _State) { __CharacterState = _State; }

public:
	FORCEINLINE bool GetNonCombatState() const { return __NonCombatState; }
	FORCEINLINE void SetNonCombatState(const bool _State) { __NonCombatState = _State; }
					 
	FORCEINLINE bool GetInjured() const { return __Injured; }
	FORCEINLINE void SetInjured(const bool _setInjured) { __Injured = _setInjured; }

public:
	FORCEINLINE bool GetMovingSkillAction() const { return __UsedMovingSkillAction; }
	FORCEINLINE void SetMovingSkillAction(const bool _Value) { __UsedMovingSkillAction = _Value; }

public:
	FORCEINLINE bool GetLandingFinishState() const { return __LandingFinishState; }
	FORCEINLINE void SetLandingFinishState(const bool _Value) { __LandingFinishState = _Value; }

public:
	void ReleaseCombatConfirmTime(const float _DeltaTime);
	bool ExceptionCombatStateUpdate(const float& _ConfirmTime);

public:
	UPROPERTY(VisibleAnywhere, Category = Pawn)
	float	__ConfirmTime;
	float	__CombatLimitTime = 5.f;

public:
	FORCEINLINE void SetReleaseCombatConfirmTime(const float _Value) { __ConfirmTime = _Value; }
	FORCEINLINE void SetReleaseCombatConfirmLimitTime(const float _Value) { __CombatLimitTime = _Value; }

protected:
	virtual void ReleaseCombatFunction() {};
	virtual void Input_KeySlot_Space() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};