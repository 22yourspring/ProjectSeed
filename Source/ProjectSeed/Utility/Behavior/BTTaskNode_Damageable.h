// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../SystemDataInformation.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskNode_Damageable.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UBTTaskNode_Damageable : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTaskNode_Damageable();

private:
	bool	__IsAIAttacking;

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
