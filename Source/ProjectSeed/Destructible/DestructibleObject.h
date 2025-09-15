// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "GameFramework/Actor.h"
#include "../Interface/DamageableInterface.h"
#include "DestructibleObject.generated.h"

UCLASS()
class PROJECTSEED_API ADestructibleObject : public AActor, public IDamageableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADestructibleObject();

public:
	virtual void ApplyDamage(FVector _ImpactLocation, float _DamageAmount) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destructible", meta = (AllowPrivateAccess = true))
	class UGeometryCollectionComponent* __GeometryCollectionComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destructible")
	class UGeometryCollection*			__GeometryCollectionAsset;

	UFUNCTION(BlueprintCallable, Category = "Destructible")
	void ApplyImpact(FVector _ImpactLocation, float _DamageAmount);

private:
	FTimerHandle __TimerHandle;


private:
	UFUNCTION()
	void OnChaosBreak(const FChaosBreakEvent& BreakEvent);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
