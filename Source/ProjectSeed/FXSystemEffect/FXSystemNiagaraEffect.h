// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "FXSystemEffect.h"
#include "FXSystemNiagaraEffect.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSEED_API AFXSystemNiagaraEffect : public AFXSystemEffect
{
	GENERATED_BODY()

public:
	AFXSystemNiagaraEffect();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	class UNiagaraComponent*	__NiagaraComponent;
		
	UPROPERTY()
	class UNiagaraSystem*		__NiagaraSystem;

public:
	virtual void ActivateEffect(class ASceneUnit* _Owner, FRotator _Rotation = FRotator::ZeroRotator) override;
	virtual void DeactivateEffect() override;
	virtual bool IsEffectActive() const override;
	virtual void LoadParticle(EFXSystemEffectList _SkillType) override;
	virtual void LoadSound(EFXSystemEffectList _SkillType) const override;

protected:
	UFUNCTION()
	void OnSystemFinished(UNiagaraComponent* _NiagaraSystem);

protected:
	virtual void BeginPlay() override;
};
