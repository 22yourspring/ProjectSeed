// Fill out your copyright notice in the Description page of Project Settings.


#include "WhiteDragon.h"
#include "WhiteDragonAnimInstance.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "PhysicsEngine/PhysicsSettings.h"
#include "../../../../Components/StatusAssistComponent.h"
#include "../../../../Utility/Behavior/CreatureBehavior/NamedCreature/WhiteDragon/WhiteDragonAIController.h"

AWhiteDragon::AWhiteDragon()
{
	PrimaryActorTick.bCanEverTick = true;

	// Mesh
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__EnemyAsset/WhiteDragon/WhiteDragon.WhiteDragon'"));
		if (MeshAsset.Succeeded())
			Super::GetMesh()->SetSkeletalMesh(MeshAsset.Object);
	}

	// AnimInstance
	{
		static ConstructorHelpers::FClassFinder<UAnimInstance> AnimAsset(TEXT("/Script/Engine.AnimBlueprint'/Game/Unit/Creature/NamedCreature/WhiteDragon/ABP_Animation.ABP_Animation_C'"));
		if (AnimAsset.Succeeded())
			Super::GetMesh()->SetAnimInstanceClass(AnimAsset.Class);
	}

	// Init Setting
	{
		Super::GetMesh()->SetRelativeLocationAndRotation(FVector(), FRotator());
		Super::SetUnitName(TEXT("WhiteDragon"));
	}

	// AI Controller
	{
		Super::AIControllerClass = AWhiteDragonAIController::StaticClass();
	}
}

void AWhiteDragon::DamageableAttack()
{
	/*
	if (Super::__IsAIAttacking)
		return;
	*/
	if (__AnimInstance)
		__AnimInstance->SetAnimStateType(EBehaviorDistanceType::CharacterDamageable);

	// Super::__IsAIAttacking = true;
}

void AWhiteDragon::OnAnimationMontageEnded(UAnimMontage* _Montage, bool _interrupted)
{
	Super::OnAnimationMontageEnded(_Montage, _interrupted);
}

void AWhiteDragon::SetAnimStateType(EBehaviorDistanceType _Type)
{
	if (__AnimInstance)
		__AnimInstance->SetAnimStateType(_Type);
}

void AWhiteDragon::BeginPlay()
{
	Super::BeginPlay();

	__AnimInstance = Cast<UWhiteDragonAnimInstance>(Super::GetMesh()->GetAnimInstance());
	__AnimInstance->OnMontageEnded.AddDynamic(this, &AWhiteDragon::OnAnimationMontageEnded);
}

void AWhiteDragon::PostInitializeComponents()
{
	Super::PostInitializeComponents();

}

void AWhiteDragon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWhiteDragon::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
