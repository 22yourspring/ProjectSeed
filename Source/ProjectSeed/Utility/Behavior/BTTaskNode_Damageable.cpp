// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskNode_Damageable.h"
#include "SceneUnitAIController.h"
#include "../../Unit/Character/SceneCharacter.h"


UBTTaskNode_Damageable::UBTTaskNode_Damageable()
{
	Super::NodeName = TEXT("Damageable");
	Super::bNotifyTick = true;
}

EBTNodeResult::Type UBTTaskNode_Damageable::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);
	
	if (auto AICharacter = Cast<ASceneUnit>(OwnerComp.GetAIOwner()->GetPawn()))
	{
		// Todo Attack
		AICharacter->DamageableAttack();
		__IsAIAttacking = true;

		// Attack Delegate Registration
		AICharacter->__OnAttackFinished.AddLambda([this]() 
			{
				__IsAIAttacking = false;
			});

		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}

EBTNodeResult::Type UBTTaskNode_Damageable::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::Type();
}

void UBTTaskNode_Damageable::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

	if (!__IsAIAttacking)
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
}
