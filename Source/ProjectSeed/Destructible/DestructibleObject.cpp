// Fill out your copyright notice in the Description page of Project Settings.


#include "DestructibleObject.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Chaos/ChaosGameplayEventDispatcher.h"

ADestructibleObject::ADestructibleObject()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	__GeometryCollectionComponent = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollectionComponent"));

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	__GeometryCollectionComponent->SetupAttachment(RootComponent);

	__GeometryCollectionAsset = LoadObject<UGeometryCollection>(nullptr, TEXT("/Script/GeometryCollectionEngine.GeometryCollection'/Game/Destructible/GC_SM_IceDestructible.GC_SM_IceDestructible'"));

	if (__GeometryCollectionAsset)
		__GeometryCollectionComponent->SetRestCollection(__GeometryCollectionAsset);

	if (__GeometryCollectionComponent)
		__GeometryCollectionComponent->OnChaosBreakEvent.AddDynamic(this, &ADestructibleObject::OnChaosBreak);
}

void ADestructibleObject::ApplyDamage(FVector _ImpactLocation, float _DamageAmount)
{
	ApplyImpact(_ImpactLocation, _DamageAmount);
}

void ADestructibleObject::ApplyImpact(FVector _ImpactLocation, float _DamageAmount)
{
	__GeometryCollectionComponent->AddRadialImpulse(_ImpactLocation, 10000.f, 100000.f, ERadialImpulseFalloff::RIF_Constant, true);
}

void ADestructibleObject::OnChaosBreak(const FChaosBreakEvent& BreakEvent)
{
	if (!__GeometryCollectionComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("GeometryCollectionComponent is null in OnChaosBreak!"));
		return;
	}

	// ChaosBreakEvent의 내용 확인
	UE_LOG(LogTemp, Error, TEXT("Chaos Break Event - Location: %s, Mass: %f"),
		*BreakEvent.Location.ToString(), BreakEvent.Mass);
}

// Called when the game starts or when spawned
void ADestructibleObject::BeginPlay()
{
	Super::BeginPlay();

	__GeometryCollectionComponent->SetCollisionProfileName(TEXT("BlockAll"));
	__GeometryCollectionComponent->SetSimulatePhysics(true);

	// Destroy Timer
	{
		FTimerDelegate TimerDelegate;
		TimerDelegate.BindLambda([this]()
			{
				Destroy();
			});
		GetWorld()->GetTimerManager().SetTimer(__TimerHandle, TimerDelegate, 5.f, false);
	}
}

// Called every frame
void ADestructibleObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

