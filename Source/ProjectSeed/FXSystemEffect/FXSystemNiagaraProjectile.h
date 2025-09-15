// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "FXSystemNiagaraEffect.h"
#include "FXSystemNiagaraProjectile.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API AFXSystemNiagaraProjectile : public AFXSystemNiagaraEffect
{
	GENERATED_BODY()

public:
	AFXSystemNiagaraProjectile();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile", meta = (AllowPrivateAccess = true))
	class UProjectileMovementComponent* __ProjectileMovementComponent;

public:
	virtual void LoadParticle(EFXSystemEffectList _SkillType) override;
	virtual void SetVelocity(FVector&& _Velocity) override;

public:
	UProjectileMovementComponent* GetProjectileMovementComponent() { return __ProjectileMovementComponent; }

public:
	UFUNCTION()
	void OnProjectileStop(const FHitResult& result);

	UFUNCTION()
	void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnComponentHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};