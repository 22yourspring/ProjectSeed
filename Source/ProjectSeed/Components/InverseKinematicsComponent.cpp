// Fill out your copyright notice in the Description page of Project Settings.


#include "InverseKinematicsComponent.h"
#include "../Unit/SceneUnit.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/CapsuleComponent.h"

// Sets default values for this component's properties
UInverseKinematicsComponent::UInverseKinematicsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	__IKFeetInterpSpeed = 22.0f;
	__IKHipsInterpSpeed = 17.0f;
	__IKTraceDistance = 55.0f;
	__IKAdjustOffset = 5.0f;
}

F__IK_TraceInfo UInverseKinematicsComponent::IK_FootTrace(float _TraceDistance, FName _Socket)
{
	F__IK_TraceInfo TraceInfo;

	//! Set Linetraces startpoint and end point
	FVector SocketLocation = __Character->GetMesh()->GetSocketLocation(_Socket);
	FVector Line_Start = FVector(SocketLocation.X, SocketLocation.Y, __Character->GetActorLocation().Z);
	FVector Line_End = FVector(SocketLocation.X, SocketLocation.Y, (__Character->GetActorLocation().Z - __IKCapsuleHalfHeight) - _TraceDistance);

	//! Process Line Trace
	FHitResult HitResult;
	TArray<AActor*> Ignore;
	Ignore.Add(GetOwner());

	EDrawDebugTrace::Type eDebug = EDrawDebugTrace::None;
	if (__Debug == true) eDebug = EDrawDebugTrace::ForOneFrame;

	bool bResult = UKismetSystemLibrary::LineTraceSingle(GetWorld(), Line_Start, Line_End,
		UEngineTypes::ConvertToTraceType(ECC_Visibility), true, Ignore, eDebug, HitResult, true);

	//! Set ImpactNormal and Offset from HitResult
	TraceInfo.pImpactLocation = HitResult.ImpactNormal;
	if (HitResult.IsValidBlockingHit() == true)
	{
		float fImpactLegth = (HitResult.ImpactPoint - HitResult.TraceEnd).Size();
		TraceInfo.fOffset = __IKAdjustOffset + (fImpactLegth - _TraceDistance);
	}
	else	
		TraceInfo.fOffset = 0.0f;	

	return TraceInfo;
}

void UInverseKinematicsComponent::Set_IKSocketName(FString _SocName_LeftFoot, FString _SocName_RightFoot)
{
	__IKSocketName_LeftFoot = FName(*_SocName_LeftFoot);
	__IKSocketName_RightFoot = FName(*_SocName_RightFoot);
}

void UInverseKinematicsComponent::IK_ResetVars()
{
	//! All reset the Animvalues
	IK_Update_Offset(__DeltaTime, 0.0f, &__IKAnimValuse.m_fEffectorLocation_Right, __IKFeetInterpSpeed);
	IK_Update_Offset(__DeltaTime, 0.0f, &__IKAnimValuse.m_fEffectorLocation_Left, __IKFeetInterpSpeed);

	IK_Update_Rotation(__DeltaTime, FRotator::ZeroRotator, &__IKAnimValuse.m_pFootRotation_Right, __IKFeetInterpSpeed);
	IK_Update_Rotation(__DeltaTime, FRotator::ZeroRotator, &__IKAnimValuse.m_pFootRotation_Left, __IKFeetInterpSpeed);

	IK_Update_Offset(__DeltaTime, 0.0f, &__IKAnimValuse.m_fHipOffset, __IKHipsInterpSpeed);
	IK_Update_CapsuleHalfHeight(__DeltaTime, 0.0f, true);
}

void UInverseKinematicsComponent::SetIKActive(bool _Active)
{
	__Active = _Active;
}

void UInverseKinematicsComponent::SetIKDebug(bool _Active)
{
	__Debug = _Active;
}

void UInverseKinematicsComponent::IK_Update(float _DeltaTime)
{
	__DeltaTime = _DeltaTime;

	//! Get Line Trace Info of ground from foot
	F__IK_TraceInfo Trace_Left = IK_FootTrace(__IKTraceDistance, __IKSocketName_LeftFoot);
	F__IK_TraceInfo Trace_Right = IK_FootTrace(__IKTraceDistance, __IKSocketName_RightFoot);

	if (isMoving())
	{
		IK_Update_Rotation(_DeltaTime, FRotator::ZeroRotator, &__IKAnimValuse.m_pFootRotation_Right, __IKFeetInterpSpeed);
		IK_Update_Rotation(_DeltaTime, FRotator::ZeroRotator, &__IKAnimValuse.m_pFootRotation_Left, __IKFeetInterpSpeed);
	}
	else
	{
		//! Update foot rotation from Impact normal
		IK_Update_Rotation(_DeltaTime, NormalToRotator(Trace_Left.pImpactLocation), &__IKAnimValuse.m_pFootRotation_Left, __IKFeetInterpSpeed);
		IK_Update_Rotation(_DeltaTime, NormalToRotator(Trace_Right.pImpactLocation), &__IKAnimValuse.m_pFootRotation_Right, __IKFeetInterpSpeed);
	}


	//! Update Hip Offset(Z)
	//! Get Hip(Pelvis)Offset from foot offset and set CapsuleComponent height
	float HipsOffset = UKismetMathLibrary::Min(Trace_Left.fOffset, Trace_Right.fOffset);
	if (HipsOffset < 0.0f == false) HipsOffset = 0.0f;
	IK_Update_Offset(_DeltaTime, HipsOffset, &__IKAnimValuse.m_fHipOffset, __IKHipsInterpSpeed);
	IK_Update_CapsuleHalfHeight(_DeltaTime, HipsOffset, false);

	//! Update effector locations of foot
	IK_Update_Offset(_DeltaTime, Trace_Left.fOffset - HipsOffset, &__IKAnimValuse.m_fEffectorLocation_Left, __IKFeetInterpSpeed);
	IK_Update_Offset(_DeltaTime, -1 * (Trace_Right.fOffset - HipsOffset), &__IKAnimValuse.m_fEffectorLocation_Right, __IKFeetInterpSpeed);
}

void UInverseKinematicsComponent::IK_Debug()
{
#if ENABLE_DRAW_DEBUG
	//! Debug AnimValues at Printstring
	if (__Debug == true)
	{
		UKismetSystemLibrary::PrintString(GetWorld(), "Foot_L Rotation : " + __IKAnimValuse.m_pFootRotation_Left.ToString(), true, false, FLinearColor::Red, 0.0f);
		UKismetSystemLibrary::PrintString(GetWorld(), "Foot_R Rotation : " + __IKAnimValuse.m_pFootRotation_Right.ToString(), true, false, FLinearColor::Red, 0.0f);
		UKismetSystemLibrary::PrintString(GetWorld(), "Foot_L EffectorLocation(Z) : " + FString::SanitizeFloat(__IKAnimValuse.m_fEffectorLocation_Left), true, false, FLinearColor::Red, 0.0f);
		UKismetSystemLibrary::PrintString(GetWorld(), "Foot_R EffectorLocation(Z) : " + FString::SanitizeFloat(__IKAnimValuse.m_fEffectorLocation_Right), true, false, FLinearColor::Red, 0.0f);
		UKismetSystemLibrary::PrintString(GetWorld(), "HipOffset(Z) : " + FString::SanitizeFloat(__IKAnimValuse.m_fHipOffset), true, false, FLinearColor::Red, 0.0f);
	}

	//! Debug the show Characters capsule collider
	if (__Character != nullptr)
		if (__Character->GetCapsuleComponent()->bHiddenInGame == __Debug)
			__Character->GetCapsuleComponent()->bHiddenInGame = !__Debug;
#endif	
}

void UInverseKinematicsComponent::IK_Update_Offset(float _DeltaTime, float _TargetValue, float* _EffectorValue, float _InterpSpeed)
{
	//! Set foot Effectlocation value with FInterpTo
	float InterpValue = UKismetMathLibrary::FInterpTo(*_EffectorValue, _TargetValue, _DeltaTime, _InterpSpeed);
	*_EffectorValue = InterpValue;
}

void UInverseKinematicsComponent::IK_Update_Rotation(float _DeltaTime, FRotator _TargetValue, FRotator* _FootRotatorValue, float _InterpSpeed)
{
	//! Set Foot Rotation value with FInterpTo
	FRotator InterpRotator = UKismetMathLibrary::RInterpTo(*_FootRotatorValue, _TargetValue, _DeltaTime, _InterpSpeed);
	*_FootRotatorValue = InterpRotator;
}

void UInverseKinematicsComponent::IK_Update_CapsuleHalfHeight(float _DeltaTime, float _HipsShifts, bool _ResetDefault)
{
	UCapsuleComponent* CapsuleComponentAddress = __Character->GetCapsuleComponent();
	if (CapsuleComponentAddress == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("IK : Capsule is NULL"));
		return;
	}

	//! Get Half Height of capsule component
	float fCapsuleHalf = 0.0f;
	if (_ResetDefault)	
		fCapsuleHalf = __IKCapsuleHalfHeight;
	
	else
	{
		float fHalfAbsSize = UKismetMathLibrary::Abs(_HipsShifts) * 0.5f;
		fCapsuleHalf = __IKCapsuleHalfHeight - fHalfAbsSize;
	}

	//! Set capsule component height with FInterpTo 
	float fScaledCapsuleHalfHeight = CapsuleComponentAddress->GetScaledCapsuleHalfHeight();
	float fInterpValue = UKismetMathLibrary::FInterpTo(fScaledCapsuleHalfHeight, fCapsuleHalf, _DeltaTime, __IKHipsInterpSpeed);

	CapsuleComponentAddress->SetCapsuleHalfHeight(fInterpValue, true);
}

FRotator UInverseKinematicsComponent::NormalToRotator(FVector _Vector)
{
	float fAtan2_1 = UKismetMathLibrary::DegAtan2(_Vector.Y, _Vector.Z);
	float fAtan2_2 = UKismetMathLibrary::DegAtan2(_Vector.X, _Vector.Z);
	fAtan2_2 *= -1.0f;
	FRotator pResult = FRotator(fAtan2_2, 0.0f, fAtan2_1);

	return pResult;
}

inline bool UInverseKinematicsComponent::isMoving()
{
	return __Character->GetVelocity().Size() > 0.01f;
}

// Called when the game starts
void UInverseKinematicsComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	__DeltaTime = 0.0f;

	__Character = Cast<ASceneUnit>(GetOwner());
	if (__Character == nullptr) return;

	__IKCapsuleHalfHeight = __Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();

	SetIKActive(true);
}

void UInverseKinematicsComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	__Character = nullptr;
}


// Called every frame
void UInverseKinematicsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
	if (__Character == nullptr) return;
	if (__Active == false) return;

	IK_Update(DeltaTime);
	IK_Debug();
}

