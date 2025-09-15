// Fill out your copyright notice in the Description page of Project Settings.


#include "BTDecorator_BehaviorDistance.h"
#include "../../SystemData/SystemHelpers.h"
#include "SceneUnitAIController.h"
#include "../../Components/StatusAssistComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTDecorator_BehaviorDistance::UBTDecorator_BehaviorDistance()
{
	Super::NodeName = TEXT("Behavior Distance");
}

bool UBTDecorator_BehaviorDistance::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	bool Result = Super::CalculateRawConditionValue(OwnerComp, NodeMemory);

	if (ASceneUnit* AICharacter = Cast<ASceneUnit>(OwnerComp.GetAIOwner()->GetPawn()))
	{
		// Detect Character
		if (ASceneUnit* AggroCharacter = Cast<ASceneUnit>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(TEXT("Aggro"))))
		{
			FVector CharacterLocation = AICharacter->GetActorLocation();
			FVector AggroLocation = AggroCharacter->GetActorLocation();

			float Distance = FVector::Distance(CharacterLocation, AggroLocation);
			float ConfirmDistance = 0.0f;

			auto Status = AICharacter->GetStatusAssistComponent()->GetStatus();
			switch (__BehaviorDistanceType)
			{
			case EBehaviorDistanceType::CharacterAggro:
				ConfirmDistance = Status.__AggroDistance;
				break;
			case EBehaviorDistanceType::CharacterTrace:
				ConfirmDistance = Status.__TraceDistance;
				break;
			case EBehaviorDistanceType::CharacterDamageable:
				ConfirmDistance = Status.__RangeSkillDistance;
				break;
			default:
				break;
			}

			return Distance <= ConfirmDistance;
		}
	}

	return false;
}
