// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

UENUM(BlueprintType)
enum class EClassInform : uint8
{
	Unknown,
	BladeMaster			UMETA(DisplayName = "검사"),
	KungfuFighter		UMETA(DisplayName = "권사"),
};

UENUM(BlueprintType)
enum class EBladeMasterCombatStancePosition : uint8
{
	StandardPosition		UMETA(DisplayName = "검술세"),
	HidebladePosition		UMETA(DisplayName = "발도세"),
};

UENUM()
enum class EBladeMasterAnimationList : uint8
{
	// 1
	BlockingStandard		UMETA(DisplayName = "막기"),
	LegSlash				UMETA(DisplayName = "다리베기"),

	// 2
	RushStandard			UMETA(DisplayName = "돌진"),
	RushStandardFinish,
	RushHideblade			UMETA(DisplayName = "습격"),
	RushHidebladeFinish,

	// 3
	TurningStrike			UMETA(DisplayName = "하단베기"),
	SixComboSlash			UMETA(DisplayName = "오연베기"),
	SixComboSlashFinish,
	CounterSlash			UMETA(DisplayName = "받아치기"),

	// 4
	MachSlash				UMETA(DisplayName = "번개베기"),
	DownBlocking			UMETA(DisplayName = "누워막기"),

	// Left Click
	SequenceAttack			UMETA(DisplayName = "연계공격"),
	SequenceAttack0,
	SequenceAttack1,
	SequenceAttack2,

	Hack					UMETA(DisplayName = "회전베기"),
	HackFinish,
	TakeWing				UMETA(DisplayName = "비상"),
	Ascension				UMETA(DisplayName = "승천"),
	Batto					UMETA(DisplayName = "발도"),
	BodyBladeUnity			UMETA(DisplayName = "신검합일"),
	BodyBladeUnityFinish,

	// Right Click
	Stab					UMETA(DisplayName = "찌르기"),
	MidAirFiveComboSlash	UMETA(DisplayName = "천무"),
	Crash					UMETA(DisplayName = "추락"),
	LightningSmash			UMETA(DisplayName = "번개찍기"),
	LightningSmashFinish,
	VitalSlash				UMETA(DisplayName = "급소베기"),

	// Q
	CounterAttack_L			UMETA(DisplayName = "역공"),

	// E
	CounterAttack_R			UMETA(DisplayName = "역습"),

	// F
	UpperSlash				UMETA(DisplayName = "올려베기"),
	BlockingHideblade		UMETA(DisplayName = "격검"),
	AuhgumShield			UMETA(DisplayName = "어검보호"),
	BreakDragonAnnihilation	UMETA(DisplayName = "쇄룡섬"),

	BackwardRoll			UMETA(DisplayName = "뒤구르기"),

	// Tab
	Escape					UMETA(DisplayName = "탈출"),
	FullMoonSlash			UMETA(DisplayName = "만월베기"),

	// S
	DropDown				UMETA(DisplayName = "강하"),

	// WW
	ForwardStep				UMETA(DisplayName = "전방이동"),

	// SS
	BackStep				UMETA(DisplayName = "후방이동"),

	// AA
	LeftStep				UMETA(DisplayName = "좌측이동"),
	LeftStepDash			UMETA(DisplayName = "좌측대시"),

	// DD
	RightStep				UMETA(DisplayName = "우측이동"),
	RightStepDash			UMETA(DisplayName = "우측대시"),

	// Z
	SoulBlast				UMETA(DisplayName = "폭검령"),
	GroundSplit				UMETA(DisplayName = "대지가르기"),
	FlyingSwallowSword		UMETA(DisplayName = "비연검"),

	// X
	FrontKick				UMETA(DisplayName = "앞차기"),
	GuardSoulBlade			UMETA(DisplayName = "보호령"),
	DisturbSoulBlade		UMETA(DisplayName = "어검연속베기"),

	// C
	ShoulderCharge			UMETA(DisplayName = "어깨치기"),
	WindyMoonSlash			UMETA(DisplayName = "풍월도"),
	WindyMoonSlashFinish,
	SoulStunLight			UMETA(DisplayName = "뇌령"),

	// V
	RotateSoulBlade			UMETA(DisplayName = "회천령"),
	DiffusionSoul			UMETA(DisplayName = "어검발산"),
	DiffusionSoulFinish,
	Pierce					UMETA(DisplayName = "일섬"),

	// G
	Igiauhgum				UMETA(DisplayName = "이기어검"),

	// B
	YuSeongAnnihilation		UMETA(DisplayName = "유성섬"),

	NonCombatSwitchMontage,

	Count
};

UENUM()
enum class EKungfuFighterAnimationList : uint8
{
	// 1
	CounterAttack			UMETA(DisplayName = "반격"),
	CounterAttackFinish,
	Windmill				UMETA(DisplayName = "회전차기"),
	HeadButting				UMETA(DisplayName = "박치기"),

	// 2
	WindKick				UMETA(DisplayName = "풍령각"),
	DownCounter				UMETA(DisplayName = "반달차기"),
	Fist					UMETA(DisplayName = "묵사발"),

	// 3
	LowKick					UMETA(DisplayName = "다리걸기"),
	Choke					UMETA(DisplayName = "조르기"),

	// 4
	HeavyPunch				UMETA(DisplayName = "붕권"),
	SideSpinKick			UMETA(DisplayName = "돌려차기"),
	Armbar					UMETA(DisplayName = "팔꺽기"),

	// Left Click
	SequenceAttack			UMETA(DisplayName = "연계공격"),
	SequenceAttack0,
	SequenceAttack1,
	SequenceAttack2,
	MultiHitKick			UMETA(DisplayName = "백열각"),

	SubdueMultiHit			UMETA(DisplayName = "연타"),
	DashUpper				UMETA(DisplayName = "진격권"),
	DragonKick				UMETA(DisplayName = "비염각"),
	AerialKick				UMETA(DisplayName = "공중차기"),
	SkyKick					UMETA(DisplayName = "공중찍기"),

	// Right Click
	DragonFist				UMETA(DisplayName = "용권"),
	RedDragonFist			UMETA(DisplayName = "적룡권"),
	DigStep					UMETA(DisplayName = "전질보"),
	UpperKick				UMETA(DisplayName = "올려차기"),
	AirMartialDance			UMETA(DisplayName = "공중권무"),
	TripleKick				UMETA(DisplayName = "삼연각"),

	// Q
	SideStepLeft			UMETA(DisplayName = "횡이동"),

	// E
	SideStepRight			UMETA(DisplayName = "파고들기"),

	// F
	ReSkyKick				UMETA(DisplayName = "회천각"),
	FinalAttack				UMETA(DisplayName = "멸산고"),
	CrushBlow				UMETA(DisplayName = "맹호격"),
	AbdomenAttack			UMETA(DisplayName = "강타"),
	FrozenFist				UMETA(DisplayName = "빙백신장"),

	BackwardRoll			UMETA(DisplayName = "뒤구르기"),

	// Tab
	DarkSoulWave			UMETA(DisplayName = "대지파동"),
	OpenGate				UMETA(DisplayName = "개문"),
	Subdue					UMETA(DisplayName = "제압"),
	FlySubdue				UMETA(DisplayName = "공중제압"),
	SubduingFinish,
	Assault					UMETA(DisplayName = "강습"),
	JumpAttack				UMETA(DisplayName = "뛰어찍기"),
	Escape					UMETA(DisplayName = "탈출"),

	// S
	DropDown				UMETA(DisplayName = "강하"),

	// WW
	ForwardStep				UMETA(DisplayName = "전방이동"),

	// SS
	BackStep				UMETA(DisplayName = "후방이동"),

	// AA
	LeftStep				UMETA(DisplayName = "좌측이동"),
	LeftStepDash			UMETA(DisplayName = "좌측대시"),

	// DD
	RightStep				UMETA(DisplayName = "우측이동"),
	RightStepDash			UMETA(DisplayName = "우측대시"),

	// Z
	AscentDragonKick		UMETA(DisplayName = "승룡각"),

	// X
	BurstAbdomen			UMETA(DisplayName = "용호포"),
	ViolencePunch			UMETA(DisplayName = "점혈"),

	// C
	MartialDance			UMETA(DisplayName = "권무"),
	CrashEnergy				UMETA(DisplayName = "무애각"),

	// V
	CrushGround				UMETA(DisplayName = "산사태"),

	// G
	PaJinMu					UMETA(DisplayName = "파진무"),

	// B
	YeomHwangPo				UMETA(DisplayName = "염황포"),

	NonCombatSwitchMontage,

	Count
};


UENUM(BlueprintType)
enum class EFXSystemEffectList : uint8
{
	// Common
	None,

	Sprint,

	DashDust,
	ProjectileDust,

	// BladeMaster
		// 1
	BlockingStandard		UMETA(DisplayName = "막기"),
	LegSlash				UMETA(DisplayName = "다리베기"),

	// 2
	RushStandard			UMETA(DisplayName = "돌진"),
	RushStandardFinish,
	RushHideblade			UMETA(DisplayName = "습격"),
	RushHidebladeFinish,

	// 3
	TurningStrike			UMETA(DisplayName = "하단베기"),
	SixComboSlash			UMETA(DisplayName = "오연베기"),
	SixComboSlashFinish,
	CounterSlash			UMETA(DisplayName = "받아치기"),

	// 4
	MachSlash				UMETA(DisplayName = "번개베기"),
	CastingMachSlash,
	DownBlocking			UMETA(DisplayName = "누워막기"),

	// Left Click
	BM_SequenceAttack		UMETA(DisplayName = "연계공격"),
	BM_SequenceAttack0,
	BM_SequenceAttack1,
	BM_SequenceAttack2,

	Hack					UMETA(DisplayName = "회전베기"),
	HackFinish,
	TakeWing				UMETA(DisplayName = "비상"),
	Ascension				UMETA(DisplayName = "승천"),
	Batto					UMETA(DisplayName = "발도"),
	CastingBatto,
	BodyBladeUnity			UMETA(DisplayName = "신검합일"),
	BodyBladeUnityFinish,

	// Right Click
	Stab					UMETA(DisplayName = "찌르기"),
	MidAirFiveComboSlash	UMETA(DisplayName = "천무"),
	Crash					UMETA(DisplayName = "추락"),
	LightningSmash			UMETA(DisplayName = "번개찍기"),
	LightningSmashFinish,
	VitalSlash				UMETA(DisplayName = "급소베기"),

	// Q
	CounterAttack_L			UMETA(DisplayName = "역공"),

	// E
	CounterAttack_R			UMETA(DisplayName = "역습"),

	// F
	UpperSlash				UMETA(DisplayName = "올려베기"),
	BlockingHideblade		UMETA(DisplayName = "격검"),
	AuhgumShield			UMETA(DisplayName = "어검보호"),
	BreakDragonAnnihilation	UMETA(DisplayName = "쇄룡섬"),

	BackwardRoll			UMETA(DisplayName = "뒤구르기"),

	// Tab
	Escape					UMETA(DisplayName = "탈출"),
	FullMoonSlash			UMETA(DisplayName = "만월베기"),

	// S
	DropDown				UMETA(DisplayName = "강하"),

	// WW
	ForwardStep				UMETA(DisplayName = "전방이동"),

	// SS
	BackStep				UMETA(DisplayName = "후방이동"),

	// AA
	LeftStep				UMETA(DisplayName = "좌측이동"),
	LeftStepDash			UMETA(DisplayName = "좌측대시"),

	// DD
	RightStep				UMETA(DisplayName = "우측이동"),
	RightStepDash			UMETA(DisplayName = "우측대시"),

	// Z
	SoulBlast				UMETA(DisplayName = "폭검령"),
	CastingSoulBlast,
	GroundSplit				UMETA(DisplayName = "대지가르기"),
	CastingGroundSplit,
	FlyingSwallowSword		UMETA(DisplayName = "비연검"),

	// X
	FrontKick				UMETA(DisplayName = "앞차기"),
	GuardSoulBlade			UMETA(DisplayName = "보호령"),
	DisturbSoulBlade		UMETA(DisplayName = "어검연속베기"),
	CastingDisturbSoulBlade,

	// C
	ShoulderCharge			UMETA(DisplayName = "어깨치기"),
	WindyMoonSlash			UMETA(DisplayName = "풍월도"),
	WindyMoonSlashFinish,
	SoulStunLight			UMETA(DisplayName = "뇌령"),

	// V
	RotateSoulBlade			UMETA(DisplayName = "회천령"),
	DiffusionSoul			UMETA(DisplayName = "어검발산"),
	DiffusionSoulFinish,
	Pierce					UMETA(DisplayName = "일섬"),

	// G
	Igiauhgum				UMETA(DisplayName = "이기어검"),

	// B
	YuSeongAnnihilation		UMETA(DisplayName = "유성섬"),


	// KungfuFighter
	CounterAttack			UMETA(DisplayName = "반격"),
	CastingCounterAttack,
	CounterAttackFinish,
	Windmill				UMETA(DisplayName = "회전차기"),
	HeadButting				UMETA(DisplayName = "박치기"),

	// 2
	WindKick				UMETA(DisplayName = "풍령각"),
	DownCounter				UMETA(DisplayName = "반달차기"),
	Fist					UMETA(DisplayName = "묵사발"),

	// 3
	LowKick					UMETA(DisplayName = "다리걸기"),
	Choke					UMETA(DisplayName = "조르기"),

	// 4
	HeavyPunch				UMETA(DisplayName = "붕권"),
	CastingHeavyPunch,
	SideSpinKick			UMETA(DisplayName = "돌려차기"),
	Armbar					UMETA(DisplayName = "팔꺽기"),

	// Left Click
	KF_SequenceAttack		UMETA(DisplayName = "연계공격"),
	KF_SequenceAttack0,
	KF_SequenceAttack1,
	KF_SequenceAttack2,

	MultiHitKick			UMETA(DisplayName = "백열각"),

	SubdueMultiHit			UMETA(DisplayName = "연타"),
	DashUpper				UMETA(DisplayName = "진격권"),
	DragonKick				UMETA(DisplayName = "비염각"),
	AerialKick				UMETA(DisplayName = "공중차기"),
	SkyKick					UMETA(DisplayName = "공중찍기"),

	// Right Click
	DragonFist				UMETA(DisplayName = "용권"),
	RedDragonFist			UMETA(DisplayName = "적룡권"),
	DigStep					UMETA(DisplayName = "전질보"),
	UpperKick				UMETA(DisplayName = "올려차기"),
	AirMartialDance			UMETA(DisplayName = "공중권무"),
	TripleKick				UMETA(DisplayName = "삼연각"),

	// Q
	SideStepLeft			UMETA(DisplayName = "횡이동"),

	// E
	SideStepRight			UMETA(DisplayName = "파고들기"),

	// F
	ReSkyKick				UMETA(DisplayName = "회천각"),
	FinalAttack				UMETA(DisplayName = "멸산고"),
	CrushBlow				UMETA(DisplayName = "맹호격"),
	AbdomenAttack			UMETA(DisplayName = "강타"),
	FrozenFist				UMETA(DisplayName = "빙백신장"),
	CastingFrozenFist,

	// Tab
	DarkSoulWave			UMETA(DisplayName = "대지파동"),
	OpenGate				UMETA(DisplayName = "개문"),
	Subdue					UMETA(DisplayName = "제압"),
	FlySubdue				UMETA(DisplayName = "공중제압"),
	SubduingFinish,
	Assault					UMETA(DisplayName = "강습"),
	JumpAttack				UMETA(DisplayName = "뛰어찍기"),

	// Z
	AscentDragonKick		UMETA(DisplayName = "승룡각"),

	// X
	BurstAbdomen			UMETA(DisplayName = "용호포"),
	ViolencePunch			UMETA(DisplayName = "점혈"),

	// C
	MartialDance			UMETA(DisplayName = "권무"),
	CrashEnergy				UMETA(DisplayName = "무애각"),
	CastingCrashEnergy,

	// V
	CrushGround,
	CastingCrushGround		UMETA(DisplayName = "산사태"),

	// G
	PaJinMu					UMETA(DisplayName = "파진무"),

	// B
	YeomHwangPo				UMETA(DisplayName = "염황포"),

	Count
};