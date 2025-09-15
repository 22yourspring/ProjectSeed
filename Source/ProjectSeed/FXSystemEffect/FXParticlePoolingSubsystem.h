// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "../SystemData/ClassDetailInformation.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FXSystemEffect.h"
#include "FXParticlePoolingSubsystem.generated.h"

UCLASS()
class PROJECTSEED_API UFXParticlePoolingSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static UFXParticlePoolingSubsystem* GetInstance(UObject* _WorldContext);
	virtual void Initialize(FSubsystemCollectionBase& _Collection) override;

public:
	UClass* GetEffectClassForType(const EFXSystemType _SkillType);
	AFXSystemEffect* PlayFXSystemEffect(const EFXSystemEffectList _SkillEffect, const FHitResult& _HitResult);
	AFXSystemEffect* PlayFXSystemEffect(const EFXSystemEffectList _SkillEffect, const FVector _Location, const FRotator _SlopeRotation, const FRotator _YawRotation);
	AFXSystemEffect* PlayFXSystemEffect(const EFXSystemEffectList _SkillEffect, const TPair<FVector, FRotator> _SurfaceInform, const FRotator _YawRotation);
	AFXSystemEffect* PlayFXSystemProjectile(const EFXSystemEffectList _SkillEffect, const std::tuple<FVector, FRotator, bool> _ProjectileMovementHelpersResult, const FRotator _Rotation, class ASceneUnit* _Owner);

	void ResetProjectileLocationSetting(AFXSystemEffect* _Effect, EFXSystemEffectList _SkillEffect, FRotator _Direction);
	void ReActiveEffect(AFXSystemEffect* _Effect, EFXSystemEffectList _SkillEffect, FVector _Location, FRotator _Direction, FRotator _Rotation, class ASceneUnit* _ProjectileOwner = nullptr);

private:
	TMap<EFXSystemEffectList, TArray<AFXSystemEffect*>> __EffectPool;
	TMap<EFXSystemEffectList, TArray<AFXSystemEffect*>> __ProjectilePool;
};
