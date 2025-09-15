// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemParticleProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "FXParticlePoolingSubsystem.h"
#include "FXSystemEffectContainerSubsystem.h"

AFXSystemParticleProjectile::AFXSystemParticleProjectile()
{
	__ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));

	__ProjectileMovementComponent->SetUpdatedComponent(Super::__SceneComponent);

	__ProjectileMovementComponent->ProjectileGravityScale = 0.f;
	__ProjectileMovementComponent->InitialSpeed = 10000.f;
	__ProjectileMovementComponent->bSweepCollision = true;
}

void AFXSystemParticleProjectile::LoadParticle(EFXSystemEffectList _SkillType)
{
	Super::__SkillType = _SkillType;

	FString Path = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXProjectileSystemPath(_SkillType);

	Super::__ParticleSystem = Cast<UParticleSystem>(StaticLoadObject(UParticleSystem::StaticClass(), nullptr, *Path));

	if (Super::__ParticleSystem)
	{
		Super::__ParticleSystemComponent->SetTemplate(Super::__ParticleSystem);
		Super::__ParticleSystemComponent->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);

		Super::__ParticleSystemComponent->RegisterComponent();
	}
}

void AFXSystemParticleProjectile::SetVelocity(FVector&& _Velocity)
{
	__ProjectileMovementComponent->Velocity = _Velocity;
}

void AFXSystemParticleProjectile::OnProjectileStop(const FHitResult& result)
{
	DeactivateEffect();
}

void AFXSystemParticleProjectile::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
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

void AFXSystemParticleProjectile::OnComponentHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor && (OtherActor != this) && OtherComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("Projectile hit: %s"), *OtherActor->GetName());

		EFXSystemEffectList HitEffect = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXEffectSystemCombine(Super::__SkillType);
		UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(HitEffect, Hit);
	}
}

void AFXSystemParticleProjectile::BeginPlay()
{
	Super::BeginPlay();

	__ProjectileMovementComponent->OnProjectileStop.AddDynamic(this, &AFXSystemParticleProjectile::OnProjectileStop);
	__CapsuleComponent->OnComponentBeginOverlap.AddDynamic(this, &AFXSystemParticleProjectile::OnOverlapBegin);
	__CapsuleComponent->OnComponentHit.AddDynamic(this, &AFXSystemParticleProjectile::OnComponentHit);
}

void AFXSystemParticleProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Super::AdjustSlope(DeltaTime);
	Super::ProjectileCollision();
}
