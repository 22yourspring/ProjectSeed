// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../SystemDataInformation.h"
#include "../../SystemData/SystemHelpers.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTDecorator_BehaviorDistance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UBTDecorator_BehaviorDistance : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTDecorator_BehaviorDistance();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	EBehaviorDistanceType	__BehaviorDistanceType;

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
};
