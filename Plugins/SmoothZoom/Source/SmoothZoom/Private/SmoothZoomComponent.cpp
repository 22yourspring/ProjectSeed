// Fill out your copyright notice in the Description page of Project Settings.

#include "SmoothZoomComponent.h"
#include "GameFramework/SpringArmComponent.h"


DEFINE_LOG_CATEGORY(ZoomLog);

// Sets default values for this component's properties
USmoothZoomComponent::USmoothZoomComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// SmoothZoom Defaults -- Change inside of your BP where the actor component is located
	__MinTargetLength = 150.0f;
	__MaxTargetLength = 1500.0f;
	__ZoomUnits = 125.0f;
	__ZoomSmoothness = 9.0f;
	__bDebug = false;
	__CurrentVersion = 2.00f;
}


// Called when the game starts
void USmoothZoomComponent::BeginPlay() { Super::BeginPlay(); }


// Called every frame
void USmoothZoomComponent::TickComponent(float _DeltaTime, ELevelTick _TickType, FActorComponentTickFunction* _ThisTickFunction)
{
	Super::TickComponent(_DeltaTime, _TickType, _ThisTickFunction);

	if (!ensure(__SpringArm)) { return; };

	// Only call when need to, saves MS's 
	if (!FMath::IsNearlyEqual(__SpringArm->TargetArmLength, __DesiredArmLength, 0.5f)) {
		__SpringArm->TargetArmLength = FMath::FInterpTo(__SpringArm->TargetArmLength, __DesiredArmLength, _DeltaTime, __ZoomSmoothness);
	}
}

void USmoothZoomComponent::SetSpringArmComponent(USpringArmComponent* _AssignedSpringArm)
{
	__DesiredArmLength = _AssignedSpringArm->TargetArmLength;
	__SpringArm = _AssignedSpringArm;
}

void USmoothZoomComponent::SmoothCameraZoom(bool _bZoomOut)
{
	__DesiredArmLength = _bZoomOut ? __SpringArm->TargetArmLength + __ZoomUnits
		: __SpringArm->TargetArmLength + (__ZoomUnits * -1);
	if (__DesiredArmLength > __MaxTargetLength || __DesiredArmLength < __MinTargetLength) {
		__DesiredArmLength = FMath::Min<float>(FMath::Max<float>(__DesiredArmLength, __MinTargetLength), __MaxTargetLength);
	}

	if (__bDebug) { SmoothZoomLog(); }
}

void USmoothZoomComponent::SmoothZoomLog()
{
	UE_LOG(ZoomLog, Log, TEXT("ArmLength: %f, Min: %f Max: %f, ZUnits: %f, Smoothness: %f"),
		__DesiredArmLength, __MinTargetLength, __MaxTargetLength, __ZoomUnits, __ZoomSmoothness)
}

