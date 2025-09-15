// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemNiagaraEffect.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "FXSystemEffectContainerSubsystem.h"

AFXSystemNiagaraEffect::AFXSystemNiagaraEffect()
{
	// Initialize Niagara Component
	__NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraComponent"));
	__NiagaraComponent->SetupAttachment(Super::RootComponent);
}

void AFXSystemNiagaraEffect::ActivateEffect(class ASceneUnit* _Owner, FRotator _Rotation)
{
	Super::ActivateEffect(_Owner, _Rotation);

	if (__NiagaraComponent)
	{
		__NiagaraComponent->Activate(true);

		__NiagaraComponent->SetRelativeRotation(FRotator::ZeroRotator);
		__NiagaraComponent->SetWorldRotation(__NiagaraComponent->GetComponentRotation() + _Rotation);

		SetActorHiddenInGame(false);

		Super::__IsEffectActive = true;
	}
}

void AFXSystemNiagaraEffect::DeactivateEffect()
{
 	Super::DeactivateEffect();

	if (__NiagaraComponent)
	{
		__NiagaraComponent->Deactivate();

		__NiagaraComponent->SetRelativeRotation(FRotator::ZeroRotator);
		SetActorHiddenInGame(true);

		Super::__IsEffectActive = false;
	}
}

bool AFXSystemNiagaraEffect::IsEffectActive() const
{
	return __NiagaraComponent && Super::__IsEffectActive;
}

void AFXSystemNiagaraEffect::LoadParticle(EFXSystemEffectList _SkillType)
{
	Super::__SkillType = _SkillType;

	FString Path = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXEffectSystemPath(_SkillType);

	__NiagaraSystem = Cast<UNiagaraSystem>(StaticLoadObject(UNiagaraSystem::StaticClass(), nullptr, *Path));

	if (__NiagaraSystem)
	{
		// 나이아가라 컴포넌트를 생성하고 시스템을 설정합니다.
		__NiagaraComponent->SetAsset(__NiagaraSystem);
		__NiagaraComponent->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);

		__NiagaraComponent->RegisterComponent();
	}
}

void AFXSystemNiagaraEffect::LoadSound(EFXSystemEffectList _SkillType) const
{
	FString Path = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXSoundSystemPath(_SkillType);

	if (USoundBase* Sound = LoadObject<USoundBase>(nullptr, *Path))
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sound, GetActorLocation());
}

void AFXSystemNiagaraEffect::OnSystemFinished(UNiagaraComponent* _NiagaraSystem)
{
	DeactivateEffect();
}

void AFXSystemNiagaraEffect::BeginPlay()
{
	Super::BeginPlay();

	__NiagaraComponent->OnSystemFinished.AddDynamic(this, &AFXSystemNiagaraEffect::OnSystemFinished);
}
