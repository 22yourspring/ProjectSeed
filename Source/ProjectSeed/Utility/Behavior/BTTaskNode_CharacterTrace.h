// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../SystemDataInformation.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskNode_CharacterTrace.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UBTTaskNode_CharacterTrace : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTaskNode_CharacterTrace();  

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds);
};
