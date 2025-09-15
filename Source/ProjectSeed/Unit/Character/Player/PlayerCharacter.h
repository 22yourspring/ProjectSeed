// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SceneCharacter.h"
#include "PlayerCharacter.generated.h"

/**
 * 
 */

UCLASS()
class PROJECTSEED_API APlayerCharacter : public ASceneCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parts", meta = (AllowPrivateAccess = true))
	class USkeletalMeshComponent* __FaceSkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parts", meta = (AllowPrivateAccess = true))
	class USkeletalMeshComponent* __BodySkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parts", meta = (AllowPrivateAccess = true))
	class USkeletalMeshComponent* __HairFrontSkeletalMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parts", meta = (AllowPrivateAccess = true))
	class USkeletalMeshComponent* __HairBackSkeletalMeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parts", meta = (AllowPrivateAccess = true))
	class USkeletalMeshComponent* __HairAccessorySkeletalMeshComponent;

private:
	TArray<class USkeletalMesh*>					__FaceSkeletalMeshs;
	TArray<class USkeletalMesh*>					__BodySkeletalMeshs;
	TArray<TPair<class USkeletalMesh*, FVector>>	__HairFrontSkeletalMeshs;
	TArray<TPair<class USkeletalMesh*, FVector>>	__HairBackSkeletalMeshs;
	TArray<TPair<class USkeletalMesh*, FVector>>	__HairAccessorySkeletalMeshs;


public:
	TArray<class USkeletalMesh*>					GetFaceSkeletalMeshs() const { return __FaceSkeletalMeshs; }
	TArray<class USkeletalMesh*>					GetBodySkeletalMeshs() const { return __BodySkeletalMeshs; }
	TArray<TPair<class USkeletalMesh*, FVector>>	GetHairFrontSkeletalMeshs() const { return __HairFrontSkeletalMeshs; }
	TArray<TPair<class USkeletalMesh*, FVector>>	GetHairBackSkeletalMeshs() const { return __HairBackSkeletalMeshs; }
	TArray<TPair<class USkeletalMesh*, FVector>>	GetHairAccessorySkeletalMeshs() const { return __HairAccessorySkeletalMeshs; }

protected:
	bool FindPlayingMontageSectionName(class USceneCharacterAnimInstance* _AnimationInstance, UAnimMontage* _CurrentMontage, FName _Name);

public:
	uint8		__SequenceHitIndex = 0;

public:
	FORCEINLINE uint8 GetSequenceHitIndex() const { return __SequenceHitIndex; }
	FORCEINLINE void SetSequenceHitIndex(const uint8 _Value) { __SequenceHitIndex = _Value; }

public:
	virtual void SequenceHit() {};
	virtual void SequenceHitEnd() {};

public:
	UFUNCTION()
	void OnSubstitutionSkeletalMeshParts();

	UFUNCTION()
	void OnRandomPresetSkeletalMeshParts();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Called when an instance of this class is placed (in editor) or spawned.
	virtual void OnConstruction(const FTransform& Transform) override;
};