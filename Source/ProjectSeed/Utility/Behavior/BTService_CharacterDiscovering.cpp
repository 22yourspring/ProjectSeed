// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_CharacterDiscovering.h"
#include "../../Unit/Character/SceneCharacter.h"
#include "../../SystemData/SystemHelpers.h"
#include "SceneUnitAIController.h"
#include "../../Components/StatusAssistComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTService_CharacterDiscovering::UBTService_CharacterDiscovering()
{
	Super::NodeName = TEXT("Character Detector");
	Super::Interval = 0.5f;
}

void UBTService_CharacterDiscovering::CharacterDiscovering(UBehaviorTreeComponent& OwnerComp)
{
	if (ASceneUnit* AICharacter = Cast<ASceneUnit>(OwnerComp.GetAIOwner()->GetPawn()))
	{
		// Detector Boss Computer Character
		auto Status = AICharacter->GetStatusAssistComponent()->GetStatus();

		auto Result = FSimpleCollisionHelpers::SweepSingleByChannel(AICharacter->GetActorLocation(), AICharacter->GetActorLocation(), AICharacter, Status.__AggroDistance);

#if ENABLE_DRAW_DEBUG
		FColor DrawColor = Result.Value ? FColor::Red : FColor::Green;
		// DrawDebugSphere(GetWorld(), Character->GetActorLocation(), Status.__AggroDistance, 10, DrawColor, false, 0.3f);
		DrawDebugCapsule(GetWorld(), AICharacter->GetActorLocation(), Status.__AggroDistance, Status.__AggroDistance, FQuat::Identity, DrawColor, false, 0.3f, 0, 1.f);
#endif
		if (Result.Value)
			OwnerComp.GetBlackboardComponent()->SetValueAsObject(TEXT("Aggro"), Result.Key.GetActor());
		else
			OwnerComp.GetBlackboardComponent()->SetValueAsObject(TEXT("Aggro"), nullptr);
	}
}

void UBTService_CharacterDiscovering::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	CharacterDiscovering(OwnerComp);
}
