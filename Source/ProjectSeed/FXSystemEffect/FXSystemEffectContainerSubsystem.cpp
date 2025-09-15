// Fill out your copyright notice in the Description page of Project Settings.


#include "FXSystemEffectContainerSubsystem.h"
#include "FXParticlePoolingSubsystem.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

UFXSystemEffectContainerSubsystem* UFXSystemEffectContainerSubsystem::GetInstance(UObject* _WorldContext)
{
	return _WorldContext->GetWorld()->GetGameInstance()->GetSubsystem<UFXSystemEffectContainerSubsystem>();
}

void UFXSystemEffectContainerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	InitializeEffects();
	InitializeProjectile();
	InitializeEffectCombine();
	InitializeDataTableCombine();
	InitializeSounds();

	ShaderCompile();
}

void UFXSystemEffectContainerSubsystem::InitializeEffects()
{
	RegisterEffect(EFXSystemEffectList::Sprint, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/Unit/Character/Player/Eastern/Distortion.Distortion'"));

	RegisterEffect(EFXSystemEffectList::DashDust, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/FogAndSmokeVolume/FX/DashDust.DashDust'"));
	RegisterEffect(EFXSystemEffectList::ProjectileDust, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/FogAndSmokeVolume/FX/ProjectileDust.ProjectileDust'"));

	// RegisterEffect(EFXSystemEffectList::BlockingStandard, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Basic/NS_Slash_Projectile_Horizontal.NS_Slash_Projectile_Horizontal'"));
	RegisterEffect(EFXSystemEffectList::LegSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::RushStandard, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	// RegisterEffect(EFXSystemEffectList::RushStandardFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::RushHideblade, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	// RegisterEffect(EFXSystemEffectList::RushHidebladeFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::TurningStrike, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::SixComboSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::SixComboSlashFinish, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Sword_Slashes/Effects/Sword_Slash_20/Sword_Slash_20_05/NS_Sword_Slash_20_05.NS_Sword_Slash_20_05'"));
	RegisterEffect(EFXSystemEffectList::CounterSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::MachSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	// RegisterEffect(EFXSystemEffectList::DownBlocking, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::BM_SequenceAttack, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Hack_And_Slash_FX/VFX_Niagara/Impacts/NS_Fire_Slash_Impact.NS_Fire_Slash_Impact'"));
	RegisterEffect(EFXSystemEffectList::BM_SequenceAttack0, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Hack_And_Slash_FX/VFX_Niagara/Impacts/NS_Fire_Slash_Impact.NS_Fire_Slash_Impact'"));
	RegisterEffect(EFXSystemEffectList::BM_SequenceAttack1, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Hack_And_Slash_FX/VFX_Niagara/Impacts/NS_Fire_Slash_Impact.NS_Fire_Slash_Impact'"));
	RegisterEffect(EFXSystemEffectList::BM_SequenceAttack2, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Hack_And_Slash_FX/VFX_Niagara/Impacts/NS_Fire_Slash_Impact.NS_Fire_Slash_Impact'"));
	RegisterEffect(EFXSystemEffectList::Hack, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::HackFinish, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::TakeWing, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Sword_Slashes/Effects/Sword_Slash_20/Sword_Slash_20_05/NS_Sword_Slash_20_05.NS_Sword_Slash_20_05'"));
	RegisterEffect(EFXSystemEffectList::Ascension, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::Batto, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	RegisterEffect(EFXSystemEffectList::BodyBladeUnity, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::BodyBladeUnityFinish, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::Stab, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Hack_And_Slash_FX/VFX_Niagara/Impacts/NS_Demon_Slash_Impact.NS_Demon_Slash_Impact'"));
	RegisterEffect(EFXSystemEffectList::MidAirFiveComboSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::Crash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::LightningSmash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_LightningStrike2.FX_LightningStrike2'"));
	RegisterEffect(EFXSystemEffectList::VitalSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_LightningStrike.FX_LightningStrike'"));
	// RegisterEffect(EFXSystemEffectList::CounterAttack_L, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::CounterAttack_R, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::UpperSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	// RegisterEffect(EFXSystemEffectList::BlockingHideblade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::AuhgumShield, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::BreakDragonAnnihilation, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	RegisterEffect(EFXSystemEffectList::Escape, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_FireBloodStrike.FX_FireBloodStrike'"));
	RegisterEffect(EFXSystemEffectList::FullMoonSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	// RegisterEffect(EFXSystemEffectList::DropDown, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::ForwardStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::BackStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::LeftStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::LeftStepDash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::RightStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::RightStepDash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::SoulBlast, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_LightningStrike.FX_LightningStrike'"));
	// RegisterEffect(EFXSystemEffectList::GroundSplit, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::GroundSplit, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	// RegisterEffect(EFXSystemEffectList::FlyingSwallowSword, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::FlyingSwallowSwordHit, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::FrontKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	// RegisterEffect(EFXSystemEffectList::GuardSoulBlade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::DisturbSoulBlade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::DisturbSoulBladeHit, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::ShoulderCharge, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	RegisterEffect(EFXSystemEffectList::WindyMoonSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	RegisterEffect(EFXSystemEffectList::WindyMoonSlashFinish, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Hit_Slash_Direction_Distort.NS_Hit_Slash_Direction_Distort'"));
	RegisterEffect(EFXSystemEffectList::SoulStunLight, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StrikeVFX/FX/FX_LightningStrike.FX_LightningStrike'"));
	// RegisterEffect(EFXSystemEffectList::RotateSoulBlade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::DiffusionSoul, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/Unit/Character/Player/Eastern/Shockwave.Shockwave'"));
	// RegisterEffect(EFXSystemEffectList::DiffusionSoulFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::Pierce, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Basic/NS_Hit_Slash_Direction.NS_Hit_Slash_Direction'"));
	// RegisterEffect(EFXSystemEffectList::Igiauhgum, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::YuSeongAnnihilation, EFXSystemType::FXNiagaraSystem, TEXT(""));
	



	RegisterEffect(EFXSystemEffectList::CastingCounterAttack, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::CounterAttack, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::CounterAttackFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::Windmill, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::HeadButting, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::WindKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/Advanced_Space_Fx_Pack1/FX/Electric_Shockwaves/NS_Electric_Shockwave_Blue.NS_Electric_Shockwave_Blue'"));
	// RegisterEffect(EFXSystemEffectList::DownCounter, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::Fist, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::LowKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::Choke, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::HeavyPunch, EFXSystemType::FXParticleSystem, TEXT("/Script/Engine.ParticleSystem'/Game/FXVarietyPack/Particles/P_ky_explosion.P_ky_explosion'"));
	// RegisterEffect(EFXSystemEffectList::HeavyPunchHit, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::SideSpinKick, EFXSystemType::FXParticleSystem, TEXT("/Script/Engine.ParticleSystem'/Game/FXVarietyPack/Particles/P_ky_waterBallHit.P_ky_waterBallHit'"));
	// RegisterEffect(EFXSystemEffectList::Armbar, EFXSystemType::FXNiagaraSystem, TEXT(""));	
	RegisterEffect(EFXSystemEffectList::KF_SequenceAttack, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::KF_SequenceAttack0, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::KF_SequenceAttack1, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::KF_SequenceAttack2, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));

	RegisterEffect(EFXSystemEffectList::MultiHitKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::SubdueMultiHit, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::DashUpper, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_01.FX_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::DragonKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_01.FX_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::AerialKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	RegisterEffect(EFXSystemEffectList::SkyKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	RegisterEffect(EFXSystemEffectList::DragonFist, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Advanced_Space_Fx_Pack1/FX/Basic_Explosions/NS_Basic_Explosion_01.NS_Basic_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::RedDragonFist, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Advanced_Space_Fx_Pack1/FX/Basic_Explosions/NS_Basic_Explosion_03.NS_Basic_Explosion_03'"));
	// RegisterEffect(EFXSystemEffectList::DigStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::UpperKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_01.FX_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::AirMartialDance, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_01.FX_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::TripleKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	// RegisterEffect(EFXSystemEffectList::SideStepLeft, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::SideStepRight, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::ReSkyKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::FinalAttack, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Advanced_Space_Fx_Pack1/FX/Basic_Explosions/NS_Basic_Explosion_01.NS_Basic_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::CrushBlow, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Magic_01.FX_Magic_01'"));
	RegisterEffect(EFXSystemEffectList::AbdomenAttack, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Magic_01.FX_Magic_01'"));
	RegisterEffect(EFXSystemEffectList::FrozenFist, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Advanced_Space_Fx_Pack1/FX/Basic_Explosions/NS_Basic_Explosion_03.NS_Basic_Explosion_03'"));
	RegisterEffect(EFXSystemEffectList::DarkSoulWave, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::OpenGate, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	// RegisterEffect(EFXSystemEffectList::Subdue, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::FlySubdue, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterEffect(EFXSystemEffectList::SubduingFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterEffect(EFXSystemEffectList::Assault, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_01.FX_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::JumpAttack, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_02.FX_Explosion_02'"));
	RegisterEffect(EFXSystemEffectList::AscentDragonKick, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	RegisterEffect(EFXSystemEffectList::BurstAbdomen, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	RegisterEffect(EFXSystemEffectList::ViolencePunch, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_01.FX_Explosion_01'"));
	RegisterEffect(EFXSystemEffectList::MartialDance, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_01.FX_Explosion_01'"));

	// RegisterEffect(EFXSystemEffectList::CastingCrashEnergy, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/FogAndSmokeVolume/FX/FX_FogAndSmokeVolume_FireBlast.FX_FogAndSmokeVolume_FireBlast'"));
	RegisterEffect(EFXSystemEffectList::CrashEnergy, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Advanced_Space_Fx_Pack1/FX/Electric_Shockwaves/NS_Electric_Shockwave_Blue.NS_Electric_Shockwave_Blue'"));
	// RegisterEffect(EFXSystemEffectList::CastingCrushGround, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/FogAndSmokeVolume/FX/Smoke.Smoke'"));
	RegisterEffect(EFXSystemEffectList::CrushGround, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Advanced_Space_Fx_Pack1/FX/Basic_Explosions/NS_Basic_Explosion_03.NS_Basic_Explosion_03'"));
	RegisterEffect(EFXSystemEffectList::PaJinMu, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/StylizedVfxPack/VFX/FX_Explosion_03_Star.FX_Explosion_03_Star'"));
	// RegisterEffect(EFXSystemEffectList::YeomHwangPo, EFXSystemType::FXNiagaraSystem, TEXT(""));
}

void UFXSystemEffectContainerSubsystem::InitializeProjectile()
{
	// RegisterProjectile(EFXSystemEffectList::Sprint, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Basic/NS_Slash_Projectile_Horizontal.NS_Slash_Projectile_Horizontal'"));
	// RegisterProjectile(EFXSystemEffectList::BlockingStandard, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Basic/NS_Slash_Projectile_Horizontal.NS_Slash_Projectile_Horizontal'"));
	// RegisterProjectile(EFXSystemEffectList::LegSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RushStandard, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RushStandardFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RushHideblade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RushHidebladeFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::TurningStrike, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SixComboSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SixComboSlashFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::CounterSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));

	// RegisterProjectile(EFXSystemEffectList::MachSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Fire/NS_Slash_Fire.NS_Slash_Fire'"));
	RegisterProjectile(EFXSystemEffectList::CastingMachSlash, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Fire/NS_Slash_Projectile_Horizontal_FireProjectile.NS_Slash_Projectile_Horizontal_FireProjectile'"));
	// RegisterProjectile(EFXSystemEffectList::MachSlash, EFXSystemType::FXParticleSystem, TEXT("/Script/Engine.ParticleSystem'/Game/VFX/RPGEffects/Particles/P_Status_ItemHighlight.P_Status_ItemHighlight'"));

	// RegisterProjectile(EFXSystemEffectList::DownBlocking, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SequenceAttack, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SequenceAttack0, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SequenceAttack1, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SequenceAttack2, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Hack, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::HackFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::TakeWing, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Ascension, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterProjectile(EFXSystemEffectList::CastingBatto, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Slash_Projectile_Horizontal_DistortBatto.NS_Slash_Projectile_Horizontal_DistortBatto'"));
	// RegisterProjectile(EFXSystemEffectList::BattoHit, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::BodyBladeUnity, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::BodyBladeUnityFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Stab, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Basic/NS_Slash_Projectile_Horizontal.NS_Slash_Projectile_Horizontal'"));
	// RegisterProjectile(EFXSystemEffectList::MidAirFiveComboSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Crash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::LightningSmash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::LightningSmashFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::VitalSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::CounterAttack_L, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::CounterAttack_R, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::UpperSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::BlockingHideblade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::AuhgumShield, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::BreakDragonAnnihilation, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::BackwardRoll, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Escape, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::FullMoonSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DropDown, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::ForwardStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::BackStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::LeftStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::LeftStepDash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RightStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RightStepDash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SoulBlast, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterProjectile(EFXSystemEffectList::CastingGroundSplit, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/SlashFX/Niagara/Distortion/NS_Slash_Projectile_Horizontal_DistortGroundSplit.NS_Slash_Projectile_Horizontal_DistortGroundSplit'"));
	// RegisterProjectile(EFXSystemEffectList::GroundSplit, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/Sci-Fi_Starter_VFX_Pack_Niagara/NS_Portal_2.NS_Portal_2'"));
	
	// RegisterProjectile(EFXSystemEffectList::FlyingSwallowSword, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::FrontKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::GuardSoulBlade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DisturbSoulBlade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::ShoulderCharge, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::WindyMoonSlash, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::WindyMoonSlashFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SoulStunLight, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RotateSoulBlade, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DiffusionSoul, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DiffusionSoulFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Pierce, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Igiauhgum, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::YuSeongAnnihilation, EFXSystemType::FXNiagaraSystem, TEXT(""));


	RegisterProjectile(EFXSystemEffectList::CastingHeavyPunch, EFXSystemType::FXParticleSystem, TEXT("/Script/Engine.ParticleSystem'/Game/VFX/M5_Vol1/Particles/Reference/Smoke_Ref_01_B.Smoke_Ref_01_B'"));

	// RegisterProjectile(EFXSystemEffectList::SideSpinKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Armbar, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::MultiHitKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SubdueMultiHit, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DashUpper, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DragonKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::AerialKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SkyKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DragonFist, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::RedDragonFist, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::DigStep, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::UpperKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::AirMartialDance, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::TripleKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SideStepLeft, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SideStepRight, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::ReSkyKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::FinalAttack, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::CrushBlow, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::AbdomenAttack, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterProjectile(EFXSystemEffectList::CastingFrozenFist, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/M5_Vol1/Niagara/Reference/NS_Smoke_Ref_09_A.NS_Smoke_Ref_09_A'"));
	// RegisterProjectile(EFXSystemEffectList::DarkSoulWave, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::OpenGate, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Subdue, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::FlySubdue, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::SubduingFinish, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::Assault, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::JumpAttack, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::AscentDragonKick, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::BurstAbdomen, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::ViolencePunch, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::MartialDance, EFXSystemType::FXNiagaraSystem, TEXT(""));
	RegisterProjectile(EFXSystemEffectList::CastingCrashEnergy, EFXSystemType::FXNiagaraSystem, TEXT("/Script/Niagara.NiagaraSystem'/Game/BigNiagaraBundle/NiagaraAbstractSpace2/Effects/NS_SpaceOFUniverse_Ground.NS_SpaceOFUniverse_Ground'"));
	// RegisterProjectile(EFXSystemEffectList::CrushGround, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::PaJinMu, EFXSystemType::FXNiagaraSystem, TEXT(""));
	// RegisterProjectile(EFXSystemEffectList::YeomHwangPo, EFXSystemType::FXNiagaraSystem, TEXT(""));
}

void UFXSystemEffectContainerSubsystem::InitializeEffectCombine()
{
	RegisterEffectCombine(EFXSystemEffectList::CastingMachSlash, EFXSystemEffectList::MachSlash);
	RegisterEffectCombine(EFXSystemEffectList::CastingBatto, EFXSystemEffectList::Batto);
	// RegisterEffectCombine(EFXSystemEffectList::CastingSoulBlast, EFXSystemEffectList::SoulBlast);
	RegisterEffectCombine(EFXSystemEffectList::CastingGroundSplit, EFXSystemEffectList::GroundSplit);
	// RegisterEffectCombine(EFXSystemEffectList::CastingDisturbSoulBlade, EFXSystemEffectList::DisturbSoulBlade);

	RegisterEffectCombine(EFXSystemEffectList::CastingHeavyPunch, EFXSystemEffectList::HeavyPunch);
	RegisterEffectCombine(EFXSystemEffectList::CastingFrozenFist, EFXSystemEffectList::FrozenFist);
	RegisterEffectCombine(EFXSystemEffectList::CastingCrashEnergy, EFXSystemEffectList::CrashEnergy);
}

void UFXSystemEffectContainerSubsystem::InitializeDataTableCombine()
{
	RegisterDataTableCombine(EFXSystemEffectList::CastingMachSlash, static_cast<uint32>(EBladeMasterAnimationList::MachSlash));
	RegisterDataTableCombine(EFXSystemEffectList::CastingBatto, static_cast<uint32>(EBladeMasterAnimationList::Batto));
	// RegisterDataTableCombine(EFXSystemEffectList::CastingSoulBlast, static_cast<uint32>(EBladeMasterAnimationList::SoulBlast));
	RegisterDataTableCombine(EFXSystemEffectList::CastingGroundSplit, static_cast<uint32>(EBladeMasterAnimationList::GroundSplit));
	// RegisterDataTableCombine(EFXSystemEffectList::CastingDisturbSoulBlade, static_cast<uint32>(EBladeMasterAnimationList::DisturbSoulBlade));

	RegisterDataTableCombine(EFXSystemEffectList::CastingHeavyPunch, static_cast<uint32>(EKungfuFighterAnimationList::HeavyPunch));
	RegisterDataTableCombine(EFXSystemEffectList::CastingFrozenFist, static_cast<uint32>(EKungfuFighterAnimationList::FrozenFist));
	RegisterDataTableCombine(EFXSystemEffectList::CastingCrashEnergy, static_cast<uint32>(EKungfuFighterAnimationList::CrashEnergy));
}

void UFXSystemEffectContainerSubsystem::InitializeSounds()
{
	// RegisterSound(EFXSystemEffectList::Sprint, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BlockingStandard, TEXT(""));
	// RegisterSound(EFXSystemEffectList::LegSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RushStandard, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RushStandardFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RushHideblade, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RushHidebladeFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::TurningStrike, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SixComboSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SixComboSlashFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CounterSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::MachSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::MachSlashHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DownBlocking, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SequenceAttack, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SequenceAttack0, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SequenceAttack1, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SequenceAttack2, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Hack, TEXT(""));
	// RegisterSound(EFXSystemEffectList::HackFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::TakeWing, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Ascension, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Batto, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BattoHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BodyBladeUnity, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BodyBladeUnityFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Stab, TEXT("/Script/Niagara.NiagaraSystem'/Game/VFX/SlashFX/Niagara/Basic/NS_Slash_Projectile_Horizontal.NS_Slash_Projectile_Horizontal'"));
	// RegisterSound(EFXSystemEffectList::MidAirFiveComboSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Crash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::LightningSmash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::LightningSmashFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::VitalSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CounterAttack_L, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CounterAttack_R, TEXT(""));
	// RegisterSound(EFXSystemEffectList::UpperSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BlockingHideblade, TEXT(""));
	// RegisterSound(EFXSystemEffectList::AuhgumShield, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BreakDragonAnnihilation, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BackwardRoll, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Escape, TEXT(""));
	// RegisterSound(EFXSystemEffectList::FullMoonSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DropDown, TEXT(""));
	// RegisterSound(EFXSystemEffectList::ForwardStep, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BackStep, TEXT(""));
	// RegisterSound(EFXSystemEffectList::LeftStep, TEXT(""));
	// RegisterSound(EFXSystemEffectList::LeftStepDash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RightStep, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RightStepDash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SoulBlast, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SoulBlastHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::GroundSplit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::GroundSplitHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::FlyingSwallowSword, TEXT(""));
	// RegisterSound(EFXSystemEffectList::FrontKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::GuardSoulBlade, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DisturbSoulBlade, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DisturbSoulBladeHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::ShoulderCharge, TEXT(""));
	// RegisterSound(EFXSystemEffectList::WindyMoonSlash, TEXT(""));
	// RegisterSound(EFXSystemEffectList::WindyMoonSlashFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SoulStunLight, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RotateSoulBlade, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DiffusionSoul, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DiffusionSoulFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Pierce, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Igiauhgum, TEXT(""));
	// RegisterSound(EFXSystemEffectList::YuSeongAnnihilation, TEXT(""));
	
	// RegisterSound(EFXSystemEffectList::CounterAttack, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CounterAttackFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Windmill, TEXT(""));
	// RegisterSound(EFXSystemEffectList::HeadButting, TEXT(""));
	// RegisterSound(EFXSystemEffectList::WindKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DownCounter, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Fist, TEXT(""));
	// RegisterSound(EFXSystemEffectList::LowKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Choke, TEXT(""));
	// RegisterSound(EFXSystemEffectList::HeavyPunch, TEXT(""));
	// RegisterSound(EFXSystemEffectList::HeavyPunchHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SideSpinKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Armbar, TEXT(""));
	// RegisterSound(EFXSystemEffectList::MultiHitKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SubdueMultiHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DashUpper, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DragonKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::AerialKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SkyKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DragonFist, TEXT(""));
	// RegisterSound(EFXSystemEffectList::RedDragonFist, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DigStep, TEXT(""));
	// RegisterSound(EFXSystemEffectList::UpperKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::AirMartialDance, TEXT(""));
	// RegisterSound(EFXSystemEffectList::TripleKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SideStepLeft, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SideStepRight, TEXT(""));
	// RegisterSound(EFXSystemEffectList::ReSkyKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::FinalAttack, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CrushBlow, TEXT(""));
	// RegisterSound(EFXSystemEffectList::AbdomenAttack, TEXT(""));
	// RegisterSound(EFXSystemEffectList::FrozenFist, TEXT(""));
	// RegisterSound(EFXSystemEffectList::FrozenFistHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::DarkSoulWave, TEXT(""));
	// RegisterSound(EFXSystemEffectList::OpenGate, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Subdue, TEXT(""));
	// RegisterSound(EFXSystemEffectList::FlySubdue, TEXT(""));
	// RegisterSound(EFXSystemEffectList::SubduingFinish, TEXT(""));
	// RegisterSound(EFXSystemEffectList::Assault, TEXT(""));
	// RegisterSound(EFXSystemEffectList::JumpAttack, TEXT(""));
	// RegisterSound(EFXSystemEffectList::AscentDragonKick, TEXT(""));
	// RegisterSound(EFXSystemEffectList::BurstAbdomen, TEXT(""));
	// RegisterSound(EFXSystemEffectList::ViolencePunch, TEXT(""));
	// RegisterSound(EFXSystemEffectList::MartialDance, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CrashEnergy, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CrashEnergyHit, TEXT(""));
	// RegisterSound(EFXSystemEffectList::CrushGround, TEXT(""));
	// RegisterSound(EFXSystemEffectList::PaJinMu, TEXT(""));
	// RegisterSound(EFXSystemEffectList::YeomHwangPo, TEXT(""));
}

void UFXSystemEffectContainerSubsystem::ShaderCompile()
{
	for (uint32 SkillEffect = 0; SkillEffect < static_cast<uint32>(EFXSystemEffectList::Count); SkillEffect++)
	{
		EFXSystemType Type = GetFXEffectSystemType(static_cast<EFXSystemEffectList>(SkillEffect));

		FActorSpawnParameters param;
		param.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		switch (Type)
		{
		case EFXSystemType::FXParticleSystem:
			if (UParticleSystem* ParticleSystem = LoadObject<UParticleSystem>(nullptr, *GetFXEffectSystemPath(static_cast<EFXSystemEffectList>(SkillEffect))))
				ParticleSystem->PostLoad();
			break;
		case EFXSystemType::FXNiagaraSystem:
			if (UNiagaraSystem* NiagaraSystem = LoadObject<UNiagaraSystem>(nullptr, *GetFXEffectSystemPath(static_cast<EFXSystemEffectList>(SkillEffect))))
				NiagaraSystem->PrecachePSOs();
			break;
		default:
			break;
		}
	}	
}

void UFXSystemEffectContainerSubsystem::RegisterEffect(EFXSystemEffectList _SkillType, EFXSystemType _FXSystemType, const FString& _Path)
{
	__FXEffectSystemPath.Contains(_SkillType) ? __FXEffectSystemPath[_SkillType] = _Path : __FXEffectSystemPath.Add(_SkillType, _Path);

	switch (_FXSystemType)
	{
	case EFXSystemType::FXParticleSystem:
		__FXSystemTypeContainer.Add(_SkillType, EFXSystemType::FXParticleSystem);
		break;
	case EFXSystemType::FXNiagaraSystem:
		__FXSystemTypeContainer.Add(_SkillType, EFXSystemType::FXNiagaraSystem);
		break;
	default:
		break;
	}
}

void UFXSystemEffectContainerSubsystem::RegisterProjectile(EFXSystemEffectList _SkillType, EFXSystemType _FXSystemType, const FString& _Path)
{
	__FXProjectileSystemPath.Contains(_SkillType) ? __FXProjectileSystemPath[_SkillType] = _Path : __FXProjectileSystemPath.Add(_SkillType, _Path);

	switch (_FXSystemType)
	{
	case EFXSystemType::FXParticleSystem:
		__FXSystemTypeContainer.Add(_SkillType, EFXSystemType::FXParticleSystem);
		break;
	case EFXSystemType::FXNiagaraSystem:
		__FXSystemTypeContainer.Add(_SkillType, EFXSystemType::FXNiagaraSystem);
		break;
	default:
		break;
	}
}

void UFXSystemEffectContainerSubsystem::RegisterEffectCombine(EFXSystemEffectList _ProjectileEffect, EFXSystemEffectList _HitEffect)
{
	__FXSystemEffectCombine.Contains(_ProjectileEffect) ? __FXSystemEffectCombine[_ProjectileEffect] = _HitEffect : __FXSystemEffectCombine.Add(_ProjectileEffect, _HitEffect);
}

void UFXSystemEffectContainerSubsystem::RegisterDataTableCombine(EFXSystemEffectList _ProjectileEffect, uint32 _EffectEnum)
{
	__FXSystemDataTableCombine.Contains(_ProjectileEffect) ? __FXSystemDataTableCombine[_ProjectileEffect] = _EffectEnum : __FXSystemDataTableCombine.Add(_ProjectileEffect, _EffectEnum);
}

void UFXSystemEffectContainerSubsystem::RegisterSound(EFXSystemEffectList _SkillType, const FString& _Path)
{
	__FXSoundSystemPath.Contains(_SkillType) ? __FXSoundSystemPath[_SkillType] = _Path : __FXSoundSystemPath.Add(_SkillType, _Path);
}

EFXSystemType UFXSystemEffectContainerSubsystem::GetFXEffectSystemType(EFXSystemEffectList _SkillType)
{
	return __FXSystemTypeContainer.Contains(_SkillType) ? __FXSystemTypeContainer[_SkillType] : static_cast<EFXSystemType>(NULL);
}

EFXSystemEffectList UFXSystemEffectContainerSubsystem::GetFXEffectSystemCombine(EFXSystemEffectList _SkillType)
{
	return __FXSystemEffectCombine.Contains(_SkillType) ? __FXSystemEffectCombine[_SkillType] : static_cast<EFXSystemEffectList>(NULL);
}

uint32 UFXSystemEffectContainerSubsystem::GetFXEffectDataTableCombine(EFXSystemEffectList _SkillType)
{
	return __FXSystemDataTableCombine.Contains(_SkillType) ? __FXSystemDataTableCombine[_SkillType] : NULL;
}

const FString UFXSystemEffectContainerSubsystem::GetFXEffectSystemPath(EFXSystemEffectList _SkillType) const
{
	return __FXEffectSystemPath.Contains(_SkillType) ? __FXEffectSystemPath[_SkillType] : TEXT("Failed to Path");
}

const FString UFXSystemEffectContainerSubsystem::GetFXProjectileSystemPath(EFXSystemEffectList _SkillType) const
{
	return __FXProjectileSystemPath.Contains(_SkillType) ? __FXProjectileSystemPath[_SkillType] : TEXT("Failed to Path");
}

const FString UFXSystemEffectContainerSubsystem::GetFXSoundSystemPath(EFXSystemEffectList _SkillType) const
{
	return __FXSoundSystemPath.Contains(_SkillType) ? __FXSoundSystemPath[_SkillType] : TEXT("Failed to Path");
}