// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Animation/AnimNotifies/AnimNotifyState_Trail.h"
#include "FXSystemAnimNotifyStateTrail.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API UFXSystemAnimNotifyStateTrail : public UAnimNotifyState_Trail
{
	GENERATED_BODY()

	USkeletalMeshComponent* __SkeletalMesh;

public:
	USkeletalMeshComponent* GetSocketItemSkeletalMeshComponent(USkeletalMeshComponent* MeshComp);

public:
	virtual UParticleSystem* GetOverridenPSTemplate(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) const;

	virtual float GetCurveWidth(USkeletalMeshComponent* MeshComp) const;

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};