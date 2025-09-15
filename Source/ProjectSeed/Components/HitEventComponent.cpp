// Fill out your copyright notice in the Description page of Project Settings.


#include "HitEventComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "StatusAssistComponent.h"
#include "../SystemData/SystemHelpers.h"
#include "../FXSystemEffect/FXParticlePoolingSubsystem.h"
#include "../FXSystemEffect/FXSystemEffectContainerSubsystem.h"
#include "../FXSystemEffect/FXSystemEffect.h"
#include "../FXSystemEffect/FXSystemParticleEffect.h"
#include "../FXSystemEffect/FXSystemNiagaraEffect.h"
#include "../Interface/DamageableInterface.h"
#include "../Destructible/DestructibleObject.h"
#include "../Destructible/FieldSystemDamageInflictor.h"
#include "../Unit/SceneUnit.h"

#include "Engine/DamageEvents.h"

#include "Landscape.h"
#include "LandscapeStreamingProxy.h"

// Sets default values for this component's properties
UHitEventComponent::UHitEventComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

TArray<FHitResult> UHitEventComponent::ExecuteSkill(EFXSystemEffectList _SkillEffect, float _Damage, FVector2D&& _DistNearFar, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D _ConeAngle, AActor* _LocationActor) const
{
	TArray<FHitResult>&& HitResultInRange = FindObjectInRange(_SkillEffect, _DistNearFar, _SweepCollisionbyChannel, _Shape, _CollisionRadius, _ConeAngle, _LocationActor);

	for (FHitResult& HitResult : HitResultInRange)
	{
		if (HitResult.GetActor())
		{
			if (HitResult.GetActor()->Implements<UDamageableInterface>())
			{				
				FDamageEvent DamageEvent;
				HitResult.GetActor()->TakeDamage(Cast<ASceneUnit>(GetOwner())->GetStatusAssistComponent()->GetStatus().__DamageDealt * _Damage, DamageEvent, Cast<ACharacter>(GetOwner())->GetController(), GetOwner());
			}

			// Effect
			if (FXSystemEffectPhysicsCollisionHelpers::IsLandscape(HitResult.GetActor()) == false)
				HitFXSystemParticleEffect(HitResult, _SkillEffect);


			// Chaos Destruction Test
			{
				FVector CurrentLocation = _LocationActor->GetActorLocation();
				FVector TraceEnd = CurrentLocation - FVector(0, 0, 1000); // 아래 방향으로 트레이스

				FHitResult HitResultGround;
				FCollisionQueryParams QueryParams;
				QueryParams.AddIgnoredActor(GetOwner());
				QueryParams.AddIgnoredActor(_LocationActor);
				
				if (GetWorld()->LineTraceSingleByChannel(HitResultGround, CurrentLocation, TraceEnd, ECC_Visibility, QueryParams))
				{
					if (HitResultGround.GetActor()->ActorHasTag(FName("IcePlane")))
					{
						if (_SkillEffect == EFXSystemEffectList::LightningSmash || _SkillEffect == EFXSystemEffectList::CrushGround)
						{
							APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
							FRotator PlayerViewRotation = PlayerController->GetControlRotation();
							FRotator SpawnRotation = FRotator(4.f, 0.f, 0.f);
							SpawnRotation.Yaw = PlayerViewRotation.Yaw;

							GetWorld()->SpawnActor<ADestructibleObject>(ADestructibleObject::StaticClass(), HitResult.ImpactPoint + FVector(0.f, 3.f, 0.f), SpawnRotation);

							auto FieldSystemDamageInflictor = GetWorld()->SpawnActor<AFieldSystemDamageInflictor>(AFieldSystemDamageInflictor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
							FieldSystemDamageInflictor->BreakDamageableMesh(HitResult.ImpactPoint, _CollisionRadius.__Radius);
						}
					}
				}
			}
		}
	}

	return HitResultInRange;
}

TArray<FHitResult> UHitEventComponent::ExecuteSkill(FSkillData& _AssistDataBridgeSubsystemData, AActor* _LocationActor) const
{
	if (_LocationActor == nullptr)
		_LocationActor = Cast<ASceneUnit>(Super::GetOwner());

	return ExecuteSkill(_AssistDataBridgeSubsystemData.__EffectType, _AssistDataBridgeSubsystemData.__Damage, std::move(_AssistDataBridgeSubsystemData.__Distance), _AssistDataBridgeSubsystemData.__SweepChannel, _AssistDataBridgeSubsystemData.__SweepShape, FCollisionVolume(_AssistDataBridgeSubsystemData.__SweepRadius), _AssistDataBridgeSubsystemData.__ConeAngle, _LocationActor);
}

TArray<FHitResult> UHitEventComponent::ExecuteSkill(EFXSystemEffectList _SkillEffect, float _Damage, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D&& _ConeAngle)
{
	TArray<FHitResult>&& HitResultInRange = FindObjectInRange(_SkillEffect, _SweepCollisionbyChannel, _Shape, _CollisionRadius, _ConeAngle);

	for (FHitResult& HitResult : HitResultInRange)
	{
		if (HitResult.GetActor()->Implements<UDamageableInterface>())
			Cast<IDamageableInterface>(HitResult.GetActor())->ApplyDamage(HitResult.ImpactPoint, _Damage);
	}

	return HitResultInRange;
}

TArray<FHitResult> UHitEventComponent::FindObjectInRange(EFXSystemEffectList _SkillEffect, FVector2D& _DistNearFar, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D& _ConeAngle, AActor* _LocationActor) const
{
	FVector SkillLocation = _LocationActor->GetActorLocation();

	TArray<FHitResult> OverlappingObjects;

	FHitResult HitResult;
	TArray<FHitResult> HitResultArray;

	FVector Start = _LocationActor->GetActorLocation() + _LocationActor->GetActorForwardVector() * _DistNearFar.X; // 시작 위치
	FVector End = _LocationActor->GetActorLocation() + _LocationActor->GetActorForwardVector() * _DistNearFar.Y;	// 끝 위치

	bool bSweep = false;

	FCollisionQueryParams Params(NAME_None, false, _LocationActor);
	Params.AddIgnoredActor(GetOwner());

	switch (_SweepCollisionbyChannel)
	{
	case ESceneCollisionSweepByChannel::SweepSingleByChannel:
	{
		if (_Shape == ESceneCollisionShape::Capsule)
		{
			bSweep = GetWorld()->SweepSingleByChannel(
				OUT HitResult,
				Start,
				End,
				FQuat::Identity,
				ECollisionChannel::ECC_GameTraceChannel5,
				FCollisionShapeConvertHelpers::Convert(_Shape, _CollisionRadius),
				Params);
		}
		else if (_Shape == ESceneCollisionShape::Cone)
		{
			_CollisionRadius.__Radius = (End - Start).Size();

			bSweep = GetWorld()->SweepSingleByChannel(
				OUT HitResult,
				Start,
				Start,
				FQuat::Identity,
				ECollisionChannel::ECC_GameTraceChannel5,
				FCollisionShapeConvertHelpers::Convert(_Shape, _CollisionRadius),
				Params);
		}

		if (bSweep)
		{
			if (_Shape == ESceneCollisionShape::Capsule)
			{
				OverlappingObjects.Add(HitResult);
			}

			else if (_Shape == ESceneCollisionShape::Cone)
			{
				FVector Forward = _LocationActor->GetActorForwardVector();
				Forward.Normalize();

				// 최소화된 시점 거리
				const float MinimumDistance = 0.1f;

				FVector HitLocation = HitResult.GetActor()->GetActorLocation();
				FVector DirectionToHit = HitLocation - Start;
				DirectionToHit.Normalize();

				// 정면 벡터와 물체 방향 벡터 간의 각도 계산
				float DotProduct = FVector::DotProduct(DirectionToHit, Forward);
				float RadianAngle = FMath::Acos(DotProduct);

				// 물체가 시점의 앞쪽에 있는지 확인
				if (FVector::DotProduct(DirectionToHit, Forward) > MinimumDistance && FMath::RadiansToDegrees(RadianAngle) <= _ConeAngle.X)
				{
					OverlappingObjects.Add(HitResult);
				}
			}
		}
	}
	break;
	case ESceneCollisionSweepByChannel::SweepMultiByChannel:
	{
		if (_Shape == ESceneCollisionShape::Capsule)
		{
			bSweep = GetWorld()->SweepMultiByChannel(
				OUT HitResultArray,
				Start,
				End,
				FQuat::Identity,
				ECollisionChannel::ECC_GameTraceChannel5,
				FCollisionShapeConvertHelpers::Convert(_Shape, _CollisionRadius),
				Params);
		}
		else if (_Shape == ESceneCollisionShape::Cone)
		{
			_CollisionRadius.__Radius = (End - Start).Size();

			bSweep = GetWorld()->SweepMultiByChannel(
				OUT HitResultArray,
				Start,
				Start,
				FQuat::Identity,
				ECollisionChannel::ECC_GameTraceChannel5,
				FCollisionShapeConvertHelpers::Convert(_Shape, _CollisionRadius),
				Params);
		}

		if (bSweep)
		{
			if (_Shape == ESceneCollisionShape::Capsule)
			{
				OverlappingObjects = HitResultArray;
			}
			else if (_Shape == ESceneCollisionShape::Cone)
			{
				FVector Forward = _LocationActor->GetActorForwardVector();
				Forward.Normalize();

				// 최소화된 시점 거리
				const float MinimumDistance = 0.1f;

				for (const FHitResult& Object : HitResultArray)
				{
					FVector HitLocation = Object.ImpactPoint;
					FVector DirectionToHit = HitLocation - Start;
					DirectionToHit.Normalize();

					// 정면 벡터와 물체 방향 벡터 간의 각도 계산
					float DotProduct = FVector::DotProduct(DirectionToHit, Forward);
					float RadianAngle = FMath::Acos(DotProduct);

					// 물체가 시점의 앞쪽에 있는지 확인
					if (FVector::DotProduct(DirectionToHit, Forward) > MinimumDistance && FMath::RadiansToDegrees(RadianAngle) <= _ConeAngle.X)
					{
						OverlappingObjects.Add(Object);
					}
				}
			}
		}
	}
	break;
	default:
		break;
	}


#if ENABLE_DRAW_DEBUG
	FColor DrawColor = bSweep ? FColor::Red : FColor::Green;
	float DrawDetail = 1.f;

	for (auto i : OverlappingObjects)
		SystemLogMessage(TEXT("%s"), *(i.GetActor()->GetName()));



	// 캡슐의 반지름과 높이 설정
	float Radius;
	float CapsuleHalfHeight = (_DistNearFar.Y - _DistNearFar.X) * 0.5f + _CollisionRadius.__Radius;

	if (_Shape == ESceneCollisionShape::Capsule)
	{
		Radius = _CollisionRadius.__Radius;

		FVector CapsuleCenter = (Start + End) * 0.5f;
		FVector Direction = (End - Start).GetSafeNormal();
		FQuat CapsuleRotation = FQuat::FindBetweenVectors(FVector::UpVector, Direction);

		// DrawDebugCapsule로 캡슐 그리기
		DrawDebugCapsule(
			GetWorld(),
			CapsuleCenter,
			CapsuleHalfHeight,
			Radius,
			CapsuleRotation,
			DrawColor,
			false,
			1.f,
			0,
			DrawDetail
		);
	}
	else if (_Shape == ESceneCollisionShape::Cone)
	{
		DrawColor = OverlappingObjects.Num() ? FColor::Red : FColor::Green;

		/*
		Radius = (End - Start).Size();
		FVector Direction = (End - Start);
		Direction.Normalize();
		// DrawDebugCapsule로 캡슐 그리기
		DrawDebugCone(
			GetWorld(),
			Start,
			Direction,
			Radius,
			FMath::DegreesToRadians(_ConeAngle * 0.5f),
			FMath::DegreesToRadians(_ConeAngle * 0.5f),
			50,
			DrawColor,
			false,
			1.f
		);
		*/

		FVector Forward = (End - Start).GetSafeNormal();
		Radius = (End - Start).Size();

		/*
		// 이 위치에 반원 그리기 호출
		DrawDebugArc(
			GetWorld(),
			Start,
			Forward,
			Radius,
			_ConeAngle,   // 반원을 그리기 위해 180도
			32,           // 분할 세그먼트 수
			DrawColor,
			false,        // 일시적 그리기
			1.f           // 3초 동안 그리기
		);
		*/

		DrawDebugHemisphere(GetWorld(), Start, Forward, Radius, _ConeAngle.X, _ConeAngle.Y, 20, DrawColor);
	}
#endif	

	return OverlappingObjects;
}

TArray<FHitResult> UHitEventComponent::FindObjectInRange(EFXSystemEffectList _SkillEffect, ESceneCollisionSweepByChannel _SweepCollisionbyChannel, ESceneCollisionShape _Shape, FCollisionVolume _CollisionRadius, FVector2D& _ConeAngle)
{
	FVector SkillLocation = GetOwner()->GetActorLocation();

	TArray<FHitResult> OverlappingObjects;

	FVector Start = __HitEventStartLocation;    // 시작 위치
	FVector End = __HitEventEndLocation;        // 끝 위치

	// Capsule Radius Location
	FVector Direction = (End - Start).GetSafeNormal();

	FVector AdjustedStart = Start + Direction * _CollisionRadius.__Radius;
	FVector AdjustedEnd = End - Direction * _CollisionRadius.__Radius;

	bool bSweep = false;

	FCollisionQueryParams Params(NAME_None, false, GetOwner());

	switch (_SweepCollisionbyChannel)
	{
	case ESceneCollisionSweepByChannel::SweepSingleByChannel:
	{
		FHitResult HitResult;
		bSweep = GetWorld()->SweepSingleByChannel(
			OUT HitResult,
			AdjustedStart,
			AdjustedEnd,
			FQuat::Identity,
			ECollisionChannel::ECC_GameTraceChannel5,
			FCollisionShapeConvertHelpers::Convert(_Shape, _CollisionRadius),
			Params);

		if (bSweep)
			OverlappingObjects.Add(HitResult);
	}
	break;
	case ESceneCollisionSweepByChannel::SweepMultiByChannel:
	{
		TArray<FHitResult> HitResultArray;
		bSweep = GetWorld()->SweepMultiByChannel(
			OUT HitResultArray,
			AdjustedStart,
			AdjustedEnd,
			FQuat::Identity,
			ECollisionChannel::ECC_GameTraceChannel5,
			FCollisionShapeConvertHelpers::Convert(_Shape, _CollisionRadius),
			Params);

		for (const FHitResult& Object : HitResultArray)
			OverlappingObjects.Add(Object);
	}
	break;
	default:
		break;
	}

#if ENABLE_DRAW_DEBUG
	FColor DrawColor = bSweep ? FColor::Red : FColor::Green;
	float DrawDetail = 1.f;

	// 캡슐의 반지름과 높이 설정
	float CapsuleRadius = _CollisionRadius.__Radius;
	float CapsuleHalfHeight = (AdjustedEnd - AdjustedStart).Size() * 0.5f + _CollisionRadius.__Radius;  // 캡슐의 높이

	// 캡슐의 중심과 방향 설정
	FVector CapsuleCenter = (AdjustedStart + AdjustedEnd) * 0.5f;
	FVector CapsuleDirection = (AdjustedEnd - AdjustedStart).GetSafeNormal();
	FQuat CapsuleRotation = FQuat::FindBetweenVectors(FVector::UpVector, CapsuleDirection);

	// DrawDebugCapsule로 캡슐 그리기
	DrawDebugCapsule(
		GetWorld(),
		CapsuleCenter,
		CapsuleHalfHeight,
		CapsuleRadius,
		CapsuleRotation,
		DrawColor,
		false,
		1.f,
		0,
		DrawDetail
	);

	/*
	// 디버그 구와 선으로 길이 확인
	DrawDebugSphere(
		GetWorld(),
		AdjustedStart,
		CapsuleRadius,
		12,
		DrawColor,
		false,
		1.f,
		0,
		DrawDetail
	);

	DrawDebugLine(
		GetWorld(),
		AdjustedStart,
		AdjustedEnd,
		DrawColor,
		false,
		1.f,
		0,
		DrawDetail
	);

	DrawDebugSphere(
		GetWorld(),
		AdjustedEnd,
		CapsuleRadius,
		12,
		DrawColor,
		false,
		1.f,
		0,
		DrawDetail
	);
	*/

#endif

	return OverlappingObjects;
}

void UHitEventComponent::HitFXSystemParticleEffect(FHitResult& _HitResult, EFXSystemEffectList _SkillEffect) const
{
	UFXParticlePoolingSubsystem::GetInstance(GetOwner())->PlayFXSystemEffect(_SkillEffect, _HitResult);
}

void UHitEventComponent::DrawDebugArc(UWorld* World, FVector Center, FVector Forward, float Radius, float AngleDegrees, int32 Segments, FColor Color, bool bPersistentLines, float LifeTime, uint8 DepthPriority) const
{
	if (Segments <= 0 || AngleDegrees <= 0.0f || Radius <= 0.0f)
		return; // Ensure valid inputs

	FVector RightVector = FVector::CrossProduct(Forward, FVector::UpVector);
	float HalfAngleRadians = FMath::DegreesToRadians(AngleDegrees * 0.5f);
	float SegmentAngle = AngleDegrees / Segments;

	FVector LastPoint = Center + Forward * Radius;

	for (int32 i = 1; i <= Segments; ++i)
	{
		float CurrentAngle = HalfAngleRadians - FMath::DegreesToRadians(SegmentAngle * i);
		FVector Point = Center + (Forward * FMath::Cos(CurrentAngle) + RightVector * FMath::Sin(CurrentAngle)) * Radius;

		// Draw the line segment from the last point to the current point
		DrawDebugLine(World, LastPoint, Point, Color, bPersistentLines, LifeTime, DepthPriority);
		LastPoint = Point;
	}

	// Draw the last segment connecting back to the start
	DrawDebugLine(World, LastPoint, Center + Forward * Radius, Color, bPersistentLines, LifeTime, DepthPriority);
}

void UHitEventComponent::DrawDebugHemisphere(UWorld* World, const FVector& Center, const FVector& ForwardVector, float Radius, float HorizontalAngle, float VerticalAngle, int32 Segments, FColor Color, bool bPersistentLines, float LifeTime, uint8 DepthPriority) const
{
	// 1. 가로 방향 (X-Y 평면) 반구 그리기
	DrawDebugArc(World, Center, ForwardVector, Radius, HorizontalAngle, Segments, Color, bPersistentLines, LifeTime, DepthPriority);

	// 2. 세로 방향 (Z축 기준) 반구 그리기
	// 기본적인 원 그리기 함수 (Arc처럼 Segment로 나눔)
	FVector RightVector = FVector::CrossProduct(ForwardVector, FVector::UpVector).GetSafeNormal();

	for (int32 i = 0; i <= Segments; i++)
	{
		// 각도를 기반으로 세로 방향으로 회전
		float SegmentAngle = VerticalAngle * (i / (float)Segments) - VerticalAngle * 0.5f;  // 각도 조정
		FVector RotatedForward = ForwardVector.RotateAngleAxis(SegmentAngle, RightVector);

		// 그려진 세로 반구 그리기
		DrawDebugArc(World, Center, RotatedForward, Radius, HorizontalAngle, Segments, Color, bPersistentLines, LifeTime, DepthPriority);
	}
}

// Called when the game starts
void UHitEventComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

}


// Called every frame
void UHitEventComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

