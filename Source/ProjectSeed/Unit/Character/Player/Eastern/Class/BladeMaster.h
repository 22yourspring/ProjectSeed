// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../EasternCharacter.h"
#include "BladeMaster.generated.h"

/**
 *
 */

UCLASS()
class PROJECTSEED_API ABladeMaster : public AEasternCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABladeMaster();

private:
	UPROPERTY()
	class UBladeMasterAnimInstance* __AnimInstance;

private:
	UPROPERTY()
	EBladeMasterCombatStancePosition __CombatStancePosition = EBladeMasterCombatStancePosition::StandardPosition;

public:
	FORCEINLINE UBladeMasterAnimInstance* GetAnimInstance() { return __AnimInstance; }

public:
	FORCEINLINE EBladeMasterCombatStancePosition GetCombatStancePosition() { return __CombatStancePosition; }
	FORCEINLINE void SetCombatStancePosition(EBladeMasterCombatStancePosition _StancePosition) { __CombatStancePosition = _StancePosition; }

public:
	void DamageableAttack() override;

private:
	virtual void ReleaseCombatFunction() override;
	void CharacterMovementLock();

private:
	bool	ConfirmToPierceLimit();
	bool PierceSequenceConfirm();

private:
	bool				__PierceIsSequenceIntervalReady = true;
	uint8				__PierceHit = 0;
	uint8				__PierceCount = 0;
	const uint8			__PierceLimit = 3;
	FVector				__PierceMovement = {};

	bool				__BodyBladeUnityAir = true;

	const uint8			__SequenceNormalMax = 3;

public:
	FORCEINLINE bool GetPierceSequenceIntervalReady() const { return __PierceIsSequenceIntervalReady; }
	FORCEINLINE void SetPierceSequenceIntervalReady(const bool _Value) { __PierceIsSequenceIntervalReady = _Value; }

	FORCEINLINE uint8 GetPierceHit() const { return __PierceHit; }
	FORCEINLINE void SetPierceHit(const uint8 _Value) { __PierceHit = _Value; }
	FORCEINLINE uint8 GetPierceCount() const { return __PierceCount; }
	FORCEINLINE uint8 GetPierceLimit() const { return __PierceLimit; }

	FORCEINLINE void SetPierceCount(const uint8 _Value) { __PierceCount = _Value; }

	FORCEINLINE bool GetBodyBladeUnityAirState() const { return __BodyBladeUnityAir; }
	FORCEINLINE void SetBodyBladeUnityAirState(const bool _State) { __BodyBladeUnityAir = _State; }

	FORCEINLINE uint8 GetSequenceHitMax() const { return __SequenceNormalMax; }

public:
	virtual void SequenceHit() override;
	virtual void SequenceHitEnd() override;

private:
	void AnimSequenceIndex(EBladeMasterAnimationList _AnimationList);

public:
	// 1
	void BlockingStandard();
	void LegSlash();

	// 2
	void RushStandard();
	void RushHideblade();

	// 3
	void TurningStrike();
	void SixComboSlash();
	void CounterSlash();

	// 4
	void MachSlash();
	void DownBlocking();

	// Left Click
	void SequenceAttack();
	void SequenceAttack0();
	void SequenceAttack1();
	void SequenceAttack2();
	void Hack();
	void TakeWing();
	void Ascension();
	void Batto();
	void BodyBladeUnity();

	// Right Click
	void Stab();
	void MidAirFiveComboSlash();
	void Crash();
	void LightningSmash();
	void VitalSlash();

	// Q
	void CounterAttack_L();

	// E
	void CounterAttack_R();

	// F
	void UpperSlash();
	void BlockingHideblade();
	void AuhgumShield();
	void BreakDragonAnnihilation();

	void BackwardRoll();

	// Tab
	void Escape();
	void FullMoonSlash();

	// S
	void DropDown();

	// WW
	void ForwardStep();

	// SS
	void BackStep();

	// AA
	void LeftStep(bool _LeftSideStepDash);

	// DD
	void RightStep(bool _RightSideStepDash);

	// Z
	void FlyingSwallowSword();
	void GroundSplit();
	void SoulBlast();

	// X
	void FrontKick();
	void GuardSoulBlade();
	void DisturbSoulBlade();

	// C
	void ShoulderCharge();
	void WindyMoonSlash();
	void SoulStunLight();

	// V
	void DiffusionSoul();
	void Pierce();
	void RotateSoulBlade();

	// G
	void Igiauhgum();

	// B
	void YuSeongAnnihilation();

protected:
	virtual void Input_KeySlot_WW() override;
	virtual void Input_KeySlot_SS() override;
	virtual void Input_KeySlot_AA() override;
	virtual void Input_KeySlot_DD() override;

	virtual void Input_KeySlot_1() override;
	virtual void Input_KeySlot_2() override;
	virtual void Input_KeySlot_3() override;
	virtual void Input_KeySlot_4() override;

	virtual void Input_KeySlot_LeftClick() override;
	virtual void Input_KeySlot_RightClick() override;

	virtual void Input_KeySlot_Q() override;
	virtual void Input_KeySlot_E() override;

	virtual void Input_KeySlot_F() override;

	virtual void Input_KeySlot_Tab() override;
	virtual void Input_KeySlot_Shift() override;
	virtual void Input_KeySlot_Space() override;

	virtual void Input_KeySlot_Z() override;
	virtual void Input_KeySlot_X() override;
	virtual void Input_KeySlot_C() override;
	virtual void Input_KeySlot_V() override;
	virtual void Input_KeySlot_G() override;
	virtual void Input_KeySlot_B() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PostInitializeComponents() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};