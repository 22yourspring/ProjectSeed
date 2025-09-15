// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/SceneComponent.h"
#include "SocketComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSEED_API USocketComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USocketComponent();

private:
	UPROPERTY()
	class ASocketMountItem*	__SocketMountItem;

private:
	FName	__DestinationSocketName;
	bool	__IsSmoothAttach;
	float	__LerpSpeed = 50.f;
	inline bool IsAttached();

private:
	void UpdateSocket(float _DetaTime);

public:
	FORCEINLINE ASocketMountItem* GetSocketMountItem() { return __SocketMountItem; }
	FORCEINLINE void SetSocketMountItem(ASocketMountItem* _SocketWeapon) { __SocketMountItem = _SocketWeapon; }

public:
	void SocketAttach(const FName& _SocketName);
	void SocketAttach(const FName& _SocketName, FAttachmentTransformRules _Rules);
	void SmoothAttach(FName _SocketName, float _DeltaTime, float _LerpSpeed, FAttachmentTransformRules _Rules = FAttachmentTransformRules::SnapToTargetIncludingScale);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


};
