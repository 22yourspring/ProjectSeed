// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneCharacter.h"
#include "../../../Plugins/SmoothZoom/Source/SmoothZoom/Public/SmoothZoomComponent.h"
#include "SceneCharacterAnimInstance.h"
#include "../../Components/SceneSkillTimeManagerComponent.h"
#include "../../Components/SceneEnabledSkillSequenceComponent.h"
#include "../../Utility/Behavior/CharacterBehavior/CharacterAIController.h"

ASceneCharacter::ASceneCharacter()
{
	// Camera
	{
		// Viewing Setting
		Super::GetUnitSpringArmComponent()->TargetArmLength = GetspringArmInitLength();
		__SmoothFollow->__MaxTargetLength = 800.f;

		Super::GetUnitSpringArmComponent()->SetRelativeLocation(__SpringArmInitLocation);
		Super::GetUnitSpringArmComponent()->SetRelativeRotation(__SpringArmInitRotation);
	//	__SpringArm->CameraLagMaxDistance = 1000.f;
	}

	// SceneEnabledSkillSequenceManager Initializer
	{
		Super::SetSceneEnabledSkillSequenceComponent(CreateDefaultSubobject<USceneEnabledSkillSequenceComponent>(TEXT("SceneEnabledSkillSequenceManager")));
	}

	// SceneSkillSequenceTimeManager Initializer
	{
		Super::SetSceneSkillTimeManagerComponent(CreateDefaultSubobject<USceneSkillTimeManagerComponent>(TEXT("SceneSkillSequenceTimeManager")));
	}

	// Collision Profile
	{
		Super::GetCapsuleComponent()->SetCollisionProfileName(TEXT("SceneCharacter"));
	}

	// AI
	{
		Super::AIControllerClass = ACharacterAIController::StaticClass();
	}
}

void ASceneCharacter::MoveSpeedControl()
{
	switch (__DirectionState)
	{
	case EUnitDirectionState::RearRight:
	case EUnitDirectionState::Rear:
	case EUnitDirectionState::RearLeft:
		Super::GetCharacterMovement()->MaxWalkSpeed = __REAR_NORMAL_SPEED;
		break;
	default:
		Super::GetCharacterMovement()->MaxWalkSpeed = __FORWARD_NORMAL_SPEED;
		break;
	}
}

void ASceneCharacter::OnAnimationMontageEnded(UAnimMontage* _Montage, bool _interrupted)
{
	Super::OnAnimationMontageEnded(_Montage, _interrupted);

	if (!_interrupted)
		SetInterruptedMontage(nullptr);

	Super::GetSceneEnabledSkillSequenceComponent()->UpdateMontageFinish(_Montage->GetName());
	// GetSceneEnabledSkillSequenceComponent()->InitializeActiveSkillSequence();

	SetReleaseCombatConfirmTime(0.f);

	// SprintAnim Check
	if (ConfirmSprintAnimationTransitionToStateNothing(_Montage))
		Cast<USceneCharacterAnimInstance>(GetMesh()->GetAnimInstance())->SetSkillState(ESceneCharacterSkillState::Nothing);
}

void ASceneCharacter::OnAnimationMontageStarted(UAnimMontage* _Montage)
{
	Super::GetSceneEnabledSkillSequenceComponent()->ConfirmTransitionNextAnimatedState(_Montage->GetName());

	SetInterruptedMontage(_Montage);
}

bool ASceneCharacter::ConfirmSprintAnimationTransitionToStateNothing(UAnimMontage* _Montage)
{
	return Super::GetSceneEnabledSkillSequenceComponent()->ConfirmTransitionPrevAnimatedState(_Montage->GetName()) && _Montage == Cast<USceneCharacterAnimInstance>(GetMesh()->GetAnimInstance())->GetPrevEnableMontage();
}

inline void ASceneCharacter::ReleaseCombatConfirmTime(const float _DeltaTime)
{
	// 비전투라면 Pass
	if (ExceptionCombatStateUpdate(__ConfirmTime))	return;

	// 전투상태라면
	__ConfirmTime += _DeltaTime;
	// UE_LOG(LogTemp, Warning, TEXT("NonCombat : %f"), __ConfirmTime);

	if (__ConfirmTime > __CombatLimitTime)
	{
		SetNonCombatState(true);
		SetCharacterState(ESceneUnitState::NonCombat);
		__ConfirmTime = 0.f;

		ReleaseCombatFunction();
	}
}

bool ASceneCharacter::ExceptionCombatStateUpdate(const float& _ConfirmTime)
{
	if (GetNonCombatState())		// 비전투 상태라면	
		return true;	

	return false;
}

void ASceneCharacter::Input_KeySlot_Space()
{
	if (GetMovableState())
		Jump();
}

// Called when the game starts or when spawned
void ASceneCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Init Setting
	{
		GetCapsuleComponent()->SetCapsuleRadius(12.f);
		GetCharacterMovement()->JumpZVelocity = __JUMP_Z_NORMAL_VELOCITY;
		GetCharacterMovement()->MaxWalkSpeed = __FORWARD_NORMAL_SPEED;
		GetCharacterMovement()->MaxAcceleration = __MAX_ACCELERATION;
	}
}

// Called every frame
void ASceneCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MoveSpeedControl();
	ReleaseCombatConfirmTime(DeltaTime);
}

// Called to bind functionality to input
void ASceneCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

