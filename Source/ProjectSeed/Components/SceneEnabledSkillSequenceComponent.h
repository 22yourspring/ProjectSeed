// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/ActorComponent.h"
#include "../SystemData/ClassDetailInformation.h"
#include "SceneEnabledSkillSequenceComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECTSEED_API USceneEnabledSkillSequenceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	USceneEnabledSkillSequenceComponent();

	friend class USceneSkillTimeManagerComponent;

private:
	class USceneSkillTimeManagerComponent* __SceneSkillTimeManagerComponent = nullptr;

private:
	// public
	UPROPERTY()
	TArray<bool>	__SkillDisable;

	UPROPERTY()
	TArray<bool>	__SkillTimeUsedEnabled;

	UPROPERTY()
	TArray<bool>	__SkillUsed;

	// private
	UPROPERTY()
	TMap<FString, EBladeMasterAnimationList>	__SkillAnimationKeyValueForBladeMaster;

	UPROPERTY()
	TMap<FString, EKungfuFighterAnimationList>	__SkillAnimationKeyValueForKungfuFighter;

private:
	EBladeMasterAnimationList	__RegisteredPlayingbladeMasterAnimationList;
	EKungfuFighterAnimationList	__RegisteredPlayingkungfuFighterAnimationList;

public:
	FORCEINLINE TArray<bool>& GetSkillDisable() { return __SkillDisable; }
	FORCEINLINE bool IsSkillDisable(const int32 _Idx) const { return __SkillDisable[_Idx]; }
	FORCEINLINE bool& SetSkillDisable(const int32 _Idx) { return __SkillDisable[_Idx]; }

	FORCEINLINE TArray<bool>& GetSkillTimeUsedEnabled() { return __SkillTimeUsedEnabled; }
	FORCEINLINE bool IsSkillTimeUsedEnabled(const int32 _Idx) const { return __SkillTimeUsedEnabled[_Idx]; }
	FORCEINLINE bool& SetSkillTimeUsedEnabled(const int32 _Idx) { return __SkillTimeUsedEnabled[_Idx]; }

	FORCEINLINE TArray<bool>& GetSkillUsed() { return __SkillUsed; }
	FORCEINLINE bool IsSkillUsed(const int32 _Idx) const { return __SkillUsed[_Idx]; }
	FORCEINLINE bool& SetSkillUsed(const int32 _Idx) { return __SkillUsed[_Idx]; }

	int32 GetActiveSkillSequence();
	void InitRegisteredAnimationInform();

	FORCEINLINE const EBladeMasterAnimationList GetRegisteredPlayingBladeMasterAnimation() const { return __RegisteredPlayingbladeMasterAnimationList; }
	FORCEINLINE void SetRegisteredPlayingBladeMasterAnimation(const EBladeMasterAnimationList _list) { __RegisteredPlayingbladeMasterAnimationList = _list; }

	FORCEINLINE const EKungfuFighterAnimationList GetRegisteredPlayingKungfuFighterAnimation() const { return __RegisteredPlayingkungfuFighterAnimationList; }
	FORCEINLINE void SetRegisteredPlayingKungfuFighterAnimation(const EKungfuFighterAnimationList _list) { __RegisteredPlayingkungfuFighterAnimationList = _list; }

public:
	void InterruptedMontageConfirm(EClassInform _ClassInform, const FString& _NextStartMontageName);

private:
	void PostInitialization();

public:
	void RegistSkillAnimatedKeyValue();
	void UpdateSkillAnimationDisable();
	void UpdateMovingSkillAnimationDisable();
	void UpdateMontageFinish(const FString& _string);

public:
	bool ConfirmTransitionNextAnimatedState(const FString& _NextEndedMontageName);
	bool ConfirmTransitionPrevAnimatedState(const FString& _PrevEndedMontageName);

public:
	void UpdateSkillUsedEnable();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


};
