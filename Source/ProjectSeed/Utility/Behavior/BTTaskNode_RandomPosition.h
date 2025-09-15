// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../SystemDataInformation.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskNode_RandomPosition.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UBTTaskNode_RandomPosition : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTaskNode_RandomPosition();

public:
	EBTNodeResult::Type RandomMove(UBehaviorTreeComponent& _OwnerComp);

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
