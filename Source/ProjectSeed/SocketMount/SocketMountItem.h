// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "GameFramework/Actor.h"
#include "SocketMountItem.generated.h"

UCLASS()
class PROJECTSEED_API ASocketMountItem : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASocketMountItem();

private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	USkeletalMeshComponent* __SocketItem;

public:
	FORCEINLINE USkeletalMeshComponent* GetSocketSkeletalMeshComponent() { return __SocketItem; }
	FORCEINLINE void SetSocketSkeletalMeshComponent(USkeletalMeshComponent* _StaticMeshComponent) { __SocketItem = _StaticMeshComponent; }

public:
	void SetSkeletalMesh(const FString& _path);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
