// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "GameFramework/Character.h"
#include "../Interface/DamageableInterface.h"
#include "../SubSystem/ProjectSeedGameInstance.h"
#include "../SystemData/ClassDetailInformation.h"
#include "SceneUnitState/SystemCCEffect.h"
#include "SceneUnit.generated.h"

UENUM()
enum class EUnitDirectionState : uint8
{
	NoneMove			UMETA(DisplayName = "Non Move"),
	Forward				UMETA(DisplayName = "Forward"),
	ForwardRight		UMETA(DisplayName = "Forward Right"),
	Right				UMETA(DisplayName = "Right"),
	RearRight			UMETA(DisplayName = "Rear Right"),
	Rear				UMETA(DisplayName = "Rear"),
	RearLeft			UMETA(DisplayName = "Rear Left"),
	Left				UMETA(DisplayName = "Left"),
	ForwardLeft			UMETA(DisplayName = "Forward Left"),
};

UENUM()
enum class EUnitForwardRearState : uint8
{
	NoneFR				UMETA(DisplayName = "Non Forward Rear"),
	Forward				UMETA(DisplayName = "Forward"),
	Rear				UMETA(DisplayName = "Rear"),
};

UENUM()
enum class EUnitLeftRightState : uint8
{
	NoneLR				UMETA(DisplayName = "Non Left Right"),
	Left				UMETA(DisplayName = "Left"),
	Right				UMETA(DisplayName = "Right"),
};

DECLARE_MULTICAST_DELEGATE(FOnAttackFinished);

UCLASS()
class PROJECTSEED_API ASceneUnit : public ACharacter, public IDamageableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASceneUnit();

public:
	virtual void ApplyDamage(FVector _ImpactLocation, float _DamageAmount) override;
	virtual float TakeDamage(float _DamageAmount, FDamageEvent const& _DamageEvent, AController* _EventInstigator, AActor* _DamageCauser) override;
	virtual void DamageableAttack();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	USpringArmComponent* __SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	UCameraComponent* __InGameCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = true))
	class USmoothZoomComponent* __SmoothFollow;

private:
	//! IK_Foot Actor Component
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK_Foot", meta = (AllowPrivateAccess = true))
	class UInverseKinematicsComponent*			__InverseKinematicsCompoonent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SceneEnabledSkillSequenceComponent", meta = (AllowPrivateAccess = true))
	class USceneEnabledSkillSequenceComponent*	__SceneEnabledSkillSequenceComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SceneSkillTimeManagerComponent", meta = (AllowPrivateAccess = true))
	class USceneSkillTimeManagerComponent*		__SceneSkillTimeManagerComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PhysicsMovementEventComponent", meta = (AllowPrivateAccess = true))
	class UPhysicsMovementEventComponent*		__PhysicsMovementEventComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HitEventComponent", meta = (AllowPrivateAccess = true))
	class UHitEventComponent*					__HitEventComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SocketComponent", meta = (AllowPrivateAccess = true))
	class USocketComponent*						__SocketComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LensEffectSystemComponent", meta = (AllowPrivateAccess = true))
	class ULensEffectSystemComponent*			__LensEffectSystemComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StatusAssistComponent", meta = (AllowPrivateAccess = true))
	class UStatusAssistComponent*				__StatusAssistComponent;


public:
	FOnAttackFinished			__OnAttackFinished;
	bool						__IsMeleeAISystem;
	bool						__IsAIAttacking;

public:
	UFUNCTION()
	virtual void OnAnimationMontageEnded(UAnimMontage* _Montage, bool _interrupted);

protected:
	FVector			__MeshInitLocation = { 0.f, 0.f, 88.f };
	FRotator		__MeshInitRotation = { 0.f, -90.f, 0.f };

	FVector			__SpringArmInitLocation = { -70.f, 0.f, 170.f };
	FRotator		__SpringArmInitRotation = { 0.f, 90.f, 0.f };
	FRotator		__SpringArmPrevRotation;

	float			__ViewAngle;
	float			__LerpCameraVelocity = 7.f;

private:
	float			__SpringArmInitLength = 300.f;
	float			__SpringArmMinLength = 100.f;
	float			__SpringArmMaxLength = 800.f;

private:
	bool			__SpringArmRotateLimitRange = true;


public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetUnitSpringArmComponent() const { return __SpringArm; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetInGameCamera() const { return __InGameCamera; }

public:
	FORCEINLINE class UInverseKinematicsComponent* GetInverseKinematics() const { return __InverseKinematicsCompoonent; }
	FORCEINLINE class USceneEnabledSkillSequenceComponent* GetSceneEnabledSkillSequenceComponent() const { return __SceneEnabledSkillSequenceComponent; }
	FORCEINLINE class USceneSkillTimeManagerComponent* GetSceneSkillTimeManagerComponent() const { return __SceneSkillTimeManagerComponent; }
	FORCEINLINE class UPhysicsMovementEventComponent* GetPhysicsMovementEventComponent() const { return __PhysicsMovementEventComponent; }
	FORCEINLINE class UHitEventComponent* GetHitEventComponent() const { return __HitEventComponent; }
	FORCEINLINE class USocketComponent* GetSocketComponent() const { return __SocketComponent; }
	FORCEINLINE class ULensEffectSystemComponent* GetLensEffectSystemComponent() const { return __LensEffectSystemComponent; }
	FORCEINLINE class UStatusAssistComponent* GetStatusAssistComponent() const { return __StatusAssistComponent; }

	FORCEINLINE void SetSceneEnabledSkillSequenceComponent(USceneEnabledSkillSequenceComponent* _Component) { __SceneEnabledSkillSequenceComponent = _Component; }
	FORCEINLINE void SetSceneSkillTimeManagerComponent(USceneSkillTimeManagerComponent* _Component) { __SceneSkillTimeManagerComponent = _Component; }

protected:
	FORCEINLINE float	GetspringArmInitLength() const { return __SpringArmInitLength; }
	FORCEINLINE void	SetspringArmInitLength(const float _Value) { __SpringArmInitLength = _Value; }

	FORCEINLINE float	GetspringArmMinLength() const { return __SpringArmMinLength; }
	FORCEINLINE void	SetspringArmMinLength(const float _Value) { __SpringArmMinLength = _Value; }

	FORCEINLINE float	GetspringArmMaxLength() const { return __SpringArmMaxLength; }
	FORCEINLINE void	SetspringArmMaxLength(const float _Value) { __SpringArmMaxLength = _Value; }

private:		// Moving
	bool		__IsSetMoving = true;
	bool		__IsActionCamLock = false;

	FString			__UnitName;
	EClassInform	__ClassType;

public:
	FORCEINLINE EClassInform GetClassType() const { return __ClassType; }
	FORCEINLINE void SetClassType(const EClassInform _Type) { __ClassType = _Type; }

	FORCEINLINE FString GetUnitName() const { return __UnitName; }
	FORCEINLINE void SetUnitName(const FString _Name) { __UnitName = _Name; }

public:
	FORCEINLINE void	SetIsSetMovingState(const bool _Value) { __IsSetMoving = _Value; }
	FORCEINLINE bool	GetIsSetMovingState() const { return __IsSetMoving; }

	FORCEINLINE void	SetActionCamLock(const bool _Value) { __IsActionCamLock = _Value; }
	FORCEINLINE bool	GetActionCamLock() const { return __IsActionCamLock; }

public:
	FORCEINLINE FVector		GetMeshInitLotation() const { return __MeshInitLocation; }
	FORCEINLINE FRotator	GetMeshInitRotation() const { return __MeshInitRotation; }

	FORCEINLINE FVector		GetSpringArmInitLocation() const { return __SpringArmInitLocation; }
	FORCEINLINE FRotator	GetSpringArmInitRotation() const { return __SpringArmInitRotation; }
	FORCEINLINE FRotator	ModifySpringArmInitRotation(const FRotator _Rotation) const { return _Rotation - __SpringArmInitRotation; }

public:
	FORCEINLINE bool GetSpringArmRotateLimitRange() const { return __SpringArmRotateLimitRange; }
	FORCEINLINE void SetSpringArmRotateLimitRange(const bool _Value) { __SpringArmRotateLimitRange = _Value; }

protected:
	EUnitDirectionState			__DirectionState;
	EUnitForwardRearState		__ForwardRearState;
	EUnitLeftRightState			__LeftRightState;

	void CalculateDirectionState();
	void SetRotationMove();

public:
	FORCEINLINE float GetViewAngle() const { return __ViewAngle; }

public:
	FORCEINLINE EUnitDirectionState	GetSceneUnitDirectionState() const { return __DirectionState; }
	FORCEINLINE void	SetSceneUnitDirectionState(const EUnitDirectionState _State) { __DirectionState = _State; }

private:
	FVector			__MoveDirection;
	bool			__Movement = true;
	const float		__CurrentLimitVelocity = 300.f;


private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
		bool	__MovableState = true;

public:
	FORCEINLINE bool GetMovableState() const { return __MovableState; }
	FORCEINLINE void SetMovableState(const bool _State) { __MovableState = _State; }

public:
	FORCEINLINE FVector GetMovementDirection() const { return __MoveDirection; }
	FORCEINLINE bool GetMovement() const { return __Movement; }
	FORCEINLINE const float GetMovementLimitVelocity() const { return __CurrentLimitVelocity; }

	FORCEINLINE void SetMovementDirection(const FVector _direction) { __MoveDirection = _direction; }
	FORCEINLINE void SetMovement(const bool _Value) { __Movement = _Value; }

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
		bool						__ControlState = true;		// PlayerControl
	bool						__PrevControl = true;

	FORCEINLINE void SetControlState(const bool _State) { __ControlState = _State; }
	FORCEINLINE bool GetControlState() const { return __ControlState; }
	FORCEINLINE void SetPrevControlState(const bool _State) { __PrevControl = _State; }
	FORCEINLINE bool GetPrevControlState() const { return __PrevControl; }

protected:
	void StepFrontRear(const float _InputActionScale);
	void StepLeftRight(const float _InputActionScale);

	bool __IsAimOffset = false;
	void AimOffset(const float _Value);
	void AimStateUpdate();

public:
	FORCEINLINE bool GetAimOffset() const { return __IsAimOffset; }
	FORCEINLINE void SetAimOffset(const bool _Value) { __IsAimOffset = _Value; }

protected:
	void ViewingDirectionX(const float _InputViewRotationScale);
	void ViewingDirectionY(const float _InputViewRotationScale);

private:
	inline void ViewingLocalDirectionX(const float _InputViewRotationScale);
	inline void ViewingLocalDirectionY(const float _InputViewRotationScale);

public:
	void ViewingCharacterLookUp(const float _Scale);

protected:
	void Move(const float _DeltaTime);

private:
	bool	__MoveForward;
	bool	__MoveRear;
	bool	__MoveLeft;
	bool	__MoveRight;

public:
	FORCEINLINE bool GetInputMoveForward()	const { return __MoveForward; }
	FORCEINLINE bool GetInputMoveRear()	const { return __MoveRear; }
	FORCEINLINE bool GetInputMoveLeft()	const { return __MoveLeft; }
	FORCEINLINE bool GetInputMoveRight() const { return __MoveRight; }

public:
	FORCEINLINE bool GetInputMoveAnyKey() const { return __MoveForward || __MoveRear || __MoveLeft || __MoveRight; }

public:
	inline void SetGravity(const float _GravityScale) const;
	inline float GetGravity() const;

public:
	inline float GetHeightUnittoLandscape();

protected:
	void SmoothZoomSet();
	void SmoothZoomIn();
	void SmoothZoomOut();

protected:
	void Released_KeySlot_W() { __MoveForward = false; }
	void Released_KeySlot_S() { __MoveRear = false; }
	void Released_KeySlot_A() { __MoveLeft = false; }
	void Released_KeySlot_D() { __MoveRight = false; }

protected:
	virtual void Input_KeySlot_Space() {}
	virtual void Input_KeySlot_W() { __MoveForward = true; }
	virtual void Input_KeySlot_S() { __MoveRear = true; }
	virtual void Input_KeySlot_A() { __MoveLeft = true; }
	virtual void Input_KeySlot_D() { __MoveRight = true; }
	virtual void Input_KeySlot_WW() {}
	virtual void Input_KeySlot_SS() {}
	virtual void Input_KeySlot_AA() {}
	virtual void Input_KeySlot_DD() {}
	virtual void Input_KeySlot_1() {}
	virtual void Input_KeySlot_2() {}
	virtual void Input_KeySlot_3() {}
	virtual void Input_KeySlot_4() {}
	virtual void Input_KeySlot_Q() {}
	virtual void Input_KeySlot_E() {}
	virtual void Input_KeySlot_F() {}
	virtual void Input_KeySlot_Tab() {}
	virtual void Input_KeySlot_Shift() {}
	virtual void Input_KeySlot_Z() {}
	virtual void Input_KeySlot_X() {}
	virtual void Input_KeySlot_C() {}
	virtual void Input_KeySlot_V() {}
	virtual void Input_KeySlot_G() {}
	virtual void Input_KeySlot_B() {}
	virtual void Input_KeySlot_LeftClick() {}
	virtual void Input_KeySlot_RightClick() {}

public:
	void IKDebugToggle();

	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
