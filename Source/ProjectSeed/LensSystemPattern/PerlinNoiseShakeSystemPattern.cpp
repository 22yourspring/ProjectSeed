// Fill out your copyright notice in the Description page of Project Settings.


#include "PerlinNoiseShakeSystemPattern.h"

UPerlinNoiseShakeSystemPattern::UPerlinNoiseShakeSystemPattern()
{
	PerlinNoiseRandomMake();

	// Ensure only one instance of this shake can be active at a time
	bSingleInstance = true;
}

void UPerlinNoiseShakeSystemPattern::PerlinNoiseRandomMake()
{
	OscillationDuration = 0.5f + FMath::FRandRange(0.0f, 0.5f);			
	OscillationBlendInTime = 0.2f + FMath::FRandRange(0.0f, 0.2f);		
	OscillationBlendOutTime = 0.2f + FMath::FRandRange(0.0f, 0.2f);		

	RotOscillation.Pitch.Amplitude = FMath::FRandRange(1.0f, 3.0f);
	RotOscillation.Pitch.Frequency = FMath::FRandRange(10.0f, 20.0f);

	RotOscillation.Yaw.Amplitude = FMath::FRandRange(1.0f, 3.0f);
	RotOscillation.Yaw.Frequency = FMath::FRandRange(10.0f, 20.0f);

	RotOscillation.Roll.Amplitude = FMath::FRandRange(0.5f, 2.0f);
	RotOscillation.Roll.Frequency = FMath::FRandRange(5.0f, 15.0f);

	LocOscillation.X.Amplitude = FMath::FRandRange(5.0f, 10.0f);
	LocOscillation.X.Frequency = FMath::FRandRange(20.0f, 40.0f);

	LocOscillation.Y.Amplitude = FMath::FRandRange(5.0f, 10.0f);
	LocOscillation.Y.Frequency = FMath::FRandRange(10.0f, 30.0f);

	LocOscillation.Z.Amplitude = FMath::FRandRange(3.0f, 7.0f);
	LocOscillation.Z.Frequency = FMath::FRandRange(10.0f, 25.0f);

	LocOscillation.X.InitialOffset = EInitialOscillatorOffset::EOO_OffsetZero;
	LocOscillation.Y.InitialOffset = EInitialOscillatorOffset::EOO_OffsetZero;
	LocOscillation.Z.InitialOffset = EInitialOscillatorOffset::EOO_OffsetZero;
}