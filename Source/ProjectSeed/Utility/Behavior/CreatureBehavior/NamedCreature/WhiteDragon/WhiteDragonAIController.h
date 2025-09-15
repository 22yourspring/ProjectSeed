// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../CreatureAIController.h"
#include "WhiteDragonAIController.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API AWhiteDragonAIController : public ACreatureAIController
{
	GENERATED_BODY()
	
public:
	AWhiteDragonAIController();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
};
