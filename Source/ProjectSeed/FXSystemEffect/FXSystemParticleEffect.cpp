// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemParticleEffect.h"
#include "FXSystemEffectContainerSubsystem.h"

// Sets default values
AFXSystemParticleEffect::AFXSystemParticleEffect()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Initialize Particle System Component
	__ParticleSystemComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("ParticleSystemComponent"));
	__ParticleSystemComponent->SetupAttachment(Super::RootComponent);
}

void AFXSystemParticleEffect::ActivateEffect(class ASceneUnit* _Owner, FRotator _Rotation)
{
	Super::ActivateEffect(_Owner, _Rotation);

	if (__ParticleSystemComponent)
	{
		__ParticleSystemComponent->Activate(true);

		__ParticleSystemComponent->SetRelativeRotation(FRotator::ZeroRotator);
		__ParticleSystemComponent->SetWorldRotation(__ParticleSystemComponent->GetComponentRotation() + _Rotation);

		SetActorHiddenInGame(false);

		Super::__IsEffectActive = true;
	}
}

void AFXSystemParticleEffect::DeactivateEffect()
{
	Super::DeactivateEffect();

	if (__ParticleSystemComponent)
	{
		__ParticleSystemComponent->Deactivate();

		__ParticleSystemComponent->SetRelativeRotation(FRotator::ZeroRotator);
		SetActorHiddenInGame(true);

		Super::__IsEffectActive = false;
	}
}

bool AFXSystemParticleEffect::IsEffectActive() const
{
	return __ParticleSystemComponent && Super::__IsEffectActive;
}

void AFXSystemParticleEffect::LoadParticle(EFXSystemEffectList _SkillType)
{
	Super::__SkillType = _SkillType;

	FString Path = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXEffectSystemPath(_SkillType);

	__ParticleSystem = Cast<UParticleSystem>(StaticLoadObject(UParticleSystem::StaticClass(), nullptr, *Path));

	if (__ParticleSystem)
	{
		__ParticleSystemComponent->SetTemplate(__ParticleSystem);
		__ParticleSystemComponent->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);

		__ParticleSystemComponent->RegisterComponent();
	}
}

void AFXSystemParticleEffect::LoadSound(EFXSystemEffectList _SkillType) const
{
	FString Path = UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXSoundSystemPath(_SkillType);

	if (USoundBase* Sound = LoadObject<USoundBase>(nullptr, *Path))
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sound, GetActorLocation());
}

void AFXSystemParticleEffect::OnSystemFinished(UParticleSystemComponent* _ParticleSystem)
{
	DeactivateEffect();
}

// Called when the game starts or when spawned
void AFXSystemParticleEffect::BeginPlay()
{
	Super::BeginPlay();

	__ParticleSystemComponent->OnSystemFinished.AddDynamic(this, &AFXSystemParticleEffect::OnSystemFinished);
}

// Called every frame
void AFXSystemParticleEffect::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

