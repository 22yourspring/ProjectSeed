// Fill out your copyright notice in the Description page of Project Settings.


#include "EasternCharacter.h"
#include "EasternAnimInstance.h"
#include "../../../../Components/PhysicsMovementEventComponent.h"
#include "../../../../FXSystemEffect/FXParticlePoolingSubsystem.h"
#include "../../../../FXSystemEffect/FXSystemEffect.h"

AEasternCharacter::AEasternCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void AEasternCharacter::Sprint()
{
	if (SprintConditionConfirm() == false || GetSprintAction() == false)
	{
		SetLauncedCharacter(false);
		return;
	}

	// FVector viewDirection = FRotationMatrix(Controller->GetControlRotation()).GetScaledAxis(EAxis::X);
	FVector viewDirection = GetWorld()->GetFirstPlayerController()->PlayerCameraManager->GetCameraRotation().Vector();

	if (GetMovementComponent()->IsFalling() == false)
		viewDirection.Z = viewDirection.Z < 0.f ? 0.f : viewDirection.Z;

	UE_LOG(LogTemp, Warning, TEXT("Direction Test : %f\t%f\t%f"), viewDirection.X, viewDirection.Y, viewDirection.Z);

	LaunchCharacter(viewDirection * __LaunchVelocity, false, false);

	SetLandingFinishState(false);

	SetSprintCount(GetSprintCount() - 1);
	
	UFXParticlePoolingSubsystem::GetInstance(GetWorld())->PlayFXSystemEffect(EFXSystemEffectList::Sprint, Super::GetActorLocation() + Super::GetActorForwardVector() * 100.f, viewDirection.Rotation(), Super::GetActorRotation());
	SetLauncedCharacter(true);
}

void AEasternCharacter::SprintRotationExecution()
{
	Super::SetSpringArmRotateLimitRange(false);

	FVector viewDirection = GetWorld()->GetFirstPlayerController()->PlayerCameraManager->GetCameraRotation().Vector();
	FRotator sprintRotation = GetSpringArmInitRotation() * -1.f;

	sprintRotation.Roll = viewDirection.Z * -90.f;

	GetMesh()->SetRelativeRotation(sprintRotation);
	GetUnitSpringArmComponent()->SetRelativeRotation(GetSpringArmInitRotation());
}

void AEasternCharacter::SprintRotationRelease()
{
	GetMesh()->SetRelativeRotation(GetMeshInitRotation());
	GetUnitSpringArmComponent()->SetRelativeRotation(GetSpringArmInitRotation());
}

void AEasternCharacter::Input_KeySlot_WW()
{
	//Cast<UCharacterMovementComponent>(this->GetMovementComponent())->StopMovementImmediately();

	if (GetCharacterMovement()->IsFalling())
		LaunchCharacter((GetActorForwardVector() * +1500.f + GetActorUpVector() * -150.f), false, false);

	else
		Super::GetPhysicsMovementEventComponent()->Dash(EDashDirection::Forward, 700.f, 0.5f);
}

void AEasternCharacter::Input_KeySlot_SS()
{
	if (GetCharacterMovement()->IsFalling())
		LaunchCharacter((-GetActorForwardVector() * +1500.f + GetActorUpVector() * -150.f), false, false);

	else
		Super::GetPhysicsMovementEventComponent()->Dash(EDashDirection::Rear, 700.f, 0.5f);
}

void AEasternCharacter::Input_KeySlot_AA()
{
	if (GetCharacterMovement()->IsFalling())
		LaunchCharacter((GetActorRightVector() * -1500.f + GetActorUpVector() * -150.f), false, false);

	else	
		Super::GetPhysicsMovementEventComponent()->Dash(EDashDirection::Left, 700.f, 0.5f);
}

void AEasternCharacter::Input_KeySlot_DD()
{
	if (GetCharacterMovement()->IsFalling())
		LaunchCharacter((GetActorRightVector() * +1500.f + GetActorUpVector() * -150.f), false, false);
	
	else
		Super::GetPhysicsMovementEventComponent()->Dash(EDashDirection::Right, 700.f, 0.5f);
}

void AEasternCharacter::Input_KeySlot_Shift()
{
	GetSprintAction();

	if (GetCharacterMovement()->IsFalling())
		SetSprintAction(true);
	else
		SetSprintAction(!GetSprintAction());

	Sprint();

	// Pose
	if (GetLauncedCharacter() && GetSprintAction())
	{
		Cast<UEasternAnimInstance>(GetMesh()->GetAnimInstance())->UpdateSprintPose();
		Cast<UEasternAnimInstance>(GetMesh()->GetAnimInstance())->PlaySprintBeginMontage();
	}
}

void AEasternCharacter::UpdateSprintState(float _DeltaTime)
{
	if (GetSprintAction())
	{
		GetCharacterMovement()->JumpZVelocity = __JUMP_Z_SPRINT_VELOCITY;
		GetCharacterMovement()->MaxWalkSpeed = __FORWARD_SPRINT_SPEED;
	}
	else
	{
		GetCharacterMovement()->JumpZVelocity = __JUMP_Z_NORMAL_VELOCITY;
		GetCharacterMovement()->MaxWalkSpeed = __FORWARD_NORMAL_SPEED;
	}

	if (GetMovementComponent()->IsFalling() == false)
		SetSprintCount(__SprintLimit);

	if (FVector2D HorizontalVelocity = FVector2D(GetMovementComponent()->Velocity.X, GetMovementComponent()->Velocity.Y); HorizontalVelocity.Size() <= 10.f)
		SetSprintAction(false);

	UpdateReleaseSprint(_DeltaTime);
}

void AEasternCharacter::UpdateReleaseSprint(float _DeltaTime)
{
	static float accTime = 0.f;

	if (GetSprintAction() && GetVelocity().Size() <= 1.f)
	{
		accTime += _DeltaTime;

		if (0.5f <= accTime)
		{
			SetSprintAction(false);
			accTime = 0.f;
		}
	}
	else
	{
		accTime = 0.f;
	}
}

void AEasternCharacter::BeginPlay()
{
	Super::BeginPlay();

	Cast<UEasternAnimInstance>(GetMesh()->GetAnimInstance())->SetAnimInstanceOwner(this);
}

void AEasternCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateSprintState(DeltaTime);

	// UpdateDash(DeltaTime);
}

void AEasternCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}
