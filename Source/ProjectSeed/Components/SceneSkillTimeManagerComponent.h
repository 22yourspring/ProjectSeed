// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/ActorComponent.h"
#include "../SystemData/ClassDetailInformation.h"
#include "../Unit/SceneUnitState/SystemCCEffect.h"

#include "SceneSkillTimeManagerComponent.generated.h"


UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTSEED_API USceneSkillTimeManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	USceneSkillTimeManagerComponent();

	friend class USceneEnabledSkillSequenceComponent;

private:
	class USceneEnabledSkillSequenceComponent* __SceneEnabledSkillSequenceComponent = nullptr;

private:
	// Skill CoolTime
	UPROPERTY()
	TArray<float>	__SceneSkillElapsedTime;
	UPROPERTY()
	TArray<float>	__SceneSkillLimitTime;

	// SKill Maintain
	UPROPERTY()
	TArray<float>	__SceneSkillElapsedMaintain;
	UPROPERTY()
	TArray<float>	__SceneSkillMaintainLimit;
	TArray<bool>	__SceneSkillMaintainFinishePlayedAnimation;

	UPROPERTY()
	TArray<float>	__SceneCCDebuffElapsedMaintain;

private:
	void BladeMasterInitialize();
	void KungfuFighterInitialize();
	void PostInitialization();

public:
	void UpdateSkillSequenceTimer(const float _DeltaTime);

public:
	FORCEINLINE void ActiveSkillSequenceTimer(const uint8 _Index) { __SceneSkillElapsedTime[_Index] = __SceneSkillLimitTime[_Index]; }
	FORCEINLINE void ActiveSkillMaintainTimer(const uint8 _Index) { __SceneSkillElapsedMaintain[_Index] = __SceneSkillMaintainLimit[_Index]; }

public:
	// Skill Cool Time
	FORCEINLINE TArray<float>& GetSceneSkillElapsedTime() { return __SceneSkillElapsedTime; }
	FORCEINLINE float IsSceneSkillElapsedTime(const int32 _Index) const { return __SceneSkillElapsedTime[_Index]; }
	FORCEINLINE float& SetSceneSkillElapsedTime(const int32 _Index, const float _Value) { return __SceneSkillElapsedTime[_Index] = _Value; }

	FORCEINLINE TArray<float>& GetSceneSkillLimitTime() { return __SceneSkillLimitTime; }
	FORCEINLINE float IsSceneSkillLimitTime(const int32 _Index) const { return __SceneSkillLimitTime[_Index]; }
	FORCEINLINE float& SetSceneSkillLimitTime(const int32 _Index) { return __SceneSkillLimitTime[_Index]; }

	// Skill Maintain
	FORCEINLINE TArray<float>& GetSceneSkillElapsedMaintain() { return __SceneSkillElapsedMaintain; }
	FORCEINLINE float& GetSceneSkillElapsedMaintainReference(const int32 _Index) { return __SceneSkillElapsedMaintain[_Index]; }
	FORCEINLINE float IsSceneSkillElapsedMaintain(const int32 _Index) const { return __SceneSkillElapsedMaintain[_Index]; }
	FORCEINLINE bool IsSceneSkillMaintaining(const int32 _Index) const { return __SceneSkillElapsedMaintain[_Index] > 0.f; }

	float& SetSceneSkillElapsedMaintainReference(const int32 _Index, const float _Value = 0.f);	// Default Init

	FORCEINLINE TArray<float>& GetSceneSkillMaintainLimit() { return __SceneSkillMaintainLimit; }
	FORCEINLINE float GetSceneSkillMaintainLimitElements(const int32 _Index) const { return __SceneSkillMaintainLimit[_Index]; }
	FORCEINLINE float& SetSceneSkillMaintainLimit(const int32 _Index, const float _Value) { return __SceneSkillMaintainLimit[_Index] = _Value; }

public:

	FORCEINLINE bool IsSceneSkillMaintainFinishedPlayingAnimation(const int32 _Index) const { return __SceneSkillMaintainFinishePlayedAnimation[_Index]; }
	FORCEINLINE bool& SceneSkillMaintainFinishedPlayingAnimationReference(const int32 _Index) { return __SceneSkillMaintainFinishePlayedAnimation[_Index]; }

	FORCEINLINE float& SetSceneCCDebuffElapsedMaintainTimeReference(const int32 _Index, const float _Value) { return __SceneCCDebuffElapsedMaintain[_Index] = _Value; }


public:
	// «‡¿ß Ex) Animation
	void SetTodoActionEnabledSkillTimer(const uint8 _Index) const;
	void SetTodoActionElapsedSkillTimer(const uint8 _Index, float& _ReferenceTime) const;
	void SetTodoMaintainElapsedSkillTimer(const uint8 _Index) const;

	// Switch State, Other CharacterState Debuff Maintain Assignment
	void SetTodoCrowdControlDebuffElapsedMaintainSkillTimer(const uint8 _Index);

public:
	void SetCharacterStateAndCCElapsedTime(ESceneUnitState _State, float _CCDebuffTime = 0.f);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


};
