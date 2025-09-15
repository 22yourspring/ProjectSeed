// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../SystemDataInformation.h"
#include "BehaviorTree/BTService.h"
#include "BTService_CharacterDiscovering.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UBTService_CharacterDiscovering : public UBTService
{
	GENERATED_BODY()
	
public:
	UBTService_CharacterDiscovering();

	void CharacterDiscovering(UBehaviorTreeComponent& OwnerComp);

private:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};
