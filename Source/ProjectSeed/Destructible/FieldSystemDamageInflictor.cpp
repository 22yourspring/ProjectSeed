// Fill out your copyright notice in the Description page of Project Settings.


#include "FieldSystemDamageInflictor.h"
#include "Field/FieldSystemObjects.h"
#include "Field/FieldSystemComponent.h"

AFieldSystemDamageInflictor::AFieldSystemDamageInflictor()
{
	PrimaryActorTick.bCanEverTick = false;

	__SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	__SphereCollision->SetSphereRadius(100.0f);
	__SphereCollision->SetCollisionProfileName(TEXT("SceneSkillRangeProfile"));
	__SphereCollision->SetupAttachment(RootComponent);

	__RadialFallOff = CreateDefaultSubobject<URadialFalloff>(TEXT("RadialFallOff"));
	__RadialVector = CreateDefaultSubobject<URadialVector>(TEXT("RadialVector"));
	__CullingField = CreateDefaultSubobject<UCullingField>(TEXT("CullingField"));
}

void AFieldSystemDamageInflictor::BreakDamageableMesh(FVector _BreakLocation, float _BreakRadius)
{
	SetActorLocation(_BreakLocation);
	__SphereCollision->SetSphereRadius(_BreakRadius);

	auto RadialFalloffResult = __RadialFallOff->SetRadialFalloff(50000000.f, 0.f, 1.f, 0.f, __SphereCollision->GetScaledSphereRadius(), GetActorLocation(), EFieldFalloffType::Field_FallOff_None);
	Super::GetFieldSystemComponent()->ApplyPhysicsField(true, EFieldPhysicsType::Field_ExternalClusterStrain, nullptr, RadialFalloffResult);

	auto RadialVectorResult = __RadialVector->SetRadialVector(1000.f, GetActorLocation());

	auto CullingFieldResult = __CullingField->SetCullingField(RadialFalloffResult, RadialVectorResult, EFieldCullingOperationType::Field_Culling_Outside);
	Super::GetFieldSystemComponent()->ApplyPhysicsField(true, EFieldPhysicsType::Field_ExternalClusterStrain, nullptr, CullingFieldResult);
}

void AFieldSystemDamageInflictor::BeginPlay()
{
	Super::BeginPlay();

	// 타이머 딜리게이트 설정
	FTimerDelegate TimerDelegate;
	TimerDelegate.BindLambda([this]()
		{
			Destroy();
		});

	// 타이머 설정
	GetWorld()->GetTimerManager().SetTimer(__TimerHandle, TimerDelegate, 5.f, false);
}
