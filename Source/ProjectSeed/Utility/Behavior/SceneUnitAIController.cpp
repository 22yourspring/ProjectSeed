// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneUnitAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackBoardData.h"
#include "BehaviorTree/BlackboardComponent.h"

ASceneUnitAIController::ASceneUnitAIController()
{
}

void ASceneUnitAIController::BehaviorTree()
{
	auto blackboard = Super::GetBlackboardComponent();
	if (Super::UseBlackboard(__BlackboardData, blackboard))
	{
		if (!Super::RunBehaviorTree(__BehaviorTree))
			SystemLogMessage(TEXT("BehaviorTree Run Failed!"));
	}
}

void ASceneUnitAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	BehaviorTree();
}

void ASceneUnitAIController::OnUnPossess()
{
	Super::OnUnPossess();
}
