// Fill out your copyright notice in the Description page of Project Settings.


#include "SystemDataInformation.h"

DEFINE_LOG_CATEGORY(SystemDataInformation);

void SystemLogMessageHelpers::PrintViewport(const FString& _Text, float _Time, const FColor& _Color)
{
	GEngine->AddOnScreenDebugMessage(-1, _Time, _Color, _Text);
}
