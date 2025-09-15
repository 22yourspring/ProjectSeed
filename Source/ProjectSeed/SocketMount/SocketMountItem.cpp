// Fill out your copyright notice in the Description page of Project Settings.


#include "SocketMountItem.h"

// Sets default values
ASocketMountItem::ASocketMountItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	__SocketItem = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Socket Item"));

	SetRootComponent(__SocketItem);

	__SocketItem->SetCollisionProfileName(TEXT("NoCollision"));
}

void ASocketMountItem::SetSkeletalMesh(const FString& _path)
{
	USkeletalMesh* Mesh = LoadObject<USkeletalMesh>(nullptr, *_path);

	__SocketItem->SetSkeletalMesh(Mesh);
}

// Called when the game starts or when spawned
void ASocketMountItem::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASocketMountItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

