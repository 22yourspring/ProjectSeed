// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "../SystemDataInformation.h"
#include "Components/ActorComponent.h"
#include "InverseKinematicsComponent.generated.h"

//! Line Trace info struct
typedef struct F__IK_TraceInfo
{
	float	fOffset;
	FVector pImpactLocation;
};

//! IK Anim Instance Value struct
USTRUCT(Atomic, BlueprintType)
struct F__IK_AnimationValue
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float		m_fEffectorLocation_Left;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float		m_fEffectorLocation_Right;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator	m_pFootRotation_Left;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator	m_pFootRotation_Right;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float		m_fHipOffset;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSEED_API UInverseKinematicsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInverseKinematicsComponent();

private:
	class ASceneUnit* __Character;

private:
	//! Owner Characters capsule height
	float	__IKCapsuleHalfHeight;

	//! IK Anim Instance Value struct
	F__IK_AnimationValue	__IKAnimValuse;

	//! IK Active state
	bool	__Active = false;
	float	__DeltaTime = 0.0f;

public:
	//! Default Values

	//! Left foot bone name
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK Values Socket")
	FName __IKSocketName_LeftFoot;
	//! Right foot bone name
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK Values Socket")
	FName __IKSocketName_RightFoot;

	//! Distance between the floor and the foot
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK Values")
	float __IKAdjustOffset;

	//! Max Linetrace distance
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK Values")
	float __IKTraceDistance;

	//! Hip(pelvis) move speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK Values")
	float __IKHipsInterpSpeed;

	//! Leg joing move speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK Values")
	float __IKFeetInterpSpeed;

	//! Enable debug mode
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IK Debug")
	bool __Debug = true;

public:
	//! Get foot line trace info
	F__IK_TraceInfo IK_FootTrace(float _TraceDistance, FName _Socket);

public:
	//! Set foot bone name from skeletalmesh
	void Set_IKSocketName(FString _SocName_LeftFoot, FString _SocName_RightFoot);

	//! Reset IK State
	void IK_ResetVars();

	//! Set IK Active state
	void SetIKActive(bool _Active);

	//! Set IK Debug state
	void SetIKDebug(bool _Active);

private:
	//! IK process update
	void IK_Update(float _DeltaTime);

	//! IK Debug mode update
	void IK_Debug();

	//! process IK Foot,leg Z Offset
	void IK_Update_Offset(float _DeltaTime, float _TargetValue, float* _EffectorValue, float _InterpSpeed);

	//! Process IK Foot rotation from ground normal
	void IK_Update_Rotation(float _DeltaTime, FRotator _TargetValue, FRotator* _FootRotatorValue, float _InterpSpeed);

	//! Process IK characters capsule component Z Offset
	void IK_Update_CapsuleHalfHeight(float _DeltaTime, float _HipsShifts, bool _ResetDefault);

	//! Get ground normal
	FRotator NormalToRotator(FVector _Vector);

	//! Check owner character is moving
	inline bool isMoving();

public:
	FORCEINLINE F__IK_AnimationValue GetIKAnimationValue() { return __IKAnimValuse; }
	FORCEINLINE bool GetIKDebugState() { return __Debug; }

public:
	// Called when the game starts
	virtual void BeginPlay() override;

	// Called when the game end
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;		
};
