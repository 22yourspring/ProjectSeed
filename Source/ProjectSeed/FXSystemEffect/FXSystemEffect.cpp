// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemEffect.h"
#include "Landscape.h"
#include "LandscapeStreamingProxy.h"
#include "../Components/PhysicsMovementEventComponent.h"
#include "../Components/HitEventComponent.h"
#include "../Components/StatusAssistComponent.h"
#include "../Components/HitEventComponent.h"
#include "../Unit/SceneUnit.h"
#include "FXParticlePoolingSubsystem.h"
#include "FXSystemEffectContainerSubsystem.h"

// Sets default values
AFXSystemEffect::AFXSystemEffect()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// SceneComponent
	{
		__SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));
		Super::SetRootComponent(__CapsuleComponent);
	}

	// CapsuleComponent
	{
		__CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
		__CapsuleComponent->InitCapsuleSize(50.f, 200.f);
		__CapsuleComponent->SetWorldRotation(FRotator(0.f, 0.f, 90.f));
		__CapsuleComponent->SetRelativeLocation(FVector(185.f, 0.f, 0.f));

		__CapsuleComponent->SetCollisionProfileName(TEXT("SceneSkillRangeProfile"));
		__CapsuleComponent->SetGenerateOverlapEvents(true);
		__CapsuleComponent->SetNotifyRigidBodyCollision(true);

		__CapsuleComponent->SetupAttachment(__SceneComponent);
	}
}

void AFXSystemEffect::ActivateEffect(ASceneUnit* _Owner, FRotator _Rotation)
{
	__Owner = _Owner;
}

void AFXSystemEffect::DeactivateEffect()
{
	__Owner = nullptr;
}

void AFXSystemEffect::DeactiveTimer()
{
	// Destroy Timer
	{
		FTimerDelegate TimerDelegate;
		TimerDelegate.BindLambda([this]()
			{
				DeactivateEffect();
			});
		GetWorld()->GetTimerManager().SetTimer(__DeActiveHandle, TimerDelegate, 60.f, false);
	}
}

void AFXSystemEffect::AdjustSlope(float _DeltaTime)
{
	if (__IsSlope && __SlopeActive)
	{
		FVector CurrentLocation = GetActorLocation();
		FVector TraceEnd = CurrentLocation - FVector(0, 0, 1000); // 아래 방향으로 트레이스

		FHitResult HitResult;
		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(this);

		// 라인 트레이스
		if (GetWorld()->LineTraceSingleByChannel(HitResult, CurrentLocation, TraceEnd, ECC_Visibility, QueryParams))
		{
			if (HitResult.GetActor()->IsA(ALandscape::StaticClass()) || HitResult.GetActor()->IsA(ALandscapeStreamingProxy::StaticClass())
				|| HitResult.GetActor()->ActorHasTag(FName("Landscape")))
			{
				FVector ImpactNormal = HitResult.ImpactNormal;
				FVector Velocity = GetVelocity();

				// 슬로프 처리: 현재 속도를 유지하면서 방향만 조정
				FVector NewDirection = FVector::VectorPlaneProject(Velocity, ImpactNormal);
				if (NewDirection.SizeSquared() > 0.0f)
					NewDirection.Normalize();

				FVector NewVelocity = NewDirection * Velocity.Size();
				Velocity.Z = NewVelocity.Z;

				// 현재 회전 상태 유지
				FRotator CurrentRotation = GetActorRotation();

				// 충돌면에 맞춰서 새로운 방향으로 회전 조정
				FVector ForwardVector = GetActorForwardVector();

				// 충돌면 방향과 기존 방향의 차이 계산
				FQuat RotationQuat = FQuat::FindBetweenVectors(ForwardVector, NewDirection);
				FQuat NewRotationQuat = RotationQuat * FQuat(CurrentRotation);

				// 새로운 회전 적용
				SetActorRotation(NewRotationQuat.Rotator());

				// 새로운 속도 설정
				SetVelocity(std::move(Velocity));

				// 위치 보정: 속도가 유지되지만 지형을 뚫고 들어가지 않도록 보정
				FVector NewLocation = CurrentLocation + NewDirection * Velocity.Size() * _DeltaTime;
				if (NewLocation.Z < HitResult.ImpactPoint.Z) // 충돌 시 위치 조정
					SetActorLocation(HitResult.ImpactPoint + ImpactNormal);
			}
		}
	}
}

// Called when the game starts or when spawned
void AFXSystemEffect::BeginPlay()
{
	Super::BeginPlay();
	
	DeactiveTimer();
}

// Called every frame
void AFXSystemEffect::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFXSystemEffect::FXSystemEffectPlayAdjustPitch(EFXSystemEffectList _EffectList, FVector _Direction, FVector _Offset, ASceneUnit* _StandardLocation)
{
	// Direction 벡터 계산
	float PitchAngle = FMath::Atan2(_Direction.Z, _Direction.Size2D()) * (180.f / PI);
	FRotator FinalRotation = _Direction.Rotation();
	FinalRotation.Pitch = PitchAngle;  // Pitch 값을 경사도로 설정

	// 플레이어의 위치 및 방향 정보를 가져옴
	FVector EffectLocation = UPhysicsMovementEventComponent::GetPlayerSurfaceLocation(_StandardLocation, _Offset);

	// 이펙트 재생
	UFXParticlePoolingSubsystem::GetInstance(_StandardLocation->GetWorld())->PlayFXSystemEffect(_EffectList, EffectLocation, FinalRotation, FRotator::ZeroRotator);
}

void AFXSystemEffect::ProjectileCollision()
{
	if (GetFXSystemOwner() && IsEffectActive())
	{
		auto StatusTable = GetFXSystemOwner()->GetStatusAssistComponent()->GetSkillDataTable();
		auto EffectIndex = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXEffectDataTableCombine(__SkillType);

		// 스킬이 실행되고, 관통 스킬이 아니면 이후 충돌 방지
		auto OverlapedObject = GetFXSystemOwner()->GetHitEventComponent()->ExecuteSkill(StatusTable->__SceneSkillData[EffectIndex], this);
		if (OverlapedObject.Num() > 0)
		{			
			if (FXSystemEffectPhysicsCollisionHelpers::IsLandscape(OverlapedObject[0].GetActor()) == false)
			{
				if (StatusTable->__SceneSkillData[EffectIndex].__SweepChannel == ESceneCollisionSweepByChannel::SweepSingleByChannel)
					DeactivateEffect();
			}
		}
	}
}

bool FXSystemEffectPhysicsCollisionHelpers::IsLandscape(AActor* _OverlapedObject)
{
	if (_OverlapedObject->IsA(ALandscape::StaticClass()) || _OverlapedObject->IsA(ALandscapeStreamingProxy::StaticClass())
		|| _OverlapedObject->ActorHasTag(FName("Landscape")))
		return true;

	return false;
}