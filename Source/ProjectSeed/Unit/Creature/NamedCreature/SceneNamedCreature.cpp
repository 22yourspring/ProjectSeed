// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneNamedCreature.h"
#include "SceneNamedCreatureAnimInstance.h"

ASceneNamedCreature::ASceneNamedCreature()
{
	PrimaryActorTick.bCanEverTick = true;

	Super::GetMesh()->SetCollisionProfileName(TEXT("SceneCreature"));
	Super::GetCapsuleComponent()->SetCollisionProfileName(TEXT("CreatureCapsuleProfile"));
}

void ASceneNamedCreature::BeginPlay()
{
	Super::BeginPlay();

	__AnimInstance = Cast<USceneNamedCreatureAnimInstance>(Super::GetMesh()->GetAnimInstance());
}

void ASceneNamedCreature::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ASceneNamedCreature::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
