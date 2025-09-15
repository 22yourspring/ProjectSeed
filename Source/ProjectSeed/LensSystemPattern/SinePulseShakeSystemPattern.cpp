// Fill out your copyright notice in the Description page of Project Settings.


#include "SinePulseShakeSystemPattern.h"

USinePulseShakeSystemPattern::USinePulseShakeSystemPattern()
{
	SinePulseRandomMake();

	// Ensure only one instance of this shake can be active at a time
	bSingleInstance = true;
}

void USinePulseShakeSystemPattern::SinePulseRandomMake()
{
	OscillationDuration = 1.5f + FMath::FRandRange(0.0f, 2.0f);
	OscillationBlendInTime = 0.5f + FMath::FRandRange(0.0f, 1.0f);
	OscillationBlendOutTime = 0.5f + FMath::FRandRange(0.0f, 1.0f);

	RotOscillation.Pitch.Amplitude = FMath::FRandRange(2.0f, 7.0f);
	RotOscillation.Pitch.Frequency = FMath::FRandRange(5.0f, 15.0f);

	RotOscillation.Yaw.Amplitude = FMath::FRandRange(2.0f, 6.0f);
	RotOscillation.Yaw.Frequency = FMath::FRandRange(5.0f, 12.0f);

	RotOscillation.Roll.Amplitude = FMath::FRandRange(1.0f, 5.0f);
	RotOscillation.Roll.Frequency = FMath::FRandRange(3.0f, 10.0f);

	LocOscillation.X.Amplitude = FMath::FRandRange(15.0f, 30.0f);
	LocOscillation.X.Frequency = FMath::FRandRange(30.0f, 60.0f);

	LocOscillation.Y.Amplitude = FMath::FRandRange(15.0f, 30.0f);
	LocOscillation.Y.Frequency = FMath::FRandRange(15.0f, 40.0f);

	LocOscillation.Z.Amplitude = FMath::FRandRange(10.0f, 20.0f);
	LocOscillation.Z.Frequency = FMath::FRandRange(15.0f, 35.0f);

	// Optionally adjust initial offsets
	LocOscillation.X.InitialOffset = EInitialOscillatorOffset::EOO_OffsetZero;
	LocOscillation.Y.InitialOffset = EInitialOscillatorOffset::EOO_OffsetZero;
	LocOscillation.Z.InitialOffset = EInitialOscillatorOffset::EOO_OffsetZero;
}