// Fill out your copyright notice in the Description page of Project Settings.


#include "WhiteDragonAnimInstance.h"

UWhiteDragonAnimInstance::UWhiteDragonAnimInstance()
{
	__AnimationMontageList = EWhiteDragonAnimationList::Ground_Idle;
	__IsAirPattern = false;

	// 1
	static ConstructorHelpers::FObjectFinder<UAnimMontage> Montage(TEXT("/Script/Engine.AnimMontage'/Game/Unit/Creature/NamedCreature/WhiteDragon/Animation/NewAnimMontage1.NewAnimMontage1'"));
	if (Montage.Succeeded())
		__AnimationMontage = Montage.Object;
}

void UWhiteDragonAnimInstance::SetAnimStateType(EBehaviorDistanceType _Type)
{
	// this->Montage_IsPlaying, ;)

	switch (_Type)
	{
	case EBehaviorDistanceType::CharacterIdle:
		break;
	case EBehaviorDistanceType::CharacterAggro:
		break;
	case EBehaviorDistanceType::CharacterTrace:
		break;
	case EBehaviorDistanceType::CharacterDamageable:
		if (Montage_IsPlaying(__AnimationMontage) == false)
		{
			Montage_Play(__AnimationMontage);
		}
		break;
	default:
		break;
	}

	/*
	switch (_Type)
	{
	case EBehaviorDistanceType::CharacterAggro:
		__AnimIndex = FMath::RandRange(static_cast<int32>(EWhiteDragonAnimationList::Ground_Move2), static_cast<int32>(EWhiteDragonAnimationList::Ground_Move4));
		break;
	case EBehaviorDistanceType::CharacterTrace:
		__AnimIndex = FMath::RandRange(static_cast<int32>(EWhiteDragonAnimationList::Ground_Move2), static_cast<int32>(EWhiteDragonAnimationList::Ground_Move4));
		break;
	case EBehaviorDistanceType::CharacterDamageable:
		switch (__IsAirPattern)
		{
		case true:
			__AnimIndex = FMath::RandRange(static_cast<int32>(EWhiteDragonAnimationList::Air_Die), static_cast<int32>(EWhiteDragonAnimationList::Air_ToGroundAttack3));

			if (static_cast<uint32>(EWhiteDragonAnimationList::Air_ToGroundAttack1) <= __AnimIndex && __AnimIndex <= static_cast<uint32>(EWhiteDragonAnimationList::Air_ToGroundAttack3))
				__IsAirPattern = false;
			break;
		case false:

			if (Cast<ASceneUnit>(TryGetPawnOwner())->__IsMeleeAISystem)
				__AnimIndex = FMath::RandRange(static_cast<int32>(EWhiteDragonAnimationList::Ground_Attack_RotatingClaw), static_cast<int32>(EWhiteDragonAnimationList::Ground_Attack_PearLifting));
			else
				__AnimIndex = FMath::RandRange(static_cast<int32>(EWhiteDragonAnimationList::Ground_RangeAttack1), static_cast<int32>(EWhiteDragonAnimationList::Ground_RotateTurnPivotAttack2));

			// __AnimIndex = FMath::RandRange(static_cast<int32>(EWhiteDragonAnimationList::Ground_AnnihilationCancel1), static_cast<int32>(EWhiteDragonAnimationList::Ground_RotateTurnPivotAttack2));

			if (static_cast<uint32>(EWhiteDragonAnimationList::Ground_ToAir_Ascension1) <= __AnimIndex && __AnimIndex <= static_cast<uint32>(EWhiteDragonAnimationList::Ground_ToAir_Ascension4))
				__IsAirPattern = true;
			break;
		}
		break;
	default:
		break;
	}

	__AnimationMontageList = static_cast<EWhiteDragonAnimationList>(__AnimIndex);
	*/
}

void UWhiteDragonAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
}

void UWhiteDragonAnimInstance::NativeUpdateAnimation(float _DeltaSeconds)
{
	Super::NativeUpdateAnimation(_DeltaSeconds);
}
