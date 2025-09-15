// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SmoothZoomComponent.generated.h"


DECLARE_LOG_CATEGORY_EXTERN(ZoomLog, Log, All);

UCLASS( ClassGroup=(Camera), meta=(BlueprintSpawnableComponent) )
class SMOOTHZOOM_API USmoothZoomComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USmoothZoomComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float _DeltaTime, ELevelTick _TickType, FActorComponentTickFunction* _ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Camera|Zoom")
	void SetSpringArmComponent(UPARAM(ref)class USpringArmComponent* _AssignedSpringArm);

	/* TargetArmLength Units that will be subtracted or added*/
	UFUNCTION(BlueprintCallable, Category = "Camera|Zoom")
	void SmoothCameraZoom(bool _bZoomOut);

	/* Sets the Minimum Target Arm Length */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera Zoom")
	float __MinTargetLength;

	/* Sets the Maximum Target Arm Length*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera Zoom")
	float __MaxTargetLength;

	/* Determines the number of units are added or subtracted from the target arm length*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera Zoom")
	float __ZoomUnits;

	/*How smooth the zoom will be (Higher less smooth, lower more smooth*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera Zoom")
	float __ZoomSmoothness;

	/* If checked, will display debug information in the log window*/
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera Zoom")
	bool __bDebug;

	/* Current Version Number */
	UPROPERTY(VisibleDefaultsOnly, Category = "Camera Zoom")
	float __CurrentVersion;

private:

	void SmoothZoomLog();
	float __DesiredArmLength;
	class USpringArmComponent* __SpringArm;
		
};
