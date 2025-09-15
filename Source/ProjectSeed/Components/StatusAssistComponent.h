// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/ActorComponent.h"
#include "../SubSystem/AssistDataBridgeSubsystem.h"
#include "StatusAssistComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSEED_API UStatusAssistComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStatusAssistComponent();

public:
	void ReadData(const FSceneStatusData* _StatusData);

	void SetStatusFromLevel(int32 _Level);
	void SetStatusFromName(FString _Name);
	void TakeDamage(float _DamageAmount);

private:
	void SetStatusData();

public:
	FORCEINLINE FSceneStatusData GetStatus() const { return __Status; }
	FORCEINLINE void SetStatus(FSceneStatusData _Status) { __Status = _Status; }

public:
	FORCEINLINE FSceneSkillData* GetSkillDataTable() const { return __SkillDataTable; }
	FORCEINLINE void SetSkillDataTable(FSceneSkillData* _DataTable) { __SkillDataTable = _DataTable; }

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	FSceneStatusData		__Status;

	FSceneSkillData*		__SkillDataTable;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	virtual void InitializeComponent() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


};
