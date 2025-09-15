// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemNiagaraProjectile.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "FXParticlePoolingSubsystem.h"
#include "FXSystemEffectContainerSubsystem.h"

AFXSystemNiagaraProjectile::AFXSystemNiagaraProjectile()
{
	__ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));

	__ProjectileMovementComponent->SetUpdatedComponent(Super::__SceneComponent);

	__ProjectileMovementComponent->ProjectileGravityScale = 0.f;
	__ProjectileMovementComponent->InitialSpeed = 10000.f;
	__ProjectileMovementComponent->bSweepCollision = true;
}

void AFXSystemNiagaraProjectile::LoadParticle(EFXSystemEffectList _SkillType)
{
	Super::__SkillType = _SkillType;

	FString Path = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXProjectileSystemPath(_SkillType);

	Super::__NiagaraSystem = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *Path));

	if (Super::__NiagaraSystem)
	{
		Super::__NiagaraComponent->SetAsset(__NiagaraSystem);
		Super::__NiagaraComponent->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);

		Super::__NiagaraComponent->RegisterComponent();
	}
}

void AFXSystemNiagaraProjectile::SetVelocity(FVector&& _Velocity)
{
	__ProjectileMovementComponent->Velocity = _Velocity;
}

void AFXSystemNiagaraProjectile::OnProjectileStop(const FHitResult& result)
{
	DeactivateEffect();
}

void AFXSystemNiagaraProjectile::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && (OtherActor != this) && OtherComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("Projectile overlap: %s"), *OtherActor->GetName());

		if (FXSystemEffectPhysicsCollisionHelpers::IsLandscape(OtherActor) == false)
		{
			EFXSystemEffectList HitEffect = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXEffectSystemCombine(Super::__SkillType);
			UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(HitEffect, SweepResult);
		}

		if (__ProjectileMovementComponent->Velocity.Z <= 0)
			__SlopeActive = true;
	}
}

void AFXSystemNiagaraProjectile::OnComponentHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor && (OtherActor != this) && OtherComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("Projectile hit: %s"), *OtherActor->GetName());

		EFXSystemEffectList HitEffect = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXEffectSystemCombine(Super::__SkillType);
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(HitEffect, Hit);
	}
}

void AFXSystemNiagaraProjectile::BeginPlay()
{
	Super::BeginPlay();

	__ProjectileMovementComponent->OnProjectileStop.AddDynamic(this, &AFXSystemNiagaraProjectile::OnProjectileStop);
	__CapsuleComponent->OnComponentBeginOverlap.AddDynamic(this, &AFXSystemNiagaraProjectile::OnOverlapBegin);
	__CapsuleComponent->OnComponentHit.AddDynamic(this, &AFXSystemNiagaraProjectile::OnComponentHit);
}

void AFXSystemNiagaraProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Super::AdjustSlope(DeltaTime);
	Super::ProjectileCollision();
}

