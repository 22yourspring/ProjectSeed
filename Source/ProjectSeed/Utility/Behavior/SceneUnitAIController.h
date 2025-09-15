// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../SystemDataInformation.h"
#include "AIController.h"
#include "SceneUnitAIController.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API ASceneUnitAIController : public AAIController
{
	GENERATED_BODY()

public:
	ASceneUnitAIController();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	class UBehaviorTree*	__BehaviorTree;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	class UBlackboardData*	__BlackboardData;

private:
	void BehaviorTree();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

};
