// Fill out your copyright notice in the Description page of Project Settings.


#include "SocketComponent.h"
#include "../Unit/SceneUnit.h"
#include "../SocketMount/SocketMountItem.h"

// Sets default values for this component's properties
USocketComponent::USocketComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...

	/*
	Weapon = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Weapon"));

	FName WeaponSocket(TEXT("Hand_R_Socket_BladeMaster"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SW(TEXT("/Script/Engine.StaticMesh'/Game/Static_Mesh/Nier_Automata_Weapon/SM_StaticMeshActor_Blade.SM_StaticMeshActor_Blade'"));
	if (SW.Succeeded())
	{
		Weapon->SetStaticMesh(SW.Object);
	}

	Weapon->SetupAttachment(Cast<ASceneUnit>(GetOwner())->GetMesh(), WeaponSocket);
	*/
}


inline bool USocketComponent::IsAttached()
{
	return __SocketMountItem->GetAttachParentSocketName() == __DestinationSocketName;
}

void USocketComponent::UpdateSocket(float _DetaTime)
{
	if (__IsSmoothAttach)
	{
		SmoothAttach(__DestinationSocketName, _DetaTime, __LerpSpeed);

		if (IsAttached())
			__IsSmoothAttach = false;
	}
}

void USocketComponent::SocketAttach(const FName& _SocketName)
{
	__DestinationSocketName = _SocketName;

	__IsSmoothAttach = true;
}

void USocketComponent::SocketAttach(const FName& _SocketName, FAttachmentTransformRules _Rules)
{
	if (!Cast<ASceneUnit>(GetOwner())->GetMesh()->DoesSocketExist(_SocketName))
		return;

	if (__SocketMountItem->GetAttachParentSocketName() == _SocketName)
		return;

	__SocketMountItem->GetSocketSkeletalMeshComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);;
	__SocketMountItem->GetSocketSkeletalMeshComponent()->AttachToComponent(Cast<ASceneUnit>(GetOwner())->GetMesh(), _Rules, _SocketName);
}

void USocketComponent::SmoothAttach(FName _SocketName, float _DeltaTime, float _LerpSpeed, FAttachmentTransformRules _Rules)
{
	if (!Cast<ASceneUnit>(GetOwner())->GetMesh()->DoesSocketExist(_SocketName))
		return;

	if (__SocketMountItem->GetAttachParentSocketName() == _SocketName)
		return;

	if (__SocketMountItem->GetSocketSkeletalMeshComponent() != nullptr)
		__SocketMountItem->GetSocketSkeletalMeshComponent()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		
	FVector CurrentLocation = __SocketMountItem->GetActorLocation();
	FRotator CurrentRotation = __SocketMountItem->GetActorRotation();

	FTransform SocketTransform = Cast<ASceneUnit>(GetOwner())->GetMesh()->GetSocketTransform(_SocketName);

	FVector TargetLocation = SocketTransform.GetLocation();
	FRotator TargetRotation = SocketTransform.GetRotation().Rotator();

	FVector NewLocation = FMath::VInterpTo(CurrentLocation, TargetLocation, _DeltaTime, _LerpSpeed);
	FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, _DeltaTime, _LerpSpeed);

	__SocketMountItem->SetActorLocationAndRotation(NewLocation, NewRotation);

	// Attach
	if (FVector::Dist(NewLocation, TargetLocation) < 1.0f)  // 임계값 설정
		__SocketMountItem->GetSocketSkeletalMeshComponent()->AttachToComponent(Cast<ASceneUnit>(GetOwner())->GetMesh(), _Rules, _SocketName);
}

// Called when the game starts
void USocketComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void USocketComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateSocket(DeltaTime);
}

