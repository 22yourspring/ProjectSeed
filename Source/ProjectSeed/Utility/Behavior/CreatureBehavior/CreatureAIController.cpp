// Fill out your copyright notice in the Description page of Project Settings.


#include "CreatureAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackBoardData.h"
#include "BehaviorTree/BlackboardComponent.h"

ACreatureAIController::ACreatureAIController()
{
}

void ACreatureAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
}

void ACreatureAIController::OnUnPossess()
{
	Super::OnUnPossess();
}
