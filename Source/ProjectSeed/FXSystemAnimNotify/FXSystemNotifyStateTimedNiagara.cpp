// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemNotifyStateTimedNiagara.h"
#include "../Unit/SceneUnit.h"
#include "../Components/SocketComponent.h"
#include "../SocketMount/SocketMountItem.h"

USkeletalMeshComponent* UFXSystemNotifyStateTimedNiagara::GetSocketItemSkeletalMeshComponent(USkeletalMeshComponent* MeshComp)
{
	if (!MeshComp)
		return nullptr;

	if (auto SceneUnit = Cast<ASceneUnit>(MeshComp->GetOwner()))
		__SkeletalMesh = SceneUnit->GetSocketComponent()->GetSocketMountItem()->GetSocketSkeletalMeshComponent();
	else
		__SkeletalMesh = nullptr;

	return __SkeletalMesh;
}

void UFXSystemNotifyStateTimedNiagara::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;

	Super::NotifyBegin(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, TotalDuration, EventReference);
}

void UFXSystemNotifyStateTimedNiagara::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (!MeshComp || !MeshComp->GetOwner() || !GetSocketItemSkeletalMeshComponent(MeshComp))
		return;

	Super::NotifyEnd(GetSocketItemSkeletalMeshComponent(MeshComp), Animation, EventReference);
}

UFXSystemComponent* UFXSystemNotifyStateTimedNiagara::SpawnEffect(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) const
{
	if (!MeshComp || !MeshComp->GetOwner())
		return Super::SpawnEffect(MeshComp, Animation);

	return Super::SpawnEffect(__SkeletalMesh, Animation);
}
