// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackBoardData.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

ACharacterAIController::ACharacterAIController()
{
}

void ACharacterAIController::RandomMove()
{
	auto CurrentPawn = GetPawn();

	if (UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetNavigationSystem(GetWorld()))
	{
		FNavLocation RandomLocation;
		if (NavSystem->GetRandomPointInNavigableRadius(CurrentPawn->GetActorLocation(), 5000.f, RandomLocation))
		{
			UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, RandomLocation.Location);
		}
	}
}

void ACharacterAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	GetWorld()->GetTimerManager().SetTimer(__TimerHandle, this, &ACharacterAIController::RandomMove, 3.f, true);
}

void ACharacterAIController::OnUnPossess()
{
	Super::OnUnPossess();

	GetWorld()->GetTimerManager().ClearTimer(__TimerHandle);
}
