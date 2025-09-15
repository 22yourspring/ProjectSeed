// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneCreatureGenerator.h"
#include "../../Unit/Creature/SceneCreature.h"

// Sets default values
ASceneCreatureGenerator::ASceneCreatureGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ASceneCreatureGenerator::GenerateSceneCreature()
{
	if (__SceneCreatureClass)
	{
		FActorSpawnParameters param;
		param.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		__SceneCreature = GetWorld()->SpawnActor<ASceneCreature>(__SceneCreatureClass, Super::GetActorLocation(), Super::GetActorRotation(), param);

		__SceneCreature->SetSceneCraetureGeneratorOwner(this);
	}
}

void ASceneCreatureGenerator::RegenerateSceneCreature(float _DeltaTime)
{
	if (!__SceneCreature)
	{
		__SceneCreatureSpawnAccTime += _DeltaTime;

		if (__SceneCreatureSpawnAccTime >= __SceneCreatureSpawnDelay)
		{
			__SceneCreatureSpawnAccTime = 0.f;

			GenerateSceneCreature();
		}
	}
}

void ASceneCreatureGenerator::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	GenerateSceneCreature();
}

// Called when the game starts or when spawned
void ASceneCreatureGenerator::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void ASceneCreatureGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RegenerateSceneCreature(DeltaTime);
}

