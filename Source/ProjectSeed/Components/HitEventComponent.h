// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/ActorComponent.h"
#include "../SubSystem/AssistDataBridgeSubsystem.h"
#include "../SystemData/SystemHelpers.h"
#include "../SystemData/ClassDetailInformation.h"
#include "HitEventComponent.generated.h"



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSEED_API UHitEventComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHitEventComponent();

private:
	FVector		__HitEventStartLocation;
	FVector		__HitEventEndLocation;

public:
	FORCEINLINE FVector GetHitEventStartLocation() const { return __HitEventStartLocation; }
	FORCEINLINE void SetHitEventStartLocation(const FVector _Location) { __HitEventStartLocation = _Location; }

	FORCEINLINE FVector GetHitEventEndLocation() const { return __HitEventEndLocation; }
	FORCEINLINE void SetHitEventEndLocation(const FVector _Location) { __HitEventEndLocation = _Location; }

public:
	// Scene Hit Event
	TArray<FHitResult> ExecuteSkill(EFXSystemEffectList _SkillEffect, float _Damage, FVector2D&& _DistNearFar, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D _ConeAngle = {}, AActor* _LocationActor = nullptr) const;
	TArray<FHitResult> ExecuteSkill(FSkillData& _AssistDataBridgeSubsystemData, AActor* _LocationActor = nullptr) const;
	// Scene Move Hit Event
	TArray<FHitResult> ExecuteSkill(EFXSystemEffectList _SkillEffect, float _Damage, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D&& _ConeAngle = {});

private:
	// Scene Hit Event
	TArray<FHitResult> FindObjectInRange(EFXSystemEffectList _SkillEffect, FVector2D& _DistNearFar, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D& _ConeAngle, AActor* _LocationActor) const;
	// Scene Move Hit Event
	TArray<FHitResult> FindObjectInRange(EFXSystemEffectList _SkillEffect, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D& _ConeAngle);

private:
	void HitFXSystemParticleEffect(FHitResult& _HitResult, EFXSystemEffectList _SkillEffect) const;

	void DrawDebugArc(UWorld* World, FVector Center, FVector Forward, float Radius, float AngleDegrees, int32 Segments, FColor Color, bool bPersistentLines = false, float LifeTime = -1.f, uint8 DepthPriority = 0) const;
	void DrawDebugHemisphere(UWorld* World, const FVector& Center, const FVector& ForwardVector, float Radius, float HorizontalAngle, float VerticalAngle, int32 Segments, FColor Color, bool bPersistentLines = false, float LifeTime = 2.0f, uint8 DepthPriority = 0) const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
