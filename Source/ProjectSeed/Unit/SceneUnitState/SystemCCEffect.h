// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

UENUM()
enum class ESceneUnitState : uint8
{
	NonCombat			UMETA(DisplayName = "Non Combat"),
	Combat				UMETA(DisplayName = "Combat"),
	Air					UMETA(DisplayName = "Air"),
	Knockback			UMETA(DisplayName = "Knockback"),
	Meditation			UMETA(DisplayName = "Levitation"),
	Die					UMETA(DisplayName = "Die"),
	Subdue				UMETA(DisplayName = "Subdue"),
	Subdued				UMETA(DisplayName = "Subdued"),
	Down				UMETA(DisplayName = "Down"),
	Groggy				UMETA(DisplayName = "Groggy"),
	Stun				UMETA(DisplayName = "Stun"),
	Count,
};

UENUM(BlueprintType)
enum class EDashDirection : uint8
{
	Forward				UMETA(DisplayName = "Forward"),
	Rear				UMETA(DisplayName = "Rear"),
	Right				UMETA(DisplayName = "Right"),
	Left				UMETA(DisplayName = "Left"),
};

UENUM()
enum class EFeedBackAnimationList : uint8
{
	Down				UMETA(DisplayName = "Down"),
	Groggy				UMETA(DisplayName = "Groggy"),
	Knockback			UMETA(DisplayName = "Knockback"),
	MidAir				UMETA(DisplayName = "MidAir"),
	Stun				UMETA(DisplayName = "Stun"),
	Damage				UMETA(DisplayName = "Damage"),
	BossKnockback		UMETA(DisplayName = "BossKnockback"),
	TripleKick			UMETA(DisplayName = "TripleKick"),
	ViolencePunch		UMETA(DisplayName = "ViolencePunch"),
	Subdue				UMETA(DisplayName = "Subdue"),
	SubdueMultiHit		UMETA(DisplayName = "SubdueMultiHit"),
	SubdueFinish		UMETA(DisplayName = "SubdueFinish"),
	Armbar				UMETA(DisplayName = "Armbar"),
	Choke				UMETA(DisplayName = "BiyeonBlade"),
	PopupAir			UMETA(DisplayName = "PopupAir"),
	Dead				UMETA(DisplayName = "Dead"),
	Capture				UMETA(DisplayName = "Capture"),
	Ascension			UMETA(DisplayName = "Ascension"),
	Crash				UMETA(DisplayName = "Crash"),
	AerialKick			UMETA(DisplayName = "AerialKick"),
	SkyKick				UMETA(DisplayName = "SkyKick"),
};