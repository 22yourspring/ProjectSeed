// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneUnit.h"
#include "../../SystemData/SystemHelpers.h"
#include "SceneCreature.generated.h"

/**
 *
 */
UCLASS()
class PROJECTSEED_API ASceneCreature : public ASceneUnit
{
	GENERATED_BODY()

public:
	ASceneCreature();

protected:
	class ASceneCreatureGenerator*		__CreatureGenerator;
	class USceneCreatureAnimInstance*	__AnimInstance;

public:
	virtual void SetAnimStateType(EBehaviorDistanceType _Type);

public:
	FORCEINLINE void SetSceneCraetureGeneratorOwner(class ASceneCreatureGenerator* _Owner) { __CreatureGenerator = _Owner; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
