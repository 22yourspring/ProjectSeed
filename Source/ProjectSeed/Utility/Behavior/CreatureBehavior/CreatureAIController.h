// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneUnitAIController.h"
#include "CreatureAIController.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API ACreatureAIController : public ASceneUnitAIController
{
	GENERATED_BODY()

public:
	ACreatureAIController();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	
};
