// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Field/FieldSystemActor.h"
#include "FieldSystemDamageInflictor.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API AFieldSystemDamageInflictor : public AFieldSystemActor
{
	GENERATED_BODY()

public:
	AFieldSystemDamageInflictor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision", meta = (AllowPrivateAccess = true))
	class USphereComponent* __SphereCollision;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RadialFalloff", meta = (AllowPrivateAccess = true))
	class URadialFalloff*	__RadialFallOff;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RadialFalloff", meta = (AllowPrivateAccess = true))
	class URadialVector*	__RadialVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RadialFalloff", meta = (AllowPrivateAccess = true))
	class UCullingField*	__CullingField;

private:
	FTimerHandle __TimerHandle;

public:
	void BreakDamageableMesh(FVector _BreakLocation, float _BreakRadius);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
