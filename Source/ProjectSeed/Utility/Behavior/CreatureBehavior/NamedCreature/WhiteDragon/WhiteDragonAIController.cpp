// Fill out your copyright notice in the Description page of Project Settings.


#include "WhiteDragonAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackBoardData.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

AWhiteDragonAIController::AWhiteDragonAIController()
{
	// Behavior Tree
	{
		static ConstructorHelpers::FObjectFinder<UBehaviorTree> BehaviorTree(TEXT("/Script/AIModule.BehaviorTree'/Game/Unit/Creature/NamedCreature/WhiteDragon/BT_WhiteDragon.BT_WhiteDragon'"));
		if (BehaviorTree.Succeeded())
			Super::__BehaviorTree = BehaviorTree.Object;
	}
	
	// Blackboard Data
	{
		static ConstructorHelpers::FObjectFinder<UBlackboardData> BlackboardData(TEXT("/Script/AIModule.BlackboardData'/Game/Unit/Creature/NamedCreature/WhiteDragon/BB_WhiteDragon.BB_WhiteDragon'"));
		if (BlackboardData.Succeeded())
			Super::__BlackboardData = BlackboardData.Object;
	}

}

void AWhiteDragonAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
}

void AWhiteDragonAIController::OnUnPossess()
{
	Super::OnUnPossess();
}
