// Fill out your copyright notice in the Description page of Project Settings.


#include "SceneUnit.h"
#include "../../../Plugins/SmoothZoom/Source/SmoothZoom/Public/SmoothZoomComponent.h"
#include "Math/UnrealMathUtility.h"
#include "../Components/InverseKinematicsComponent.h"
#include "../Components/PhysicsMovementEventComponent.h"
#include "../Components/HitEventComponent.h"
#include "../Components/SocketComponent.h"
#include "../Components/LensEffectSystemComponent.h"
#include "../Components/StatusAssistComponent.h"

// Sets default values
ASceneUnit::ASceneUnit()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Init Setting
	{
		Super::GetMesh()->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -GetCapsuleComponent()->GetScaledCapsuleHalfHeight()), FRotator(0.f, -90.f, 0.f));
	}

	// Camera
	{
		__InGameCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("In Game Camera"));
		__SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
		__SmoothFollow = CreateDefaultSubobject<USmoothZoomComponent>(TEXT("Smooth Follow"));

		__SpringArm->SetupAttachment(GetMesh());
		__InGameCamera->SetupAttachment(__SpringArm);
		__SmoothFollow->SetupAttachment(__SpringArm);

		// Viewing Setting
		__SpringArm->SetRelativeLocation(__SpringArmInitLocation);
		__SpringArm->SetRelativeRotation(__SpringArmInitRotation);
		__SpringArm->bUsePawnControlRotation = false;
		__SpringArm->bEnableCameraRotationLag = true;
		__SpringArm->bEnableCameraLag = true;
		__SpringArm->CameraRotationLagSpeed = 10.f;
		__SpringArm->CameraLagSpeed = 3.5f;
		__SpringArm->bClampToMaxPhysicsDeltaTime = true;

		// Smooth Following Setting
		__SmoothFollow->__ZoomSmoothness = 4.f;
	}

	// Capsule Component
	{
		Super::GetCapsuleComponent()->SetCapsuleHalfHeight(88.f);
		Super::GetCapsuleComponent()->SetCapsuleRadius(20.f);
	}

	// Inverse Kinematics Component
	{
		//! Init IK Foot Component
		__InverseKinematicsCompoonent = CreateDefaultSubobject<UInverseKinematicsComponent>(TEXT("InverseKinematicsComponent"));
		//! Set Foot bone name to IK Component
		__InverseKinematicsCompoonent->Set_IKSocketName(TEXT("foot_l"), TEXT("foot_r"));
	}

	// PhysicsMovementEvent Component
	{
		__PhysicsMovementEventComponent = CreateDefaultSubobject<UPhysicsMovementEventComponent>(TEXT("PhysicsMovementEventComponent"));
	}

	// HitEvent Component
	{
		__HitEventComponent = CreateDefaultSubobject<UHitEventComponent>(TEXT("HitEventComponent"));
	}

	// Socket Component
	{
		__SocketComponent = CreateDefaultSubobject<USocketComponent>(TEXT("SocketComponent"));
	}

	// LensEffectSystem Component
	{
		__LensEffectSystemComponent = CreateDefaultSubobject<ULensEffectSystemComponent>(TEXT("LensEffectSystemComponent"));
	}
	
	// StatusAssist Component	
	{
		__StatusAssistComponent = CreateDefaultSubobject<UStatusAssistComponent>(TEXT("StatusAssistComponent"));
	}

	// Collision Profile
	{
		Super::GetMesh()->SetCollisionProfileName(TEXT("NoCollision"));
	}

	// AI
	{
		Super::AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned; 
	}
}

void ASceneUnit::ApplyDamage(FVector _ImpactLocation, float _DamageAmount)
{
}

float ASceneUnit::TakeDamage(float _DamageAmount, FDamageEvent const& _DamageEvent, AController* _EventInstigator, AActor* _DamageCauser)
{
	__StatusAssistComponent->TakeDamage(_DamageAmount);

	return _DamageAmount;
}

void ASceneUnit::DamageableAttack()
{
}

void ASceneUnit::OnAnimationMontageEnded(UAnimMontage* _Montage, bool _interrupted)
{
	__IsAIAttacking = false;
	__OnAttackFinished.Broadcast();
}

/*
void ASceneUnit::ApplyDamage_Implementation(float DamageAmount)
{
}
*/

void ASceneUnit::CalculateDirectionState()
{
	switch (__ForwardRearState)
	{
	case EUnitForwardRearState::NoneFR:
		switch (__LeftRightState)
		{
		case EUnitLeftRightState::NoneLR:
			__DirectionState = EUnitDirectionState::NoneMove;
			break;
		case EUnitLeftRightState::Left:
			__DirectionState = EUnitDirectionState::Left;
			break;
		case EUnitLeftRightState::Right:
			__DirectionState = EUnitDirectionState::Right;
			break;
		}
		break;
	case EUnitForwardRearState::Forward:
		switch (__LeftRightState)
		{
		case EUnitLeftRightState::NoneLR:
			__DirectionState = EUnitDirectionState::Forward;
			break;
		case EUnitLeftRightState::Left:
			__DirectionState = EUnitDirectionState::ForwardLeft;
			break;
		case EUnitLeftRightState::Right:
			__DirectionState = EUnitDirectionState::ForwardRight;
			break;
		}
		break;
	case EUnitForwardRearState::Rear:
		switch (__LeftRightState)
		{
		case EUnitLeftRightState::NoneLR:
			__DirectionState = EUnitDirectionState::Rear;
			break;
		case EUnitLeftRightState::Left:
			__DirectionState = EUnitDirectionState::RearLeft;
			break;
		case EUnitLeftRightState::Right:
			__DirectionState = EUnitDirectionState::RearRight;
			break;
		}
		break;
	}
}

void ASceneUnit::SetRotationMove()
{
	// 바라보는 방향으로 캐릭터 몸체 회전
	FRotator ViewRotation = ModifySpringArmInitRotation(__SpringArm->GetRelativeRotation() + GetActorRotation());
	Controller->SetControlRotation(ViewRotation);
	__SpringArm->SetRelativeRotation(__SpringArmInitRotation);
}

void ASceneUnit::StepFrontRear(const float _InputActionScale)
{
	if (!_InputActionScale || GetIsSetMovingState() == false)
	{
		__ForwardRearState = EUnitForwardRearState::NoneFR;
		return;
	}

	__ForwardRearState = _InputActionScale > 0.f ? EUnitForwardRearState::Forward : EUnitForwardRearState::Rear;

	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
	Direction.Z = 0.0f;
	Direction.Normalize();
	__MoveDirection += Direction * FMath::Clamp(_InputActionScale, -1.0f, 1.0f);
}

void ASceneUnit::StepLeftRight(const float _InputActionScale)
{
	if (!_InputActionScale || GetIsSetMovingState() == false)
	{
		__LeftRightState = EUnitLeftRightState::NoneLR;
		return;
	}

	__LeftRightState = _InputActionScale > 0.f ? EUnitLeftRightState::Right : EUnitLeftRightState::Left;

	FVector Direction = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::Y);
	Direction.Z = 0.0f;
	Direction.Normalize();
	__MoveDirection += Direction * FMath::Clamp(_InputActionScale, -1.0f, 1.0f);
}

void ASceneUnit::AimOffset(const float _Value)
{
	if (_Value < 1.f)
		SetAimOffset(false);
	else
		SetAimOffset(true);
}

void ASceneUnit::AimStateUpdate()
{
	if (IsPlayerControlled())
	{
		static bool __isPrevOffset = true;

		if (GetAimOffset() == true)
		{
			__isPrevOffset = GetAimOffset();
			return;
		}

		if (__isPrevOffset != GetAimOffset() || (GetPrevControlState() != GetControlState() && GetControlState()))
		{
			__SpringArm->SetRelativeRotation(__SpringArmInitRotation);
		}

		__isPrevOffset = GetAimOffset();
		SetPrevControlState(GetControlState());
	}
}

void ASceneUnit::ViewingDirectionX(const float _InputViewRotationScale)
{
	ViewingLocalDirectionX(_InputViewRotationScale);
}

void ASceneUnit::ViewingDirectionY(const float _InputViewRotationScale)
{
	ViewingLocalDirectionY(_InputViewRotationScale);
}

inline void ASceneUnit::ViewingLocalDirectionX(const float _InputViewRotationScale)
{
	__ViewAngle = _InputViewRotationScale;

	if (!_InputViewRotationScale)
		return;

	SetAimOffset(GetAimOffset() || GetControlState() == false);

	switch (GetAimOffset())
	{
	case false:
		if (!GetActionCamLock())
			AddControllerYawInput(_InputViewRotationScale);
		break;
	case true:
		FRotator Rotation = __SpringArm->GetRelativeRotation();
		Rotation.Yaw += _InputViewRotationScale * 100.f * GetWorld()->GetDeltaSeconds();
		__SpringArm->SetRelativeRotation(Rotation);
		break;
	}
}

inline void ASceneUnit::ViewingLocalDirectionY(const float _InputViewRotationScale)
{
	bool IsLocking = !GetAimOffset() && GetActionCamLock();

	if (!_InputViewRotationScale || IsLocking)
		return;

	FRotator Rotation = __SpringArm->GetRelativeRotation();
	Rotation.Pitch -= _InputViewRotationScale * 100.f * GetWorld()->GetDeltaSeconds();

	if (GetSpringArmRotateLimitRange() && Rotation.Pitch > 85.f)
		Rotation.Pitch = 85.f;

	else if (GetSpringArmRotateLimitRange() && Rotation.Pitch < -85.f)
		Rotation.Pitch = -85.f;

	__SpringArm->SetRelativeRotation(Rotation);

	AddControllerPitchInput(_InputViewRotationScale);
}

void ASceneUnit::ViewingCharacterLookUp(const float _Scale)
{
	FRotator StartRot = GetUnitSpringArmComponent()->GetRelativeRotation();

	if (GetMovementComponent()->Velocity.Size() > 0.f)
	{
		FRotator Destination;
		Destination.Yaw = GetSpringArmInitRotation().Yaw;
		Destination.Pitch = GetSpringArmInitRotation().Pitch;

		FRotator Result = FMath::Lerp(StartRot, Destination, 2.0f * GetWorld()->GetDeltaSeconds());
		GetUnitSpringArmComponent()->SetRelativeRotation(Result);
		return;
	}

	StartRot.Yaw += _Scale * 75.f * GetWorld()->GetDeltaSeconds();
	GetUnitSpringArmComponent()->SetRelativeRotation(StartRot);
}

void ASceneUnit::Move(const float _DeltaTime)
{
	CalculateDirectionState();

	if (__MoveDirection.IsZero() || !GetMovement() || !GetControlState())
		return;

	__MoveDirection.Normalize();

	AddMovementInput(__MoveDirection, GetMovementLimitVelocity() * _DeltaTime);
	__MoveDirection.Set(0.f, 0.f, 0.f);
}

inline void ASceneUnit::SetGravity(const float _GravityScale) const
{
	UCharacterMovementComponent* MovementComponent = Cast<UCharacterMovementComponent>(this->GetMovementComponent());
	if (MovementComponent)
		MovementComponent->GravityScale = _GravityScale;
}

inline float ASceneUnit::GetGravity() const
{
	float gravityScale = 0.f;

	UCharacterMovementComponent* MovementComponent = Cast<UCharacterMovementComponent>(this->GetMovementComponent());
	if (MovementComponent)
		gravityScale = MovementComponent->GravityScale;

	return gravityScale;
}

inline float ASceneUnit::GetHeightUnittoLandscape()
{
	FHitResult OutHit;
	FVector StartLocation = GetActorLocation();
	FVector EndLocation = StartLocation - FVector(0, 0, 10000); // 충분히 아래로 내려갈 위치 설정 (10000 단위는 적절히 조정 가능)

	FCollisionQueryParams CollisionParams;
	CollisionParams.bTraceComplex = true;

	float HeightAboveGround = 0.f;

	if (GetWorld()->LineTraceSingleByChannel(OutHit, StartLocation, EndLocation, ECC_Visibility, CollisionParams))
	{
		HeightAboveGround = StartLocation.Z - OutHit.ImpactPoint.Z;
		// 여기에서 HeightAboveGround 변수를 사용하여 필요한 작업을 수행합니다.
	}
	else
	{
		// 충돌하지 않는 경우 처리할 내용
	}

	return HeightAboveGround;
}

void ASceneUnit::SmoothZoomSet()
{
	__SmoothFollow->SetSpringArmComponent(__SpringArm);
}

void ASceneUnit::SmoothZoomIn()
{
	__SmoothFollow->SmoothCameraZoom(false);
}

void ASceneUnit::SmoothZoomOut()
{
	__SmoothFollow->SmoothCameraZoom(true);
}

void ASceneUnit::IKDebugToggle()
{
	__InverseKinematicsCompoonent->SetIKDebug(!__InverseKinematicsCompoonent->GetIKDebugState());
}

void ASceneUnit::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);


	// UPhysicsMovementEventComponent 가져오기
	UPhysicsMovementEventComponent* MovementComponent = GetPhysicsMovementEventComponent();
	if (MovementComponent)
	{
		if (MovementComponent->GetPhysicsMovementEventComponentsFalling())
		{
			// Falling 상태일 때 바닥에 닿았을 때 중력을 복원
			if (HitNormal.Z > 0.5f) // 바닥과 충돌한 경우
			{
				MovementComponent->ResetGravity();
			}
		}
	}

}

// Called when the game starts or when spawned
void ASceneUnit::BeginPlay()
{
	Super::BeginPlay();

	SmoothZoomSet();
}

// Called every frame
void ASceneUnit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Move(DeltaTime);

	AimStateUpdate();
}

// Called to bind functionality to input
void ASceneUnit::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("Viewing Directional X"), this, &ASceneUnit::ViewingDirectionX);
	PlayerInputComponent->BindAxis(TEXT("Viewing Directional Y"), this, &ASceneUnit::ViewingDirectionY);
	// PlayerInputComponent->BindAxis(TEXT("Viewing Character LookUp"), this, &ASceneUnit::ViewingCharacterLookUp);

	PlayerInputComponent->BindAxis(TEXT("Step Front Rear"), this, &ASceneUnit::StepFrontRear);
	PlayerInputComponent->BindAxis(TEXT("Step Left Right"), this, &ASceneUnit::StepLeftRight);

	PlayerInputComponent->BindAxis(TEXT("Ctrl"), this, &ASceneUnit::AimOffset);


	PlayerInputComponent->BindAction(TEXT("Smooth Zoom In"), EInputEvent::IE_Pressed, this, &ASceneUnit::SmoothZoomIn);
	PlayerInputComponent->BindAction(TEXT("Smooth Zoom Out"), EInputEvent::IE_Pressed, this, &ASceneUnit::SmoothZoomOut);

	PlayerInputComponent->BindAction(TEXT("Space"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_Space);
	PlayerInputComponent->BindAction(TEXT("W"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_W);
	PlayerInputComponent->BindAction(TEXT("W"), EInputEvent::IE_Released, this, &ASceneUnit::Released_KeySlot_W);
	PlayerInputComponent->BindAction(TEXT("S"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_S);
	PlayerInputComponent->BindAction(TEXT("S"), EInputEvent::IE_Released, this, &ASceneUnit::Released_KeySlot_S);
	PlayerInputComponent->BindAction(TEXT("A"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_A);
	PlayerInputComponent->BindAction(TEXT("A"), EInputEvent::IE_Released, this, &ASceneUnit::Released_KeySlot_A);
	PlayerInputComponent->BindAction(TEXT("D"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_D);
	PlayerInputComponent->BindAction(TEXT("D"), EInputEvent::IE_Released, this, &ASceneUnit::Released_KeySlot_D);
	PlayerInputComponent->BindAction(TEXT("W"), EInputEvent::IE_DoubleClick, this, &ASceneUnit::Input_KeySlot_WW);
	PlayerInputComponent->BindAction(TEXT("S"), EInputEvent::IE_DoubleClick, this, &ASceneUnit::Input_KeySlot_SS);
	PlayerInputComponent->BindAction(TEXT("A"), EInputEvent::IE_DoubleClick, this, &ASceneUnit::Input_KeySlot_AA);
	PlayerInputComponent->BindAction(TEXT("D"), EInputEvent::IE_DoubleClick, this, &ASceneUnit::Input_KeySlot_DD);
	PlayerInputComponent->BindAction(TEXT("1"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_1);
	PlayerInputComponent->BindAction(TEXT("2"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_2);
	PlayerInputComponent->BindAction(TEXT("3"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_3);
	PlayerInputComponent->BindAction(TEXT("4"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_4);
	PlayerInputComponent->BindAction(TEXT("Q"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_Q);
	PlayerInputComponent->BindAction(TEXT("E"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_E);
	PlayerInputComponent->BindAction(TEXT("F"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_F);
	PlayerInputComponent->BindAction(TEXT("Tab"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_Tab);
	PlayerInputComponent->BindAction(TEXT("Shift"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_Shift);
	PlayerInputComponent->BindAction(TEXT("Z"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_Z);
	PlayerInputComponent->BindAction(TEXT("X"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_X);
	PlayerInputComponent->BindAction(TEXT("C"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_C);
	PlayerInputComponent->BindAction(TEXT("V"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_V);
	PlayerInputComponent->BindAction(TEXT("G"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_G);
	PlayerInputComponent->BindAction(TEXT("B"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_B);
	PlayerInputComponent->BindAction(TEXT("Left Click"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_LeftClick);
	PlayerInputComponent->BindAction(TEXT("Right Click"), EInputEvent::IE_Pressed, this, &ASceneUnit::Input_KeySlot_RightClick);

	PlayerInputComponent->BindAction("Debug", IE_Pressed, this, &ASceneUnit::IKDebugToggle);
}

