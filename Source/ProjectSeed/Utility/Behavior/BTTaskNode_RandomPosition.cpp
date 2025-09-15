// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskNode_RandomPosition.h"
#include "NavigationSystem.h"
#include "SceneUnitAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackBoardData.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

UBTTaskNode_RandomPosition::UBTTaskNode_RandomPosition()
{
	Super::NodeName = TEXT("Random Position");
}

EBTNodeResult::Type UBTTaskNode_RandomPosition::RandomMove(UBehaviorTreeComponent& _OwnerComp)
{
	if (auto CurrentPawn = _OwnerComp.GetAIOwner()->GetPawn())
	{
		if (UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetNavigationSystem(GetWorld()))
		{
			FNavLocation RandomLocation;
			if (NavSystem->GetRandomPointInNavigableRadius(CurrentPawn->GetActorLocation(), 5000.f, RandomLocation))
			{
				_OwnerComp.GetBlackboardComponent()->SetValueAsVector(FName(TEXT("RandomPosition")), RandomLocation.Location);
				return EBTNodeResult::Succeeded;
			}
		}
	}
	return EBTNodeResult::Failed;
}

EBTNodeResult::Type UBTTaskNode_RandomPosition::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);

	return Result = RandomMove(OwnerComp);
}
