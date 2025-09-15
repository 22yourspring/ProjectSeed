// Fill out your copyright notice in the Description page of Project Settings.


#include "FXParticlePoolingSubsystem.h"
#include "FXSystemEffectContainerSubsystem.h"
#include "FXSystemParticleEffect.h"
#include "FXSystemNiagaraEffect.h"
#include "FXSystemParticleProjectile.h"
#include "FXSystemNiagaraProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"

UFXParticlePoolingSubsystem* UFXParticlePoolingSubsystem::GetInstance(UObject* _WorldContext)
{
	return _WorldContext->GetWorld()->GetGameInstance()->GetSubsystem<UFXParticlePoolingSubsystem>();
}

void UFXParticlePoolingSubsystem::Initialize(FSubsystemCollectionBase& _Collection)
{
	Super::Initialize(_Collection);
}

UClass* UFXParticlePoolingSubsystem::GetEffectClassForType(const EFXSystemType _SkillType)
{
	switch (_SkillType)
	{
	case EFXSystemType::FXParticleSystem:
		return AFXSystemParticleEffect::StaticClass();	// Cascade
	case EFXSystemType::FXNiagaraSystem:
		return AFXSystemNiagaraEffect::StaticClass();	// Niagara
		// Add other cases as needed
	default:
		return nullptr;
	}
}

AFXSystemEffect* UFXParticlePoolingSubsystem::PlayFXSystemEffect(const EFXSystemEffectList _SkillEffect, const FHitResult& _HitResult)
{
	return PlayFXSystemEffect(_SkillEffect, _HitResult.ImpactPoint, _HitResult.ImpactNormal.Rotation(), FRotator::ZeroRotator);
}

AFXSystemEffect* UFXParticlePoolingSubsystem::PlayFXSystemEffect(const EFXSystemEffectList _SkillEffect, const FVector _Location, const FRotator _SlopeRotation, const FRotator _YawRotation)
{
 	if (UWorld* World = GetWorld())
	{
		if (__EffectPool.Contains(_SkillEffect))
		{
			// 해당 이펙트 리스트에서 비활성화된 이펙트를 찾음
			for (AFXSystemEffect* Effect : __EffectPool[_SkillEffect])
			{
				if (Effect && !Effect->IsEffectActive())
				{
					ReActiveEffect(Effect, _SkillEffect, _Location, _SlopeRotation, _YawRotation);

					return Effect;
				}
			}
		}

		// 해당 이펙트 타입이 풀에 없거나, 비활성화된 이펙트가 없으면 새로 생성
		if (UFXSystemEffectContainerSubsystem* EffectManager = UFXSystemEffectContainerSubsystem::GetInstance(World))
		{
			EFXSystemType Type = EffectManager->GetFXEffectSystemType(_SkillEffect);

			FActorSpawnParameters param;
			param.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			switch (Type)
			{
			case EFXSystemType::FXParticleSystem:
				if (AFXSystemParticleEffect* Effect = World->SpawnActor<AFXSystemParticleEffect>(AFXSystemParticleEffect::StaticClass(), _Location, _SlopeRotation, param))
				{
					__EffectPool.FindOrAdd(_SkillEffect).Add(Effect);

					ReActiveEffect(Effect, _SkillEffect, _Location, _SlopeRotation, _YawRotation);

					return Effect;
				}
				break;
			case EFXSystemType::FXNiagaraSystem:
				if (AFXSystemNiagaraEffect* Effect = World->SpawnActor<AFXSystemNiagaraEffect>(AFXSystemNiagaraEffect::StaticClass()))
				{
					__EffectPool.FindOrAdd(_SkillEffect).Add(Effect);

					ReActiveEffect(Effect, _SkillEffect, _Location, _SlopeRotation, _YawRotation);

					return Effect;
				}
				break;
			default:
				break;
			}
		}
	}	

	return nullptr;
}

AFXSystemEffect* UFXParticlePoolingSubsystem::PlayFXSystemEffect(const EFXSystemEffectList _SkillEffect, const TPair<FVector, FRotator> _SurfaceInform, const FRotator _YawRotation)
{
	return PlayFXSystemEffect(_SkillEffect, _SurfaceInform.Key, _SurfaceInform.Value, _YawRotation);
}

AFXSystemEffect* UFXParticlePoolingSubsystem::PlayFXSystemProjectile(const EFXSystemEffectList _SkillEffect, const std::tuple<FVector, FRotator, bool> _ProjectileMovementHelpersResult, const FRotator _Rotation, ASceneUnit* _ProjectileOwner)
{
	if (UWorld* World = GetWorld())
	{
		if (__ProjectilePool.Contains(_SkillEffect))
		{
			// 해당 이펙트 리스트에서 비활성화된 이펙트를 찾음
			for (AFXSystemEffect* Effect : __ProjectilePool[_SkillEffect])
			{
				if (Effect && !Effect->IsEffectActive())
				{
					Effect->SetSlope(std::get<2>(_ProjectileMovementHelpersResult));

					ReActiveEffect(Effect, _SkillEffect, std::get<0>(_ProjectileMovementHelpersResult), std::get<1>(_ProjectileMovementHelpersResult), _Rotation, _ProjectileOwner);

					ResetProjectileLocationSetting(Effect, _SkillEffect, std::get<1>(_ProjectileMovementHelpersResult));

					return Effect;
				}
			}
		}

		// 해당 이펙트 타입이 풀에 없거나, 비활성화된 이펙트가 없으면 새로 생성
		if (UFXSystemEffectContainerSubsystem* EffectManager = UFXSystemEffectContainerSubsystem::GetInstance(World))
		{
			EFXSystemType Type = EffectManager->GetFXEffectSystemType(_SkillEffect);

			FActorSpawnParameters param;
			param.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			switch (Type)
			{
			case EFXSystemType::FXParticleSystem:
				if (AFXSystemParticleProjectile* Effect = World->SpawnActor<AFXSystemParticleProjectile>(AFXSystemParticleProjectile::StaticClass(), std::get<0>(_ProjectileMovementHelpersResult), std::get<1>(_ProjectileMovementHelpersResult), param))
				{
					__ProjectilePool.FindOrAdd(_SkillEffect).Add(Effect);

					Effect->SetSlope(std::get<2>(_ProjectileMovementHelpersResult));

					ReActiveEffect(Effect, _SkillEffect, std::get<0>(_ProjectileMovementHelpersResult), std::get<1>(_ProjectileMovementHelpersResult), _Rotation, _ProjectileOwner);

					ResetProjectileLocationSetting(Effect, _SkillEffect, std::get<1>(_ProjectileMovementHelpersResult));

					return Effect;
				}
				break;
			case EFXSystemType::FXNiagaraSystem:
				if (AFXSystemNiagaraProjectile* Effect = World->SpawnActor<AFXSystemNiagaraProjectile>(AFXSystemNiagaraProjectile::StaticClass()))
				{
					__ProjectilePool.FindOrAdd(_SkillEffect).Add(Effect);

					Effect->SetSlope(std::get<2>(_ProjectileMovementHelpersResult));

					ReActiveEffect(Effect, _SkillEffect, std::get<0>(_ProjectileMovementHelpersResult), std::get<1>(_ProjectileMovementHelpersResult), _Rotation, _ProjectileOwner);

					ResetProjectileLocationSetting(Effect, _SkillEffect, std::get<1>(_ProjectileMovementHelpersResult));

					return Effect;
				}
				break;
			default:
				break;
			}
		}
	}	

	return nullptr;
}

void UFXParticlePoolingSubsystem::ResetProjectileLocationSetting(AFXSystemEffect* _Effect, EFXSystemEffectList _SkillEffect, FRotator _Direction)
{
	switch (UFXSystemEffectContainerSubsystem::GetInstance(GetWorld())->GetFXEffectSystemType(_SkillEffect))
	{
	case EFXSystemType::FXParticleSystem:
		if (AFXSystemParticleProjectile* ProjectileEffect = Cast<AFXSystemParticleProjectile>(_Effect))
		{
			// ProjectileMovementComponent의 초기 속도와 방향 재설정
			ProjectileEffect->GetProjectileMovementComponent()->Velocity = _Direction.Vector() * ProjectileEffect->GetProjectileMovementComponent()->InitialSpeed;

			// UpdatedComponent (주로 충돌 컴포넌트) 회전값 재설정
			ProjectileEffect->GetProjectileMovementComponent()->UpdatedComponent->SetWorldRotation(_Direction);
		}
		break;
	case EFXSystemType::FXNiagaraSystem:
		if (AFXSystemNiagaraProjectile* ProjectileEffect = Cast<AFXSystemNiagaraProjectile>(_Effect))
		{
			// ProjectileMovementComponent의 초기 속도와 방향 재설정
			ProjectileEffect->GetProjectileMovementComponent()->Velocity = _Direction.Vector() * ProjectileEffect->GetProjectileMovementComponent()->InitialSpeed;

			// UpdatedComponent (주로 충돌 컴포넌트) 회전값 재설정
			ProjectileEffect->GetProjectileMovementComponent()->UpdatedComponent->SetWorldRotation(_Direction);
		}
		break;
	}	
}

void UFXParticlePoolingSubsystem::ReActiveEffect(AFXSystemEffect* _Effect, EFXSystemEffectList _SkillEffect, FVector _Location, FRotator _Direction, FRotator _Rotation, class ASceneUnit* _ProjectileOwner)
{
	_Effect->ActivateEffect(_ProjectileOwner, _Rotation);
	_Effect->SetActorLocation(_Location);
	_Effect->SetActorRotation(_Direction);
	_Effect->LoadParticle(_SkillEffect);
}

