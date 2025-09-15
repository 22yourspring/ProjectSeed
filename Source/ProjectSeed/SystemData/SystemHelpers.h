// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CollisionShape.h"
#include "../Unit/SceneUnit.h"

UENUM(BlueprintType)
enum class EBehaviorDistanceType : uint8
{
	CharacterIdle,
	CharacterAggro,
	CharacterTrace,
	CharacterDamageable,
};

UENUM(BlueprintType)
enum class ESceneCollisionSweepByChannel : uint8
{
	SweepSingleByChannel		UMETA(DisplayName = "Single Target"),
	SweepMultiByChannel			UMETA(DisplayName = "Area Target"),
	Count,
};

UENUM(BlueprintType)
enum class ESceneCollisionShape : uint8
{
	Capsule		UMETA(DisplayName = "Capsule"),
	Cone		UMETA(DisplayName = "Cone"),
	Count
};

class PROJECTSEED_API FCollisionVolume
{
public:
	explicit FCollisionVolume(float _Radius) noexcept :__Radius(_Radius) {}
	FCollisionVolume() = delete;
	FCollisionVolume(const FCollisionVolume& _Other) = default;
	FCollisionVolume(FCollisionVolume&& _Other) = default;
	~FCollisionVolume() = default;

	float __Radius;
};

class PROJECTSEED_API FCollisionShapeConvertHelpers
{
	FCollisionShapeConvertHelpers() = delete;
	FCollisionShapeConvertHelpers(const FCollisionShapeConvertHelpers& _Other) = delete;
	FCollisionShapeConvertHelpers(FCollisionShapeConvertHelpers&& _Other) = delete;
	~FCollisionShapeConvertHelpers() = default;

public:
	static FCollisionShape Convert(ESceneCollisionShape _Type, FCollisionVolume _Size)
	{
		switch (_Type)
		{
		case ESceneCollisionShape::Capsule:
			return FCollisionShape::MakeSphere(_Size.__Radius);
		case ESceneCollisionShape::Cone:
			return FCollisionShape::MakeSphere(_Size.__Radius);
		}

		return FCollisionShape::MakeSphere(_Size.__Radius);
	}
};

class PROJECTSEED_API FSimpleCollisionHelpers
{
	FSimpleCollisionHelpers() = delete;
	FSimpleCollisionHelpers(const FSimpleCollisionHelpers& _Other) = delete;
	FSimpleCollisionHelpers(FSimpleCollisionHelpers&& _Other) = delete;
	~FSimpleCollisionHelpers() = default;

public:
	static TPair<FHitResult, bool> SweepSingleByChannel(FVector _Near, FVector _Far, ASceneUnit* _Character, float _CollisionRadius)
	{
		if (!_Character)
			return TPair<FHitResult, bool>(FHitResult(), false);

		FHitResult HitResult;
		FCollisionQueryParams Params(NAME_None, false, _Character);

		bool bSweep = _Character->GetWorld()->SweepSingleByChannel(
			OUT HitResult,
			_Near,
			_Far,
			FQuat::Identity,
			ECollisionChannel::ECC_GameTraceChannel3,
			FCollisionShape::MakeSphere(_CollisionRadius),
			Params);

		return 	TPair<FHitResult, bool>(HitResult, bSweep);
	}
};

class PROJECTSEED_API ProjectileMovementHelpers
{
	ProjectileMovementHelpers() = delete;
	ProjectileMovementHelpers(const ProjectileMovementHelpers& _Other) = delete;
	ProjectileMovementHelpers(ProjectileMovementHelpers&& _Other) = delete;
	~ProjectileMovementHelpers() = default;

public:
	static std::tuple<FVector, FRotator, bool> ProjectileOutlook(UCameraComponent* _InGameCamera, AActor* _Actor, bool _Slope);
	static std::tuple<FVector, FRotator, bool> ProjectileFacade(UCameraComponent* _InGameCamera, AActor* _Actor, bool _Slope);
};