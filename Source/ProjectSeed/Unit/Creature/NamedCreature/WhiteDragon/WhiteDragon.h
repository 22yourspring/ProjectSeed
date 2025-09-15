// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneNamedCreature.h"
#include "WhiteDragon.generated.h"

/**
 *
 */
UCLASS()
class PROJECTSEED_API AWhiteDragon : public ASceneNamedCreature
{
	GENERATED_BODY()

public:
	AWhiteDragon();

	void DamageableAttack() override;

public:
	virtual void OnAnimationMontageEnded(UAnimMontage* _Montage, bool _interrupted) override;

	virtual void SetAnimStateType(EBehaviorDistanceType _Type) override;

private:
	class UWhiteDragonAnimInstance* __AnimInstance;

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
