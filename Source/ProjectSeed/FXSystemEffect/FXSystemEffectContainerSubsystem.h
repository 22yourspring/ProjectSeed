// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FXSystemEffect.h"
#include "FXSystemEffectContainerSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UFXSystemEffectContainerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static UFXSystemEffectContainerSubsystem* GetInstance(UObject* _WorldContext);
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	void InitializeEffects();
	void InitializeProjectile();
	void InitializeEffectCombine();
	void InitializeDataTableCombine();
	void InitializeSounds();

	void ShaderCompile();

	void RegisterEffect(EFXSystemEffectList _SkillType, EFXSystemType _FXSystemType, const FString& _Path);
	void RegisterProjectile(EFXSystemEffectList _SkillType, EFXSystemType _FXSystemType, const FString& _Path);
	void RegisterEffectCombine(EFXSystemEffectList _ProjectileEffect, EFXSystemEffectList _HitEffect);
	void RegisterDataTableCombine(EFXSystemEffectList _ProjectileEffect, uint32 _EffectEnum);
	void RegisterSound(EFXSystemEffectList _SkillType, const FString& _Path);

public:
	EFXSystemType GetFXEffectSystemType(EFXSystemEffectList _SkillType);
	EFXSystemEffectList GetFXEffectSystemCombine(EFXSystemEffectList _SkillType);
	uint32 GetFXEffectDataTableCombine(EFXSystemEffectList _SkillType);

	const FString GetFXEffectSystemPath(EFXSystemEffectList _SkillType) const;
	const FString GetFXProjectileSystemPath(EFXSystemEffectList _SkillType) const;
	const FString GetFXSoundSystemPath(EFXSystemEffectList _SkillType) const;

public:
	UPROPERTY()
	TMap<EFXSystemEffectList, EFXSystemType>		__FXSystemTypeContainer;

	UPROPERTY()
	TMap<EFXSystemEffectList, EFXSystemEffectList>	__FXSystemEffectCombine;

	UPROPERTY()
	TMap<EFXSystemEffectList, uint32>				__FXSystemDataTableCombine;

	UPROPERTY()
	TMap<EFXSystemEffectList, FString>				__FXEffectSystemPath;

	UPROPERTY()
	TMap<EFXSystemEffectList, FString>				__FXProjectileSystemPath;

	UPROPERTY()
	TMap<EFXSystemEffectList, FString>				__FXSoundSystemPath;
};