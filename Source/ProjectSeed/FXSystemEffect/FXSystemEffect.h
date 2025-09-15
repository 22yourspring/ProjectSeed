// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "../SystemData/ClassDetailInformation.h"
#include "GameFramework/Actor.h"
#include "FXSystemEffect.generated.h"

UENUM()
enum class EFXSystemType : uint8
{
	NONE,
	FXParticleSystem,
	FXNiagaraSystem,
};

UCLASS(Abstract)
class PROJECTSEED_API AFXSystemEffect : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFXSystemEffect();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	USceneComponent*			__SceneComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision", meta = (AllowPrivateAccess = true))
	class UCapsuleComponent*	__CapsuleComponent;

public:
	bool				__IsEffectActive = false;
	bool				__IsSlope = false;
	bool				__SlopeActive = false;
	FTimerHandle		__DeActiveHandle;

	EFXSystemEffectList	__SkillType;

private:
	class ASceneUnit*	__Owner;

public:
	// Pure virtual functions for derived classes to implement
	virtual void ActivateEffect(class ASceneUnit* _Owner, FRotator _Rotation = FRotator::ZeroRotator);
	virtual void DeactivateEffect();
	virtual bool IsEffectActive() const PURE_VIRTUAL(AFXSystemEffect::IsEffectActive, return false; );
	virtual void LoadParticle(EFXSystemEffectList _SkillType) PURE_VIRTUAL(AFXSystemEffect::LoadParticle);
	virtual void LoadSound(EFXSystemEffectList _SkillType) const PURE_VIRTUAL(AFXSystemEffect::LoadSound);

	virtual void SetVelocity(FVector&& _Velocity) {};

	FORCEINLINE void SetSlope(bool _Slope) { __IsSlope = _Slope; }

	void DeactiveTimer();
	void AdjustSlope(float _DeltaTime);
	void ProjectileCollision();

	static void FXSystemEffectPlayAdjustPitch(EFXSystemEffectList _EffectList, FVector _Direction, FVector _Offset, class ASceneUnit* _StandardLocation);

public:
	FORCEINLINE class ASceneUnit* GetFXSystemOwner() const { return __Owner; }

protected:
	virtual void OnEffectFinished() PURE_VIRTUAL(AFXSystemEffect::OnEffectFinished, );

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

class PROJECTSEED_API FXSystemEffectPhysicsCollisionHelpers
{
	FXSystemEffectPhysicsCollisionHelpers() = delete;
	FXSystemEffectPhysicsCollisionHelpers(const FXSystemEffectPhysicsCollisionHelpers& _Other) = delete;
	FXSystemEffectPhysicsCollisionHelpers(FXSystemEffectPhysicsCollisionHelpers&& _Other) = delete;
	~FXSystemEffectPhysicsCollisionHelpers() = default;

public:
	static bool IsLandscape(AActor* _OverlapedObject);
};