// Fill out your copyright notice in the Description page of Project Settings.


#include "SystemHelpers.h"

std::tuple<FVector, FRotator, bool> ProjectileMovementHelpers::ProjectileOutlook(UCameraComponent* _InGameCamera, AActor* _Actor, bool _Slope)
{
	// 카메라의 세로 방향 각도
	FRotator CameraRotation = _InGameCamera->GetComponentRotation();

	// 플레이어의 가로 방향 각도
	FRotator PlayerRotation = _Actor->GetActorRotation();

	// 프로젝타일의 위치를 설정
	FVector ProjectileLocation = _Actor->GetActorLocation() + CameraRotation.Vector();

	// 세로 방향은 카메라의 Pitch를 사용하고,
	// 가로 방향은 플레이어의 Yaw를 사용
	FRotator ProjectileOutlook = FRotator(
		CameraRotation.Pitch,				// 카메라의 Pitch를 사용하여 세로 방향을 설정
		PlayerRotation.Yaw,					// 플레이어의 Yaw를 사용하여 가로 방향을 설정
		0.f									// Roll은 0으로 설정 (필요시 조정 가능)
	);

	return std::tuple<FVector, FRotator, bool>(ProjectileLocation, ProjectileOutlook, _Slope);
}

std::tuple<FVector, FRotator, bool> ProjectileMovementHelpers::ProjectileFacade(UCameraComponent* _InGameCamera, AActor* _Actor, bool _Slope)
{
	FRotator ActorRotation = _Actor->GetActorRotation();

	FVector ProjectileLocation = _Actor->GetActorLocation() + ActorRotation.Vector();
	ProjectileLocation.Z += 150.0f;

	// 프로젝타일의 방향을 설정
	// 세로 방향은 Actor의 Pitch를 사용,
	// 가로 방향은 Actor의 Yaw를 사용.
	FRotator ProjectileOutlook = FRotator(
		ActorRotation.Pitch,    // Actor의 Pitch를 사용하여 세로 방향을 설정
		ActorRotation.Yaw,      // Actor의 Yaw를 사용하여 가로 방향을 설정
		0.f                     // Roll은 0으로 설정 (필요시 조정 가능)
	);

	return std::tuple<FVector, FRotator, bool>(ProjectileLocation, ProjectileOutlook, _Slope);
}