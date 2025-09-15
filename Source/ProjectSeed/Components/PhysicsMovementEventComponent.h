// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/ActorComponent.h"
#include "PhysicsMovementEventComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSEED_API UPhysicsMovementEventComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPhysicsMovementEventComponent();

public:
	void InitializedPhysicsMovement(const FVector _Vector = {}, const float _GravityScale = 0.f);

	void InitiateGravityPlummet(float _Duration);
	void InitiateLift(float _MinDuration = 0.0f, float _MaxDuration = 0.0f);

	void ResetGravity();

public:
	FORCEINLINE bool GetFrontStepDashConfirm() { return __FrontStepDashConfirm; }
	FORCEINLINE void SetFrontStepDashConfirm(bool _Value) { __FrontStepDashConfirm = _Value; }

	FORCEINLINE bool GetRearStepDashConfirm() { return __RearStepDashConfirm; }
	FORCEINLINE void SetRearStepDashConfirm(bool _Value) { __RearStepDashConfirm = _Value; }

	FORCEINLINE bool GetLeftSideStepDashConfirm() { return __LeftSideStepDashConfirm; }
	FORCEINLINE void SetLeftSideStepDashConfirm(bool _Value) { __LeftSideStepDashConfirm = _Value; }
	FORCEINLINE bool GetLeftSideStepConfirm() { return __LeftSideStepConfirm; }
	FORCEINLINE void SetLeftSideStepConfirm(bool _Value) { __LeftSideStepConfirm = _Value; }

	FORCEINLINE bool GetRightSideStepDashConfirm() { return __RightSideStepDashConfirm; }
	FORCEINLINE void SetRightSideStepDashConfirm(bool _Value) { __RightSideStepDashConfirm = _Value; }
	FORCEINLINE bool GetRightSideStepConfirm() { return __RightSideStepConfirm; }
	FORCEINLINE void SetRightSideStepConfirm(bool _Value) { __RightSideStepConfirm = _Value; }

public:
	UFUNCTION(BlueprintCallable)
	void Dash(EDashDirection _Value, float _DashDistance, float _LimitedTime);
			
private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__FrontStepDashConfirm = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__RearStepDashConfirm = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__LeftSideStepDashConfirm = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__LeftSideStepConfirm = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__RightSideStepDashConfirm = false;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	bool	__RightSideStepConfirm = false;

private:
	void	UpdateDash(float _DeltaTime);
	bool	IsDashComplete() const;

	bool	IsUpSlope() const;

public:
	FVector GetSurfaceNormal() const;
	FVector GetSurfaceLocation(FVector _Location = FVector::ZeroVector) const;
	TPair<FVector, FRotator> GetSurfaceInformation(FVector _Location = FVector::ZeroVector, AActor* _StandardPosition = nullptr) const;

	static FVector GetPlayerSurfaceLocation(AActor* _StandardPosition = nullptr, FVector _Offset = FVector::ZeroVector);

private:
	bool	__IsDashing = false;

	FVector __DashDirection;
	FVector __DashStartLocation;
	FVector __DashTargetLocation;

	float	__DashDistance;
	float	__MaxSlopeAngle = 80.f;

	float	__DashElapsedTime;
	float	__DashLimitedTime = 0.5f;

private:
	UPROPERTY()
	UCharacterMovementComponent* __CharacterMovementComponent;

	float	__OriginalGravityScale;

	bool	__PhysicsMovementEventComponentsFalling = false;
	bool	__PhysicsMovementEventComponentsLifting = false;

private:
	bool	__IsWaitingForPlummet = false;	// Random Access Lifting Cancel

private:
	FVector __TargetLiftLocation;

private:
	void EngagePlummet(float _Duration);
	void EngageLift(float _MinDuration, float _MaxDuration);

	FVector GetLiftDestination(float& _OutHeight);

private:
	FTimerHandle __PlummetTimerHandle;

private:
	float	__LerpSpeed;

private:
	void UpdateLerpPosition();

public:
	FORCEINLINE bool GetPhysicsMovementEventComponentsFalling() const { return __PhysicsMovementEventComponentsFalling; }
	FORCEINLINE bool GetPhysicsMovementEventComponentsLifting() const { return __PhysicsMovementEventComponentsLifting; }

public:
	void SchedulePlummetAfterLift();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};