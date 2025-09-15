// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneCreature.h"
#include "SceneNamedCreature.generated.h"

/**
 *
 */
UCLASS()
class PROJECTSEED_API ASceneNamedCreature : public ASceneCreature
{
	GENERATED_BODY()

public:
	ASceneNamedCreature();


protected:
	class USceneNamedCreatureAnimInstance* __AnimInstance;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
