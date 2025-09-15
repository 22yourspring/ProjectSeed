// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../EasternCharacter.h"
#include "KungfuFighter.generated.h"

/**
 *
 */

UENUM(BlueprintType)
enum class ESubdueType : uint8
{
	TakeDown			UMETA(DisplayName = "제압"),
	FlyTakeDown			UMETA(DisplayName = "공중 제압"),
};

UCLASS()
class PROJECTSEED_API AKungfuFighter : public AEasternCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AKungfuFighter();

private:
	UPROPERTY()
	class UKungfuFighterAnimInstance* __AnimInstance;

public:
	FORCEINLINE UKungfuFighterAnimInstance* GetAnimInstance() { return __AnimInstance; }

public:
	void DamageableAttack() override;

private:
	virtual void ReleaseCombatFunction() override;
	void CharacterMovementLock();

private:
	const uint8	__SequenceNormalMax = 3;
	const uint8	__SequenceDragonFistMax = 4;
	const uint8	__SequenceRedDragonFistMax = 3;
	const uint8	__SequenceWindKickMax = 4;
	const uint8	__SequenceSubdueMultiHitMax = 3;
	const uint8	__SequenceAirMartialDanceMax = 5;

public:
	FORCEINLINE uint8 GetSequenceHitMax() const { return __SequenceNormalMax; }
	FORCEINLINE uint8 GetSequenceDragonFistMax() const { return __SequenceDragonFistMax; }
	FORCEINLINE uint8 GetSequenceRedDragonFistMax() const { return __SequenceRedDragonFistMax; }
	FORCEINLINE uint8 GetSequenceWindKickMax() const { return __SequenceWindKickMax; }
	FORCEINLINE uint8 GetSequenceSubdueMultiHitMax() const { return __SequenceSubdueMultiHitMax; }
	FORCEINLINE uint8 GetSequenceAirMartialDanceMax() const { return __SequenceAirMartialDanceMax; }

public:
	virtual void SequenceHit() override;
	virtual void SequenceHitEnd() override;

	void SequenceDragonFist();
	void SequenceRedDragonFist();
	void SequenceWindKick();
	void SequenceSubdueMultiHit();
	void SequenceAirMartialDance();

private:
	void AnimSequenceIndex(EKungfuFighterAnimationList _AnimationList);

public:
	// 1
	void CounterAttack();
	void Windmill();
	void HeadButting();

	// 2
	void WindKick();
	void DownCounter();
	void Fist();

	// 3
	void LowKick();
	void Choke();

	// 4
	void HeavyPunch();
	void SideSpinKick();
	void Armbar();

	// Left Click
	void SequenceAttack();
	void SequenceAttack0();
	void SequenceAttack1();
	void SequenceAttack2();

	void MultiHitKick();
	void SubdueMultiHit();
	void DashUpper();
	void DragonKick();
	void AerialKick();
	void SkyKick();

	// Right Click
	void DragonFist();
	void RedDragonFist();
	void DigStep();
	void UpperKick();
	void AirMartialDance();
	void TripleKick();

	// Q
	void SideStepLeft();

	// E
	void SideStepRight();

	// F
	void ReSkyKick();
	void FinalAttack();
	void CrushBlow();
	void AbdomenAttack();
	void FrozenFist();

	void BackwardRoll();

	// Tab
	void DarkSoulWave();
	void OpenGate();
	void Subdue();
	void GroundSubdue();
	void FlySubdue();
	void Assault();
	void JumpAttack();
	void Escape();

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
	void AscentDragonKick();

	// X
	void BurstAbdomen();
	void ViolencePunch();

	// C
	void MartialDance();
	void CrashEnergy();

	// V
	void CrushGround();

	// G
	void PaJinMu();

	// B
	void YeomHwangPo();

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