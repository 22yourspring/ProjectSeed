// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Engine/GameInstance.h"
#include "ProjectSeedGameInstance.generated.h"

/**
 *
 */
UCLASS()
class PROJECTSEED_API UProjectSeedGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UProjectSeedGameInstance();

	virtual void Init() override;
};
