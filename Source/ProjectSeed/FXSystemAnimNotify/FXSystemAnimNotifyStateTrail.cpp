// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemAnimNotifyStateTrail.h"
#include "../Unit/SceneUnit.h"
#include "../Components/SocketComponent.h"
#include "../SocketMount/SocketMountItem.h"

// Fill out your copyright notice in the Description page of Project Settings.


USkeletalMeshComponent* UFXSystemAnimNotifyStateTrail::GetSocketItemSkeletalMeshComponent(USkeletalMeshComponent* MeshComp)
{
	if (!MeshComp)
		return nullptr;

	if (auto SceneUnit = Cast<ASceneUnit>(MeshComp->GetOwner()))	
		__SkeletalMesh = SceneUnit->GetSocketComponent()->GetSocketMountItem()->GetSocketSkeletalMeshComponent();	
	else
		__SkeletalMesh = nullptr;

	return __SkeletalMesh;
}

UParticleSystem* UFXSystemAnimNotifyStateTrail::GetOverridenPSTemplate(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) const
{
	return Super::GetOverridenPSTemplate(__SkeletalMesh ? __SkeletalMesh : MeshComp, Animation);
}

float UFXSystemAnimNotifyStateTrail::GetCurveWidth(USkeletalMeshComponent* MeshComp) const
{
	return Super::GetCurveWidth(__SkeletalMesh ? __SkeletalMesh : MeshComp);
}

void UFXSystemAnimNotifyStateTrail::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;	

	Super::NotifyBegin(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, TotalDuration, EventReference);
}

void UFXSystemAnimNotifyStateTrail::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;

	Super::NotifyTick(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, FrameDeltaTime, EventReference);
}

void UFXSystemAnimNotifyStateTrail::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;

	Super::NotifyEnd(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, EventReference);
}
