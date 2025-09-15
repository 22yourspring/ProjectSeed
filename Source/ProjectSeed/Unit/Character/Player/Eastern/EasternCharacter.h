// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../PlayerCharacter.h"
#include "EasternCharacter.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API AEasternCharacter : public APlayerCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEasternCharacter();

private:
	UPROPERTY(VisibleAnywhere, Category = Pawn)
	bool	__UsedSprintAction = false;				// Sprint Used

private:
	float	__LaunchVelocity = 3000.f;				// default 3000
	uint8	__SprintLimit = 2;
	uint8	__SprintAble = __SprintLimit;

public:
	FORCEINLINE uint8 GetSprintCount() { return __SprintAble; }
	FORCEINLINE void SetSprintCount(uint8 _Value) { __SprintAble = _Value; }

public:
	FORCEINLINE bool GetSprintAction() { return __UsedSprintAction; }
	FORCEINLINE void SetSprintAction(bool _Value) { __UsedSprintAction = _Value; }

public:
	FORCEINLINE bool SprintConditionConfirm() { return __SprintAble > 0; }
	void Sprint();

private:
	bool	__PlayedlaunchedAnimation = false;	// Sprint

public:
	FORCEINLINE bool GetLauncedCharacter() { return __PlayedlaunchedAnimation; }
	FORCEINLINE void SetLauncedCharacter(const bool _Value) { __PlayedlaunchedAnimation = _Value; }

	void	SprintRotationExecution();
	void	SprintRotationRelease();

protected:
	virtual void Input_KeySlot_WW() override;
	virtual void Input_KeySlot_SS() override;
	virtual void Input_KeySlot_AA() override;
	virtual void Input_KeySlot_DD() override;
	virtual void Input_KeySlot_Shift() override;

private:
	void UpdateSprintState(float _DeltaTime);
	void UpdateReleaseSprint(float _DeltaTime);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};