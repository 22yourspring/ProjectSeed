// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemNotifyStateTimedParticle.h"
#include "../Unit/SceneUnit.h"
#include "../Components/SocketComponent.h"
#include "../SocketMount/SocketMountItem.h"

USkeletalMeshComponent* UFXSystemNotifyStateTimedParticle::GetSocketItemSkeletalMeshComponent(USkeletalMeshComponent* MeshComp)
{
	if (!MeshComp)
		return nullptr;

	if (auto SceneUnit = Cast<ASceneUnit>(MeshComp->GetOwner()))
		__SkeletalMesh = SceneUnit->GetSocketComponent()->GetSocketMountItem()->GetSocketSkeletalMeshComponent();
	else
		__SkeletalMesh = nullptr;

	return __SkeletalMesh;
}

void UFXSystemNotifyStateTimedParticle::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;

	Super::NotifyBegin(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, TotalDuration, EventReference);
}

void UFXSystemNotifyStateTimedParticle::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;

	Super::NotifyTick(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, FrameDeltaTime, EventReference);
}

void UFXSystemNotifyStateTimedParticle::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;

	Super::NotifyEnd(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, EventReference);
}
