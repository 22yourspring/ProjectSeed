// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

UENUM()
enum class ELensEffectSystemPattern : uint8
{
	PerlinNoisePattern		UMETA(DisplayName = "Perlin Noise"),
	HitDamagePattern		UMETA(DisplayName = "Hit Damage"),
	SinePulsePattern		UMETA(DisplayName = "Sine Pulse"),
	Count,
};