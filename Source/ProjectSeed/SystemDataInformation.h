// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "EngineMinimal.h"
#include "DrawDebugHelpers.h"

DECLARE_LOG_CATEGORY_EXTERN(SystemDataInformation, Log, All);

#define LOG_CALLINFO (FString(__FUNCTION__) + TEXT("__") + FString::FromInt(__LINE__) + TEXT("line"))
#define SystemLogMessage(Format, ...) UE_LOG(SystemDataInformation, Warning, TEXT("%s %s"), *LOG_CALLINFO, *FString::Printf(Format, ##__VA_ARGS__))

class PROJECTSEED_API SystemLogMessageHelpers
{
public:
	static void PrintViewport(const FString& _Text, float _Time = 1.f, const FColor& _Color = FColor::Red);
};

/**
 * 
 */

//#define STR_SWITCH_BEGIN(__key) \
//{ \
//　	static TMap<FString, int32> __SkillAnimationKeyValue; \
//　　	static bool __Init = false; \
//　　	bool Loop = true; \
//　　	while(Loop) \
//　　{ \
//　　　　int nKey = -1; \
//　　　　if(__Init) { nKey= __SkillAnimationKeyValue[__key]; Loop = false; } \
//　　　　switch(nKey) \
//　　　　{ \
//　　　　　　case -1: {
//
//#define CASE(__token)  } case __LINE__: if(!__Init) s_hm[__token] = __LINE__; else {
//#define DEFAULT()    } case 0: default: if(__Init) {
//
//#define STR_SWITCH_END()   \
//　　　　　　}      \
//　　　　}       \
//　　　　if(!__Init) __Init = true; \
//　　}        \
//}