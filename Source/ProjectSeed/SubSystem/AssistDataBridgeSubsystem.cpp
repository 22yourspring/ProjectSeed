// Fill out your copyright notice in the Description page of Project Settings.


#include "AssistDataBridgeSubsystem.h"
#include "Engine/DataTable.h"

UAssistDataBridgeSubsystem::UAssistDataBridgeSubsystem()
{
	// Character Status
	{
		static ConstructorHelpers::FObjectFinder<UDataTable> CharacterStatusDataTable(TEXT("/Script/Engine.DataTable'/Game/Utility/Data/Status/CharacterStatusData.CharacterStatusData'"));
		__CharacterStatusDataTable = CharacterStatusDataTable.Object;
	}

	// Creature Status
	{
		static ConstructorHelpers::FObjectFinder<UDataTable> CreatureStatusDataTable(TEXT("/Script/Engine.DataTable'/Game/Utility/Data/Status/CreatureStatusData.CreatureStatusData'"));
		__CreatureStatusDataTable = CreatureStatusDataTable.Object;
	}

	// Load Skill Data
	{
		static ConstructorHelpers::FObjectFinder<UDataTable> SkillDataTable(TEXT("/Script/Engine.DataTable'/Game/Utility/Data/SkillData/SceneSkillData.SceneSkillData'"));
		__SkillDataTable = SkillDataTable.Object;
	}
}

UAssistDataBridgeSubsystem* UAssistDataBridgeSubsystem::GetInstance(UObject* _WorldContext)
{
	return _WorldContext->GetWorld()->GetGameInstance()->GetSubsystem<UAssistDataBridgeSubsystem>();
}

void UAssistDataBridgeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

}

const FSceneStatusData* UAssistDataBridgeSubsystem::GetCharacterStatusDataTable(const int32 _Level) const
{
	return __CharacterStatusDataTable->FindRow<FSceneStatusData>(FName(*FString::FromInt(_Level)), FString());
}

const FSceneStatusData* UAssistDataBridgeSubsystem::GetCreatureStatusDataTable(const FString _CreatureName) const
{
	return __CreatureStatusDataTable->FindRow<FSceneStatusData>(FName(*_CreatureName), FString());
}

FSceneSkillData* UAssistDataBridgeSubsystem::GetSkillData(const EClassInform _ClassInform) const
{
	switch (_ClassInform)
	{
	case EClassInform::BladeMaster:
		return __SkillDataTable->FindRow<FSceneSkillData>(FName(TEXT("BladeMaster")), FString());
	case EClassInform::KungfuFighter:
		return __SkillDataTable->FindRow<FSceneSkillData>(FName(TEXT("KungfuFighter")), FString());
	}

	return nullptr;
}
