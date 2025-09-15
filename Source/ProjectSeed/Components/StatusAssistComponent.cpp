// Fill out your copyright notice in the Description page of Project Settings.


#include "StatusAssistComponent.h"
#include "../SubSystem/AssistDataBridgeSubsystem.h"
#include "../Unit/Character/SceneCharacter.h"
#include "../Unit/Creature/SceneCreature.h"

// Sets default values for this component's properties
UStatusAssistComponent::UStatusAssistComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
	bWantsInitializeComponent = true;

	__Status.__Level = 1;
}

void UStatusAssistComponent::ReadData(const FSceneStatusData* _StatusData)
{
	__Status.__UnitName = _StatusData->__UnitName;
	__Status.__UnitClass = _StatusData->__UnitClass;
	__Status.__Level = _StatusData->__Level;
	__Status.__DamageDealt = _StatusData->__DamageDealt;
	__Status.__DamageMitigation = _StatusData->__DamageMitigation;

	__Status.__CurrentHP = _StatusData->__MaximumHP;
	__Status.__MaximumHP = _StatusData->__MaximumHP;
	__Status.__CurrentMP = _StatusData->__MaximumMP;
	__Status.__MaximumMP = _StatusData->__MaximumMP;

	__Status.__MeleeDistance = _StatusData->__MeleeDistance;
	__Status.__RangeSkillDistance = _StatusData->__RangeSkillDistance;
	__Status.__SkillCancelDelay = _StatusData->__SkillCancelDelay;
	__Status.__TraceDistance = _StatusData->__TraceDistance;
	__Status.__AggroDistance = _StatusData->__AggroDistance;
}

void UStatusAssistComponent::SetStatusFromLevel(int32 _Level)
{
	if (auto Owner = Cast<ASceneCharacter>(GetOwner()))
	{
		if (auto StatusData = UAssistDataBridgeSubsystem::GetInstance(GetWorld())->GetCharacterStatusDataTable(_Level))
			ReadData(StatusData);
	}
}

void UStatusAssistComponent::SetStatusFromName(FString _Name)
{
	if (auto Owner = Cast<ASceneCreature>(GetOwner()))
	{
		if (auto StatusData = UAssistDataBridgeSubsystem::GetInstance(GetWorld())->GetCreatureStatusDataTable(_Name))
			ReadData(StatusData);
	}
}

void UStatusAssistComponent::TakeDamage(float _DamageAmount)
{
	__Status.__CurrentHP -= _DamageAmount / __Status.__DamageMitigation;

	if (__Status.__CurrentHP <= 0)
		__Status.__CurrentHP = 0;

	SystemLogMessage(TEXT("On Attacked %d"), __Status.__CurrentHP);
}

void UStatusAssistComponent::SetStatusData()
{
	if (Cast<ASceneCharacter>(GetOwner()))
	{
		SetSkillDataTable(UAssistDataBridgeSubsystem::GetInstance(GetWorld())->GetSkillData(Cast<ASceneCharacter>(GetOwner())->GetClassType()));
		SetStatusFromLevel(__Status.__Level);
	}
	else if (Cast<ASceneCreature>(GetOwner()))
	{
		FString Name = Cast<ASceneUnit>(GetOwner())->GetUnitName();

		SetStatusFromName(Name);
	}
}


// Called when the game starts
void UStatusAssistComponent::BeginPlay()
{
	Super::BeginPlay();

	SetStatusData();
}

void UStatusAssistComponent::InitializeComponent()
{
	Super::InitializeComponent();

}


// Called every frame
void UStatusAssistComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

