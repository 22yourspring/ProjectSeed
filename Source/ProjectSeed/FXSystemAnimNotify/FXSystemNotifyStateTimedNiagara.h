// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "AnimNotifyState_TimedNiagaraEffect.h"
#include "FXSystemNotifyStateTimedNiagara.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UFXSystemNotifyStateTimedNiagara : public UAnimNotifyState_TimedNiagaraEffect
{
	GENERATED_BODY()

	USkeletalMeshComponent* __SkeletalMesh;

public:
	USkeletalMeshComponent* GetSocketItemSkeletalMeshComponent(USkeletalMeshComponent* MeshComp);
	
	virtual void NotifyBegin(class USkeletalMeshComponent* MeshComp, class UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(class USkeletalMeshComponent* MeshComp, class UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

protected:
	virtual UFXSystemComponent* SpawnEffect(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) const override;

};
