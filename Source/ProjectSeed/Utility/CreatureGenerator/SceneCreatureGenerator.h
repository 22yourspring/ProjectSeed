// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../../SystemDataInformation.h"
#include "GameFramework/Actor.h"
#include "SceneCreatureGenerator.generated.h"

UCLASS()
class PROJECTSEED_API ASceneCreatureGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASceneCreatureGenerator();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TSubclassOf<class ASceneCreature>	__SceneCreatureClass;

	class ASceneCreature*	__SceneCreature = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float					__SceneCreatureSpawnDelay = 10.f;
	float					__SceneCreatureSpawnAccTime = 0.f;

public:
	void GenerateSceneCreature();
	void RegenerateSceneCreature(float _DeltaTime);

protected:
	virtual void PostInitializeComponents() override;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
