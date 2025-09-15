// Fill out your copyright notice in the Description page of Project Settings.


#include "PhysicsMovementEventComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "../Unit/SceneUnit.h"

// Sets default values for this component's properties
UPhysicsMovementEventComponent::UPhysicsMovementEventComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UPhysicsMovementEventComponent::InitializedPhysicsMovement(const FVector _Vector, const float _GravityScale)
{
	if (!__CharacterMovementComponent) return;

	// 운동 에너지를 멈추고 중력을 비활성화
	__CharacterMovementComponent->Velocity = _Vector;

	if (Cast<ASceneUnit>(GetOwner())->GetCharacterMovement()->IsFalling())
		__CharacterMovementComponent->GravityScale = _GravityScale;
}

void UPhysicsMovementEventComponent::InitiateGravityPlummet(float _Duration)
{
	InitializedPhysicsMovement();

	// 바닥까지 떨어지게 하는 함수 호출
	EngagePlummet(_Duration);
}

void UPhysicsMovementEventComponent::InitiateLift(float _MinDuration, float _MaxDuration)
{
	InitializedPhysicsMovement();

	// 상승하게 하는 함수 호출
	EngageLift(_MinDuration, _MaxDuration);
}

void UPhysicsMovementEventComponent::ResetGravity()
{
	if (__CharacterMovementComponent)
	{
		// 중력 스케일을 원래대로 되돌립니다.
		__CharacterMovementComponent->GravityScale = __OriginalGravityScale;
		__CharacterMovementComponent->Velocity = FVector::ZeroVector;

		__PhysicsMovementEventComponentsFalling = false;
		__PhysicsMovementEventComponentsLifting = false;

		__IsWaitingForPlummet = false;
	}
}

void UPhysicsMovementEventComponent::Dash(EDashDirection _Value, float _DashDistance, float _LimitedTime)
{
	__IsDashing = true;

	__DashLimitedTime = _LimitedTime;

	InitializedPhysicsMovement(FVector(), 1.f);

	switch (_Value)
	{
	case EDashDirection::Forward:
		__DashDirection = GetOwner()->GetActorForwardVector();
		break;
	case EDashDirection::Rear:
		__DashDirection = -GetOwner()->GetActorForwardVector();
		break;
	case EDashDirection::Right:
		__DashDirection = GetOwner()->GetActorRightVector();
		break;
	case EDashDirection::Left:
		__DashDirection = -GetOwner()->GetActorRightVector();
		break;
	}

	__CharacterMovementComponent->Velocity = FVector::ZeroVector;

	__DashDistance = _DashDistance;

	__DashStartLocation = GetOwner()->GetActorLocation();
	__DashTargetLocation = __DashStartLocation + __DashDirection * __DashDistance;
	__DashElapsedTime = 0.f;
}

void UPhysicsMovementEventComponent::UpdateDash(float _DeltaTime)
{
	if (__IsDashing == false)
		return;

	__DashElapsedTime += _DeltaTime;

	float Alpha = FMath::Clamp(__DashElapsedTime / __DashLimitedTime, 0.f, 1.f);
	FVector CurrentLocation = FMath::Lerp(__DashStartLocation, __DashTargetLocation, Alpha);

	FVector MoveDirection = __DashTargetLocation - CurrentLocation;
	MoveDirection.Normalize();

	float Speed = __DashDistance / __DashLimitedTime;

	// 현재 지형의 NormalVector
	FVector SurfaceNormal = GetSurfaceNormal();
	FVector RightDirection = FVector::CrossProduct(MoveDirection, FVector::UpVector).GetSafeNormal();
	MoveDirection = FVector::CrossProduct(SurfaceNormal, RightDirection).GetSafeNormal();

	float ClineAngle = FMath::Acos(FVector::DotProduct(SurfaceNormal, GetOwner()->GetActorUpVector()));
	float ClineFactor = FMath::Cos(ClineAngle);

	// 경사 여부를 검사.
	if (IsUpSlope())	
		Speed *= ClineFactor; // 오르막에서의 이동 속도
	
	else	
		Speed /= ClineFactor; // 내리막에서의 이동 속도
	
	float Distance = Speed * _DeltaTime;

	FVector NewLocation = GetOwner()->GetActorLocation() + MoveDirection * Distance;

	// 지형과의 충돌을 감지하고 처리
	GetOwner()->SetActorLocation(NewLocation, true);

	// 대쉬 동작이 완료되었는지 검사
	if (IsDashComplete())
	{
		GetOwner()->SetActorLocation(GetSurfaceLocation(NewLocation));
		__IsDashing = false;
	}
}

bool UPhysicsMovementEventComponent::IsDashComplete() const
{
	return __DashElapsedTime >= __DashLimitedTime;
}

bool UPhysicsMovementEventComponent::IsUpSlope() const
{
	// 현재 캐릭터의 Forward 벡터를 사용하여 경사 검사를 수행합니다.
	FVector SurfaceNormal = GetSurfaceNormal();

	// Forward 벡터와 SurfaceNormal 벡터 간의 각도 계산
	float SlopeAngle = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(__DashDirection, SurfaceNormal)));

	// 기울기 각도 조건을 확인하여 내리막 슬로프로 감지합니다.
	return (90.f <= SlopeAngle && SlopeAngle <= 180.f && SlopeAngle - 90.f < __MaxSlopeAngle) ? true : false;
}

FVector UPhysicsMovementEventComponent::GetSurfaceNormal() const
{
	UPrimitiveComponent* CharacterCollision = Cast<ASceneUnit>(GetOwner())->GetCapsuleComponent();

	if (CharacterCollision)
	{
		FHitResult HitResult;
		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(Cast<ASceneUnit>(GetOwner())); // 캐릭터 자신은 무시

		// 캐릭터의 발밑에서 시작
		FVector StartLocation = GetOwner()->GetActorLocation();
		FVector EndLocation = StartLocation + FVector::DownVector * 500.f; // 지면까지의 적절한 거리

		// LineTrace로 표면 노멀 얻기
		if (GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_WorldStatic, QueryParams))
		{
			if (HitResult.bBlockingHit)
			{
				return HitResult.Normal; // 표면 노멀 반환
			}
		}
	}

	return FVector::UpVector;
}

FVector UPhysicsMovementEventComponent::GetSurfaceLocation(FVector _Location) const
{
	return GetSurfaceInformation(_Location).Key;
}

TPair<FVector, FRotator> UPhysicsMovementEventComponent::GetSurfaceInformation(FVector _Location, AActor* _StandardPosition) const
{
	if (_Location == FVector::ZeroVector)
		_Location = GetOwner()->GetActorLocation();

	if (_StandardPosition == nullptr)
		_StandardPosition = GetOwner();

	UPrimitiveComponent* CharacterCollision = Cast<ASceneUnit>(_StandardPosition)->GetCapsuleComponent();

	TPair<FVector, FRotator> SurfaceInfo;

	if (CharacterCollision)
	{
		FHitResult HitResult;

		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(Cast<ASceneUnit>(_StandardPosition));

		FVector StartLocation = _Location;
		FVector EndLocation = StartLocation + FVector::DownVector * 1000.0f;

		StartLocation = _Location + FVector(0.f, 0.f, Cast<UCapsuleComponent>(CharacterCollision)->GetScaledCapsuleHalfHeight()) * 4.f;

		if (GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, QueryParams))
		{
			if (HitResult.bBlockingHit)
			{
				SurfaceInfo.Key = HitResult.ImpactPoint;
				SurfaceInfo.Value = FRotationMatrix::MakeFromZ(HitResult.Normal).Rotator(); // 노말을 기반으로 회전값 생성
				return SurfaceInfo;
			}
		}
	}

	// 기본 위치와 노말 반환
	SurfaceInfo.Key = _StandardPosition->GetActorLocation() + FVector::DownVector * 500.0f;
	SurfaceInfo.Value = FRotationMatrix::MakeFromZ(FVector::UpVector).Rotator();
	return SurfaceInfo;
}

FVector UPhysicsMovementEventComponent::GetPlayerSurfaceLocation(AActor* _StandardPosition, FVector _Offset)
{
	return Cast<ASceneUnit>(_StandardPosition)->GetPhysicsMovementEventComponent()->GetSurfaceLocation(_StandardPosition->GetActorLocation() + _Offset);
}

void UPhysicsMovementEventComponent::EngagePlummet(float _Duration)
{
	if (!__CharacterMovementComponent) return;

	FVector Start = GetOwner()->GetActorLocation();
	FVector End = Start - FVector(0.0f, 0.0f, 1000000.0f);

	// 충돌 결과를 저장할 HitResult
	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(GetOwner());

	FVector GroundLocation;

	// 1. 먼저 몬스터 채널에서 충돌 확인 (ECC_GameTraceChannel2)
	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_GameTraceChannel2, CollisionParams))
	{
		// 몬스터와 충돌한 경우 그 지점을 사용
		GroundLocation = HitResult.ImpactPoint;
	}
	// 2. 몬스터가 없으면 땅 채널에서 충돌 확인 (ECC_Visibility)
	else if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, CollisionParams))
	{
		// 땅과 충돌한 경우 그 지점을 사용
		GroundLocation = HitResult.ImpactPoint;
	}
	else
	{
		// 충돌이 없다면 현재 위치 유지
		GroundLocation = Start;
	}

	float DistanceToGround = FVector::Dist(Start, GroundLocation);
	FVector TargetVelocity = FVector(0.0f, 0.0f, -DistanceToGround / _Duration);

	// 0.5f초 후 Reset
	{
		FTimerDelegate TimerDelegate;
		TimerDelegate.BindLambda([this]()
			{
				ResetGravity();
			});

		GetWorld()->GetTimerManager().SetTimer(__PlummetTimerHandle, TimerDelegate, _Duration, false);
	}

	__CharacterMovementComponent->Velocity = TargetVelocity;
	__PhysicsMovementEventComponentsFalling = true;
}

void UPhysicsMovementEventComponent::EngageLift(float _MinDuration, float _MaxDuration)
{
	if (!__CharacterMovementComponent) return;

	float TargetHeight;
	FVector LiftDestination = GetLiftDestination(TargetHeight);

	float Duration = (_MinDuration > 0.0f && _MaxDuration > 0.0f) ?
		FMath::Clamp(_MinDuration, 0.0f, _MaxDuration) :
		FMath::RandRange(1.f, 3.f);

	__LerpSpeed = 1.f / Duration;
	
	__PhysicsMovementEventComponentsLifting = true;	
	__IsWaitingForPlummet = false;

	__TargetLiftLocation = LiftDestination;
}

FVector UPhysicsMovementEventComponent::GetLiftDestination(float& _OutHeight)
{
	FVector Start = GetOwner()->GetActorLocation();
	FVector End = Start + FVector(0.0f, 0.0f, 10000.0f);

	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(GetOwner());

	FVector LiftDestination;
	float MaxHeight;

	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, CollisionParams))
	{
		LiftDestination = HitResult.ImpactPoint;
		MaxHeight = FVector::Dist(Start, LiftDestination);

		DrawDebugLine(GetWorld(), Start, LiftDestination, FColor::Green, false, 10.0f, 0, 1.0f);
		DrawDebugPoint(GetWorld(), LiftDestination, 10.0f, FColor::Red, false, 10.0f);
	}
	else
	{
		MaxHeight = FMath::RandRange(1500.0f, 3000.0f);
		LiftDestination = Start + FVector(0.0f, 0.0f, MaxHeight);

		DrawDebugLine(GetWorld(), Start, LiftDestination, FColor::Blue, false, 10.0f, 0, 1.0f);
		DrawDebugPoint(GetWorld(), LiftDestination, 10.0f, FColor::Yellow, false, 10.0f);
	}

	float RandomHeight = FMath::RandRange(MaxHeight * 0.25f, MaxHeight - 100.0f);
	LiftDestination = Start + FVector(0.0f, 0.0f, RandomHeight);

	_OutHeight = RandomHeight;

	DrawDebugPoint(GetWorld(), LiftDestination, 10.0f, FColor::Purple, false, 10.0f);

	return LiftDestination;
}

void UPhysicsMovementEventComponent::UpdateLerpPosition()
{ 
	if (!__PhysicsMovementEventComponentsLifting)
		return;

	// 현재 위치 가져오기
	FVector CurrentLocation = GetOwner()->GetActorLocation();

	// 위치를 부드럽게 이동시키기 위한 보간
	FVector NewLocation = FMath::Lerp(CurrentLocation, __TargetLiftLocation, __LerpSpeed * GetWorld()->GetDeltaSeconds());

	// 새로운 위치 설정
	GetOwner()->SetActorLocation(NewLocation);
}

void UPhysicsMovementEventComponent::SchedulePlummetAfterLift()
{
	if (__PhysicsMovementEventComponentsLifting && !__IsWaitingForPlummet)
	{
		float ReachedThreshold = 10.0f;

		if (FVector::Dist(GetOwner()->GetActorLocation(), __TargetLiftLocation) <= ReachedThreshold)
		{
			__IsWaitingForPlummet = true;
			__PhysicsMovementEventComponentsLifting = false;

			float TimeToWait = FMath::RandRange(1.0f, 3.0f);
			FTimerDelegate TimerDelegate;
			TimerDelegate.BindLambda([this]()
				{
					InitiateGravityPlummet(0.5f);
				});

			GetWorld()->GetTimerManager().SetTimer(__PlummetTimerHandle, TimerDelegate, TimeToWait, false);
		}
	}
}

// Called when the game starts
void UPhysicsMovementEventComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	if (ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner()))
	{
		__CharacterMovementComponent = OwnerCharacter->GetCharacterMovement();

		if (__CharacterMovementComponent)
			__OriginalGravityScale = __CharacterMovementComponent->GravityScale;
	}
}

// Called every frame
void UPhysicsMovementEventComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateLerpPosition();

	// 목표 위치에 도달하고 낙하 플래그가 설정되지 않은 경우에만 호출
	SchedulePlummetAfterLift();

	UpdateDash(DeltaTime);
}

