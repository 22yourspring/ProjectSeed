// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneCreature.h"
#include "SceneCreatureAnimInstance.h"
#include "../../Utility/Behavior/CreatureBehavior/CreatureAIController.h"

ASceneCreature::ASceneCreature()
{
	PrimaryActorTick.bCanEverTick = true;

	// Collision Profile
	{
		Super::GetCapsuleComponent()->SetCollisionProfileName(TEXT("SceneCreature"));
	}

	// AI Controller
	{
		Super::AIControllerClass = ACreatureAIController::StaticClass();
	}
}

void ASceneCreature::SetAnimStateType(EBehaviorDistanceType _Type)
{
	if (__AnimInstance)
		__AnimInstance->SetAnimStateType(_Type);
}

void ASceneCreature::BeginPlay()
{
	Super::BeginPlay();

	__AnimInstance = Cast<USceneCreatureAnimInstance>(Super::GetMesh()->GetAnimInstance());
}

void ASceneCreature::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ASceneCreature::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
