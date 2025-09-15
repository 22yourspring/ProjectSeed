// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "FXSystemEffect.h"
#include "FXSystemParticleEffect.generated.h"

UCLASS()
class PROJECTSEED_API AFXSystemParticleEffect : public AFXSystemEffect
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFXSystemParticleEffect();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	class UParticleSystemComponent*	__ParticleSystemComponent;

	UPROPERTY()
	class UParticleSystem*			__ParticleSystem;

public:
	virtual void ActivateEffect(class ASceneUnit* _Owner, FRotator _Rotation = FRotator::ZeroRotator) override;
	virtual void DeactivateEffect() override;
	virtual bool IsEffectActive() const override;
	virtual void LoadParticle(EFXSystemEffectList _SkillType) override;
	virtual void LoadSound(EFXSystemEffectList _SkillType) const override;

protected:
	UFUNCTION()
	void OnSystemFinished(UParticleSystemComponent* _ParticleSystem);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
