// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskNode_CharacterTrace.h"
#include "../../Unit/Character/SceneCharacter.h"
#include "../../Unit/Creature/SceneCreature.h"
#include "SceneUnitAIController.h"
#include "../../Components/StatusAssistComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

UBTTaskNode_CharacterTrace::UBTTaskNode_CharacterTrace()
{
	Super::NodeName = TEXT("Character Trace");

	Super::bNotifyTick = true;
}

EBTNodeResult::Type UBTTaskNode_CharacterTrace::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);

	if (ASceneUnitAIController* AIController = Cast<ASceneUnitAIController>(OwnerComp.GetAIOwner()))
	{
		if (ASceneUnit* AICharacter = Cast<ASceneUnit>(AIController->GetPawn()))
		{
			// Detect Character
			if (ASceneUnit* AggroCharacter = Cast<ASceneUnit>(AIController->GetBlackboardComponent()->GetValueAsObject(TEXT("Aggro"))))
			{
				UAIBlueprintHelperLibrary::SimpleMoveToActor(AIController, AggroCharacter);
			}
			else
			{
				AIController->StopMovement();
			}
		}
	}

	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTaskNode_CharacterTrace::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return Super::AbortTask(OwnerComp, NodeMemory);
}

void UBTTaskNode_CharacterTrace::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

	if (ASceneUnitAIController* AIController = Cast<ASceneUnitAIController>(OwnerComp.GetAIOwner()))
	{
		if (ASceneUnit* AICharacter = Cast<ASceneUnit>(AIController->GetPawn()))
		{
			// Detect Character
			if (ASceneUnit* AggroCharacter = Cast<ASceneUnit>(AIController->GetBlackboardComponent()->GetValueAsObject(TEXT("Aggro"))))
			{
				FVector CharacterLocation = AICharacter->GetActorLocation();
				FVector AggroLocation = AggroCharacter->GetActorLocation();

				float Distance = FVector::Distance(CharacterLocation, AggroLocation);

				auto Status = AICharacter->GetStatusAssistComponent()->GetStatus();

				if (Distance <= Status.__MeleeDistance)
				{
					AIController->StopMovement();
					FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
					AICharacter->__IsMeleeAISystem = true;
					return;
				}
				
				else if (Distance <= Status.__RangeSkillDistance)
				{
					AIController->StopMovement();
					FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
					AICharacter->__IsMeleeAISystem = false;
					return;
				}
			}
			else
			{
				AIController->StopMovement();
				FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
			}
		}
	}

	FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
}
