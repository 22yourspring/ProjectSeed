// Copyright Epic Games, Inc. All Rights Reserved.


#include "ProjectSeedGameModeBase.h"

AProjectSeedGameModeBase::AProjectSeedGameModeBase()
{
	ConstructorHelpers::FClassFinder<APawn> PawnClass(TEXT("/Script/Engine.Blueprint'/Game/Unit/Character/Player/Eastern/BladeMaster/BP_BladeMaster.BP_BladeMaster_C'"));
//	ConstructorHelpers::FClassFinder<APawn> PawnClass(TEXT("/Script/Engine.Blueprint'/Game/Unit/Character/Player/Eastern/KungfuFighter/BP_KungfuFighter.BP_KungfuFighter_C'"));

	if (PawnClass.Succeeded())
		DefaultPawnClass = PawnClass.Class;
}
