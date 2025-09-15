// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneUnitAIController.h"
#include "CharacterAIController.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API ACharacterAIController : public ASceneUnitAIController
{
	GENERATED_BODY()

public:
	ACharacterAIController();

private:
	void RandomMove();

private:
	FTimerHandle __TimerHandle;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

};
