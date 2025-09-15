// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Animation/AnimNotifies/AnimNotifyState_TimedParticleEffect.h"
#include "FXSystemNotifyStateTimedParticle.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UFXSystemNotifyStateTimedParticle : public UAnimNotifyState_TimedParticleEffect
{
	GENERATED_BODY()

	USkeletalMeshComponent* __SkeletalMesh;

public:
	USkeletalMeshComponent* GetSocketItemSkeletalMeshComponent(USkeletalMeshComponent* MeshComp);

	virtual void NotifyBegin(class USkeletalMeshComponent * MeshComp, class UAnimSequenceBase * Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(class USkeletalMeshComponent * MeshComp, class UAnimSequenceBase * Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(class USkeletalMeshComponent * MeshComp, class UAnimSequenceBase * Animation, const FAnimNotifyEventReference& EventReference) override;
};
