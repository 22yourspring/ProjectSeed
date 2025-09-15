// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

UENUM(BlueprintType)
enum class EWhiteDragonAnimationList : uint8
{
	// Ground
	Ground_Summons						UMETA(DisplayName = "Ground_Summons"),
	Ground_AnnihilationCancel1			UMETA(DisplayName = "Ground_AnnihilationCancel1"),
	Ground_AnnihilationCancel2			UMETA(DisplayName = "Ground_AnnihilationCancel2"),
	
	Ground_Attack_RotatingClaw			UMETA(DisplayName = "Ground_Attack_RotatingClaw"),
	Ground_Attack_Bite					UMETA(DisplayName = "Ground_Attack_Bite"),
	Ground_Attack_Claw1					UMETA(DisplayName = "Ground_Attack_Claw1"),
	Ground_Attack_Claw2					UMETA(DisplayName = "Ground_Attack_Claw2"),
	Ground_Attack_RotatingTail			UMETA(DisplayName = "Ground_Attack_RotatingTail"),
	Ground_Attack_Tail					UMETA(DisplayName = "Ground_Attack_Tail"),
	Ground_Attack_RotatingBuff			UMETA(DisplayName = "Ground_Attack_RotatingBuff"),
	Ground_Attack_OverTail1				UMETA(DisplayName = "Ground_Attack_OverTail1"),
	Ground_Attack_OverTail2				UMETA(DisplayName = "Ground_Attack_OverTail2"),
	Ground_Attack_OverTail3				UMETA(DisplayName = "Ground_Attack_OverTail3"),
	Ground_Attack_UnderBreath			UMETA(DisplayName = "Ground_Attack_UnderBreath"),
	Ground_Attack_PearAndDash			UMETA(DisplayName = "Ground_Attack_PearAndDash"),
	Ground_Attack_Claw2Shot1			UMETA(DisplayName = "Ground_Attack_Claw2Shot1"),
	Ground_Attack_Claw2Shot2			UMETA(DisplayName = "Ground_Attack_Claw2Shot2"),
	Ground_Attack_PearLifting			UMETA(DisplayName = "Ground_Attack_PearLifting"),

	Ground_Attack_AttackAndTurnBack1	UMETA(DisplayName = "Ground_Attack_AttackAndTurnBack1"),
	Ground_Attack_AttackAndTurnBack2	UMETA(DisplayName = "Ground_Attack_AttackAndTurnBack2"),

	Ground_CC_Down1						UMETA(DisplayName = "Ground_CC_Down1"),
	Ground_CC_Down2						UMETA(DisplayName = "Ground_CC_Down2"),

	Ground_CC_Knockback					UMETA(DisplayName = "Ground_CC_Knockback"),

	Ground_CancelAttackClawRight		UMETA(DisplayName = "Ground_CancelAttackClawRight"),
	Ground_CancelAttackClawLeft			UMETA(DisplayName = "Ground_CancelAttackClawLeft"),

	Ground_Die							UMETA(DisplayName = "Ground_Die"),

	Ground_Idle							UMETA(DisplayName = "Ground_Idle"),

	Ground_Move1						UMETA(DisplayName = "Ground_Move1"),
	Ground_Move2						UMETA(DisplayName = "Ground_Move2"),
	Ground_Move3						UMETA(DisplayName = "Ground_Move3"),
	Ground_Move4						UMETA(DisplayName = "Ground_Move4"),

	Ground_RangeAttack1					UMETA(DisplayName = "Ground_RangeAttack1"),
	Ground_RangeAttack2					UMETA(DisplayName = "Ground_RangeAttack2"),
	Ground_RangeAttack3					UMETA(DisplayName = "Ground_RangeAttack3"),
	Ground_RangeAttack4					UMETA(DisplayName = "Ground_RangeAttack4"),
	Ground_RangeAttack5					UMETA(DisplayName = "Ground_RangeAttack5"),
	Ground_RangeAttack6					UMETA(DisplayName = "Ground_RangeAttack6"),

	Ground_ShoutPear					UMETA(DisplayName = "Ground_ShoutPear"),
	
	Ground_StepBack1					UMETA(DisplayName = "Ground_StepBack1"),
	Ground_StepBack2					UMETA(DisplayName = "Ground_StepBack2"),

	Ground_StepLeftSide1				UMETA(DisplayName = "Ground_StepLeftSide1"),
	Ground_StepLeftSide2				UMETA(DisplayName = "Ground_StepLeftSide2"),

	Ground_StepRightSide1				UMETA(DisplayName = "Ground_StepRightSide1"),
	Ground_StepRightSide2				UMETA(DisplayName = "Ground_StepRightSide2"),

	Ground_StepTurnBack1				UMETA(DisplayName = "Ground_StepTurnBack1"),
	Ground_StepTurnBack2				UMETA(DisplayName = "Ground_StepTurnBack2"),

	Ground_ToAir_Ascension1				UMETA(DisplayName = "Ground_ToAir_Ascension1"),
	Ground_ToAir_Ascension2				UMETA(DisplayName = "Ground_ToAir_Ascension2"),
	Ground_ToAir_Ascension3				UMETA(DisplayName = "Ground_ToAir_Ascension3"),
	Ground_ToAir_Ascension4				UMETA(DisplayName = "Ground_ToAir_Ascension4"),

	Ground_RotateTurnLeftAttack			UMETA(DisplayName = "Ground_RotateTurnLeftAttack"),
	Ground_RotateTurnRightAttack		UMETA(DisplayName = "Ground_RotateTurnRightAttack"),

	Ground_RotateTurnPivotAttack1		UMETA(DisplayName = "Ground_RotateTurnPivotAttack1"),
	Ground_RotateTurnPivotAttack2		UMETA(DisplayName = "Ground_RotateTurnPivotAttack2"),

	// Air
	Air_Die								UMETA(DisplayName = "Air_Die"),

	Air_Idle							UMETA(DisplayName = "Air_Idle"),

	Air_AreaBreath1						UMETA(DisplayName = "Air_AreaBreath1"),
	Air_AreaBreath2						UMETA(DisplayName = "Air_AreaBreath2"),
	Air_AreaBreath3						UMETA(DisplayName = "Air_AreaBreath3"),

	Air_Pear1							UMETA(DisplayName = "Air_Pear1"),
	Air_Pear2							UMETA(DisplayName = "Air_Pear2"),

	Air_ToGroundAttack1					UMETA(DisplayName = "Air_ToGroundAttack1"),
	Air_ToGroundAttack2					UMETA(DisplayName = "Air_ToGroundAttack2"),
	Air_ToGroundAttack3					UMETA(DisplayName = "Air_ToGroundAttack3"),


	// Anim Montage
	Air_AreaBreathUU					UMETA(DisplayName = "Air_AreaBreathUU"),
	Ground_BreakAnnihilation1DD			UMETA(DisplayName = "Ground_BreakAnnihilation1DD"),
	
	Ground_BreakAnnihilation2DD			UMETA(DisplayName = "Ground_BreakAnnihilation2DD"),
	Ground_Breath2ShotDD				UMETA(DisplayName = "Ground_Breath2ShotDD"),
	Ground_CCDownAndBreathDD			UMETA(DisplayName = "Ground_CCDownAndBreathDD"),
	Ground_ClawAttackDD					UMETA(DisplayName = "Ground_ClawAttackDD"),
	Ground_DescentDD					UMETA(DisplayName = "Ground_DescentDD"),

	Ground_Patrol_TransitionRotDD		UMETA(DisplayName = "Ground_Patrol_TransitionRotDD"),
	Ground_PearAndAscensionDU			UMETA(DisplayName = "Ground_PearAndAscensionDU"),
	Ground_PearAndDashDD				UMETA(DisplayName = "Ground_PearAndDashDD"),
	Air_PearUU							UMETA(DisplayName = "Air_PearUU"),
	Air_SkyDashUD						UMETA(DisplayName = "Air_SkyDashUD"),
	Ground_TailAttackDD					UMETA(DisplayName = "Ground_TailAttackDD"),
	Ground_TargetBreathDD				UMETA(DisplayName = "Ground_TargetBreathDD"),

	Count
};