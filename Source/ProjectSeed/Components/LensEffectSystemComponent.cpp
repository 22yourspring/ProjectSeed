// Fill out your copyright notice in the Description page of Project Settings.


#include "LensEffectSystemComponent.h"

// Sets default values for this component's properties
ULensEffectSystemComponent::ULensEffectSystemComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// Optionally set a default class here if desired
	{
		/*
		static ConstructorHelpers::FClassFinder<UPerlinNoiseShakeSystemPattern> PerlinNoiseShakePatternClass(TEXT(""));
		if (PerlinNoiseShakePatternClass.Succeeded())
		{
			__PerlinNoiseShakeSystemPatternClass = PerlinNoiseShakePatternClass.Class;
		}
		*/
	}
}


void ULensEffectSystemComponent::TriggerLensEngineSystem(ELensEffectSystemPattern _Pattern)
{
	switch (_Pattern)
	{
	case ELensEffectSystemPattern::PerlinNoisePattern:
		PerlinNoiseShakePattern();
		break;
	case ELensEffectSystemPattern::HitDamagePattern:
		HitDamageShakePattern();
		break;
	case ELensEffectSystemPattern::SinePulsePattern:
		SinePulseShakePattern();
		break;
	}
}

void ULensEffectSystemComponent::PerlinNoiseShakePattern()
{
	// Optionally set a default class here if desired
	if (APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), NULL))
		CameraManager->StartCameraShake(UPerlinNoiseShakeSystemPattern::StaticClass());
}

void ULensEffectSystemComponent::HitDamageShakePattern()
{
	if (APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), NULL))
		CameraManager->StartCameraShake(UHitDamageShakeSystemPattern::StaticClass());
}

void ULensEffectSystemComponent::SinePulseShakePattern()
{
	if (APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), NULL))
		CameraManager->StartCameraShake(USinePulseShakeSystemPattern::StaticClass());
}

// Called when the game starts
void ULensEffectSystemComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void ULensEffectSystemComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

