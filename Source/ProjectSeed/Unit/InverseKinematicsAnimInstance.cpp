// Fill out your copyright notice in the Description page of Project Settings.


#include "InverseKinematicsAnimInstance.h"
#include "SceneUnit.h"

UInverseKinematicsAnimInstance::UInverseKinematicsAnimInstance()
{
}

inline void UInverseKinematicsAnimInstance::RenewalLocation()
{
	ASceneUnit* Character = Cast<ASceneUnit>(TryGetPawnOwner());
	if (!IsValid(Character))
		return;

	SetPrevLocation(GetCurrLocation());
	SetCurrLocation(Character->GetActorLocation());
}

inline bool UInverseKinematicsAnimInstance::isPhysicsMoving()
{
	FVector Result = GetCurrLocation() - GetPrevLocation();

	Result.X = static_cast<int32>(Result.X);
	Result.Y = static_cast<int32>(Result.Y);
	Result.Z = static_cast<int32>(Result.Z);

	return Cast<ASceneUnit>(TryGetPawnOwner())->GetVelocity().Size() > 0.01f || (Result.X || Result.Y || Result.Z);
}

FVector UInverseKinematicsAnimInstance::GetOffsetLineTraceRaycast(const FVector _FootLocation, const FVector _RootLocation, const float _UpRayCastRage = 40.f, const float _DownRayCastRage = 50.f) const
{
	FVector StartTrace(_FootLocation.X, _FootLocation.Y, _RootLocation.Z + _UpRayCastRage);
	FVector EndTrace(_FootLocation.X, _FootLocation.Y, _RootLocation.Z - _DownRayCastRage);

	FHitResult OutHitResult;
	FVector Offset = GetWorld()->LineTraceSingleByChannel(OutHitResult, StartTrace, EndTrace, ECollisionChannel::ECC_GameTraceChannel5) ? FVector(0.f, 0.f, OutHitResult.ImpactPoint.Z - _RootLocation.Z) : FVector(0.f, 0.f, 0.f);

	return Offset;
}

inline void UInverseKinematicsAnimInstance::CalculateIKOffset(const ASceneUnit* _Character)
{
	FVector LeftRocation = _Character->GetMesh()->GetSocketLocation("foot_l");
	FVector RightRocation = _Character->GetMesh()->GetSocketLocation("foot_r");
	FVector RootRocation = _Character->GetMesh()->GetSocketLocation("root");
	
	__AnimLeftDestination = GetOffsetLineTraceRaycast(LeftRocation, RootRocation);
	__AnimRightDestination = GetOffsetLineTraceRaycast(RightRocation, RootRocation);
	__AnimHipDestination = __AnimRightDestination.Z > __AnimLeftDestination.Z ? __AnimLeftDestination : __AnimRightDestination;

	AnimationResourceOffset(-2.5f);
}

inline void UInverseKinematicsAnimInstance::InitializeIKOffset()
{
	__AnimLeftFootOffset = { 0.f, 0.f, 0.f };
	__AnimRightFootOffset = { 0.f, 0.f, 0.f };
	__AnimHipPelvisOffset = { 0.f, 0.f, 0.f };
}

inline void UInverseKinematicsAnimInstance::AnimationResourceOffset(const float _Value)
{
	__AnimLeftDestination.Z += _Value;
	__AnimRightDestination.Z += _Value;
	__AnimHipDestination.Z += _Value;
}

inline void UInverseKinematicsAnimInstance::UpdateEffectorLerpTransform()
{
	__AnimLeftFootOffset = FMath::Lerp(__AnimLeftFootOffset, __AnimLeftDestination, __AnimLerpVelocity * GetWorld()->GetDeltaSeconds());
	__AnimRightFootOffset = FMath::Lerp(__AnimRightFootOffset, __AnimRightDestination, __AnimLerpVelocity * GetWorld()->GetDeltaSeconds());
	__AnimHipPelvisOffset = FMath::Lerp(__AnimHipPelvisOffset, __AnimHipDestination, __AnimLerpVelocity * GetWorld()->GetDeltaSeconds());
}

void UInverseKinematicsAnimInstance::Initialize_IK_Referance()
{
	//! Get IKFoot Component from owner
	APawn* Owner = TryGetPawnOwner();
	if (Owner != nullptr)
	{
		UActorComponent* ActorComponent = Owner->GetComponentByClass(UInverseKinematicsComponent::StaticClass());
		if (ActorComponent != nullptr)
		{
			__InverseKinematicsReference = Cast<UInverseKinematicsComponent>(ActorComponent);
			if (__InverseKinematicsReference == nullptr)
				UE_LOG(LogTemp, Warning, TEXT("IKFootRef is nullptr"));
		}
	}
}

void UInverseKinematicsAnimInstance::Renew_IK_AnimationValue()
{
	if (__InverseKinematicsReference == nullptr) return;

	__InverseKinematicsAnimationValue = __InverseKinematicsReference->GetIKAnimationValue();
}

void UInverseKinematicsAnimInstance::Init_IK_AnimationValue()
{
	FMemory::Memzero(&__InverseKinematicsAnimationValue, sizeof(F__IK_AnimationValue));
}

inline void UInverseKinematicsAnimInstance::UpdateInverseKinematics()
{
	UpdateInverseKinematicsTransform();
	UpdateInverseKinematicsRotation();
}

inline void UInverseKinematicsAnimInstance::UpdateInverseKinematicsTransform()
{
	ASceneUnit* Character = Cast<ASceneUnit>(TryGetPawnOwner());
	
	// Exception
	if (!IsValid(Character))		return;

	if (isPhysicsMoving() == false)
	{
		CalculateIKOffset(Character);
		UpdateEffectorLerpTransform();
	}
	else
		InitializeIKOffset();
}

inline void UInverseKinematicsAnimInstance::UpdateInverseKinematicsRotation()
{
	ASceneUnit* Character = Cast<ASceneUnit>(TryGetPawnOwner());

	// Exception
	if (!IsValid(Character))		return;

	if (isPhysicsMoving() == false)
	{
		Renew_IK_AnimationValue();
	}
	else
	{
		Init_IK_AnimationValue();
	}
}

void UInverseKinematicsAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Initialize_IK_Referance();
}

void UInverseKinematicsAnimInstance::NativeUpdateAnimation(const float _DeltaSeconds)
{
	Super::NativeUpdateAnimation(_DeltaSeconds);

	RenewalLocation();

	UpdateInverseKinematics();
}
