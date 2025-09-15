// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Engine/GameInstance.h"
#include "../SystemData/ClassDetailInformation.h"
#include "../SystemData/SystemHelpers.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AssistDataBridgeSubsystem.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FSceneStatusData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FString			__UnitName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	EClassInform	__UnitClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32			__Level;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32			__DamageDealt;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32			__DamageMitigation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32			__CurrentHP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32			__MaximumHP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32			__CurrentMP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	int32			__MaximumMP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float			__MeleeDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float			__RangeSkillDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float			__SkillCancelDelay;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float			__TraceDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float			__AggroDistance;
};

USTRUCT(BlueprintType)
struct FSkillData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FString							__SkillName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	EFXSystemEffectList				__EffectType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float							__Damage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FVector2D						__Distance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	ESceneCollisionSweepByChannel	__SweepChannel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	ESceneCollisionShape			__SweepShape;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	float							__SweepRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FVector2D						__ConeAngle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FVector2D						__SceneSkillLimitAndMaintainLimit;
};

USTRUCT(BlueprintType)
struct FSceneSkillData : public FTableRowBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	TArray<FSkillData>		__SceneSkillData;
};

UCLASS()
class PROJECTSEED_API UAssistDataBridgeSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
protected:
	UAssistDataBridgeSubsystem();

public:
	static UAssistDataBridgeSubsystem* GetInstance(UObject* _WorldContext);
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

public:
	const FSceneStatusData*	GetCharacterStatusDataTable(const int32 _Level) const;
	const FSceneStatusData*	GetCreatureStatusDataTable(const FString _CreatureName) const;

public:
	FSceneSkillData*	GetSkillData(const EClassInform _ClassInform) const;
	
private:
	UPROPERTY()
	class UDataTable* __CharacterStatusDataTable;

	UPROPERTY()
	class UDataTable* __CreatureStatusDataTable;

	UPROPERTY()
	class UDataTable* __SkillDataTable;

};
