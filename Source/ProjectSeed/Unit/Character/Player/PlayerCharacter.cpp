// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "../SceneCharacterAnimInstance.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Skeletal Mesh	
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		playerAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/__playerble_SkeletalMeshBase.__playerble_SkeletalMeshBase'"));
		if (playerAsset.Succeeded())
			GetMesh()->SetSkeletalMesh(playerAsset.Object);

		__FaceSkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>("Face");
		__FaceSkeletalMeshComponent->SetupAttachment(GetMesh());

		__BodySkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>("Body");
		__BodySkeletalMeshComponent->SetupAttachment(GetMesh());

		__HairFrontSkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>("HairFront");
		__HairFrontSkeletalMeshComponent->SetupAttachment(GetMesh());

		__HairBackSkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>("HairBack");
		__HairBackSkeletalMeshComponent->SetupAttachment(GetMesh());

		__HairAccessorySkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>("HairAccessory");
		__HairAccessorySkeletalMeshComponent->SetupAttachment(GetMesh());
	}

	// Basic
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		faceAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Face/SK_SUN_HEAD.SK_SUN_HEAD'"));
		if (faceAsset.Succeeded())
			__FaceSkeletalMeshComponent->SetSkeletalMesh(faceAsset.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodyAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_LOLA_CASUAL.SK_LOLA_CASUAL'"));
		if (bodyAsset.Succeeded())
			__BodySkeletalMeshComponent->SetSkeletalMesh(bodyAsset.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_HAIR_BANGS_04.SK_HAIR_BANGS_04'"));
		if (hairFrontAsset.Succeeded())
		{
			__HairFrontSkeletalMeshComponent->SetSkeletalMesh(hairFrontAsset.Object);
			__HairFrontSkeletalMeshComponent->SetRelativeLocation(FVector(0.f, 1.5f, 3.5f));
		}

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackAsset(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_SUN_HAIR.SK_SUN_HAIR'"));
		if (hairBackAsset.Succeeded())
		{
			__HairBackSkeletalMeshComponent->SetSkeletalMesh(hairBackAsset.Object);
			__HairBackSkeletalMeshComponent->SetRelativeLocation(FVector());
		}
	}

	// Face
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		faceSkeletalAsset1(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Face/SK_EG_HEAD.SK_EG_HEAD'"));
		if (faceSkeletalAsset1.Succeeded())
			__FaceSkeletalMeshs.Emplace(faceSkeletalAsset1.Object);
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		faceSkeletalAsset2(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Face/SK_LOLA_HEAD.SK_LOLA_HEAD'"));
		if (faceSkeletalAsset2.Succeeded())
			__FaceSkeletalMeshs.Emplace(faceSkeletalAsset2.Object);
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		faceSkeletalAsset3(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Face/SK_MINA_HEAD_01.SK_MINA_HEAD_01'"));
		if (faceSkeletalAsset3.Succeeded())
			__FaceSkeletalMeshs.Emplace(faceSkeletalAsset3.Object);
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		faceSkeletalAsset4(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Face/SK_RYU_HEAD.SK_RYU_HEAD'"));
		if (faceSkeletalAsset4.Succeeded())
			__FaceSkeletalMeshs.Emplace(faceSkeletalAsset4.Object);
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		faceSkeletalAsset5(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Face/SK_SUN_HEAD.SK_SUN_HEAD'"));
		if (faceSkeletalAsset5.Succeeded())
			__FaceSkeletalMeshs.Emplace(faceSkeletalAsset5.Object);
	}

	// Body
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset1(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_LOLA_CASUAL.SK_LOLA_CASUAL'"));
		if (bodySkeletalAsset1.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset1.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset2(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_LOLA_CASUAL_BODY_PART_02_MagicMerged.SK_LOLA_CASUAL_BODY_PART_02_MagicMerged'"));
		if (bodySkeletalAsset2.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset2.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset3(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_LOLA_PERFORMANCE.SK_LOLA_PERFORMANCE'"));
		if (bodySkeletalAsset3.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset3.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset4(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_MINA_CASUAL_01_with_bones_in_skirt.SK_MINA_CASUAL_01_with_bones_in_skirt'"));
		if (bodySkeletalAsset4.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset4.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset5(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_MINA_CASUAL_02_with_bones_in_skirt.SK_MINA_CASUAL_02_with_bones_in_skirt'"));
		if (bodySkeletalAsset5.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset5.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset6(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_RYU_BODY_CASUAL_02_MagicMerged_MagicMerged.SK_RYU_BODY_CASUAL_02_MagicMerged_MagicMerged'"));
		if (bodySkeletalAsset6.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset6.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset7(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_RYU_CASUAL_02.SK_RYU_CASUAL_02'"));
		if (bodySkeletalAsset7.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset7.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset8(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_RYU_PERFORMANCE.SK_RYU_PERFORMANCE'"));
		if (bodySkeletalAsset8.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset8.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset9(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_SUN_CASUAL_BODY_PART_01_MagicMerged.SK_SUN_CASUAL_BODY_PART_01_MagicMerged'"));
		if (bodySkeletalAsset9.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset9.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset10(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_Sun_CASUAL_skirt_with_bones.SK_Sun_CASUAL_skirt_with_bones'"));
		if (bodySkeletalAsset10.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset10.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset11(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_SUN_PERF_BODY_PART_04_MagicMerged.SK_SUN_PERF_BODY_PART_04_MagicMerged'"));
		if (bodySkeletalAsset11.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset11.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset12(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_SUN_PERF_BODY_PART_08_MagicMerged.SK_SUN_PERF_BODY_PART_08_MagicMerged'"));
		if (bodySkeletalAsset12.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset12.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset13(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_SUN_PERF_JACKET_MagicMerged.SK_SUN_PERF_JACKET_MagicMerged'"));
		if (bodySkeletalAsset13.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset13.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset14(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_Sun_PERFORMANCE_jacket_on.SK_Sun_PERFORMANCE_jacket_on'"));
		if (bodySkeletalAsset14.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset14.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset15(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_TWG_01.SK_TWG_01'"));
		if (bodySkeletalAsset15.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset15.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset16(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_TWG_02.SK_TWG_02'"));
		if (bodySkeletalAsset16.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset16.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset17(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_TWG_03.SK_TWG_03'"));
		if (bodySkeletalAsset17.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset17.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset18(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_TWG_04.SK_TWG_04'"));
		if (bodySkeletalAsset18.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset18.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset19(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_TWG_05.SK_TWG_05'"));
		if (bodySkeletalAsset19.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset19.Object);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		bodySkeletalAsset20(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Body/SK_TWG_PANTS_03_BELTS_MagicMerged.SK_TWG_PANTS_03_BELTS_MagicMerged'"));
		if (bodySkeletalAsset20.Succeeded())
			__BodySkeletalMeshs.Emplace(bodySkeletalAsset20.Object);
	}

	// Hair Front
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset1(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_EG_HAIR_BANGS.SK_EG_HAIR_BANGS'"));
		if (hairFrontSkeletalAsset1.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset1.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset2(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_HAIR_BANGS_01.SK_HAIR_BANGS_01'"));
		if (hairFrontSkeletalAsset2.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset2.Object, FVector(0.f, 1.f, 2.f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset3(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_HAIR_BANGS_02.SK_HAIR_BANGS_02'"));
		if (hairFrontSkeletalAsset3.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset3.Object, FVector(0.f, 0.f, 2.3f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset4(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_HAIR_BANGS_03.SK_HAIR_BANGS_03'"));
		if (hairFrontSkeletalAsset4.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset4.Object, FVector(0.f, 1.f, 2.3f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset5(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_HAIR_BANGS_04.SK_HAIR_BANGS_04'"));
		if (hairFrontSkeletalAsset5.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset5.Object, FVector(0.f, 1.5f, 3.5f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset7(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_MINA_HAIR_BANGS.SK_MINA_HAIR_BANGS'"));
		if (hairFrontSkeletalAsset7.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset7.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset8(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Front/SK_RYU_HAIR_BANGS.SK_RYU_HAIR_BANGS'"));
		if (hairFrontSkeletalAsset8.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset8.Object, FVector::ZeroVector);
	}

	// Hair Back
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset1(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_EG_HAIR.SK_EG_HAIR'"));
		if (hairBackSkeletalAsset1.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset1.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset2(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_HAIR_01_loose.SK_HAIR_01_loose'"));
		if (hairBackSkeletalAsset2.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset2.Object, FVector(0.f, 2.f, 2.f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset3(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_HAIR_02_short.SK_HAIR_02_short'"));
		if (hairBackSkeletalAsset3.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset3.Object, FVector(0.f, 2.f, 2.f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset4(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_HAIR_03_tail.SK_HAIR_03_tail'"));
		if (hairBackSkeletalAsset4.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset4.Object, FVector(0.f, 2.f, 2.f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset5(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_HAIR_04_loose.SK_HAIR_04_loose'"));
		if (hairBackSkeletalAsset5.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset5.Object, FVector(0.f, 1.5f, 3.5f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset6(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_HAIR_05_bun.SK_HAIR_05_bun'"));
		if (hairBackSkeletalAsset6.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset6.Object, FVector(0.f, 0.5f, 2.7f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset7(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_HAIR_06_ponytail.SK_HAIR_06_ponytail'"));
		if (hairBackSkeletalAsset7.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset7.Object, FVector(-0.45f, 1.8f, 3.0f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset8(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_LOLA_HAIR.SK_LOLA_HAIR'"));
		if (hairBackSkeletalAsset8.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset8.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset9(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_MINA_HAIR.SK_MINA_HAIR'"));
		if (hairBackSkeletalAsset9.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset9.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset10(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_RYU_HAIR.SK_RYU_HAIR'"));
		if (hairBackSkeletalAsset10.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset10.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset11(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_SUN_HAIR.SK_SUN_HAIR'"));
		if (hairBackSkeletalAsset11.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset11.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset12(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_TWG_HAIR_LONG_CURLY.SK_TWG_HAIR_LONG_CURLY'"));
		if (hairBackSkeletalAsset12.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset12.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset13(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_TWG_HAIR_LONG_STRAIGHT.SK_TWG_HAIR_LONG_STRAIGHT'"));
		if (hairBackSkeletalAsset13.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset13.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset14(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_TWG_HAIR_PONYTAIL.SK_TWG_HAIR_PONYTAIL'"));
		if (hairBackSkeletalAsset14.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset14.Object, FVector::ZeroVector);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairBackSkeletalAsset15(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Back/SK_TWG_HAIR_SHORT.SK_TWG_HAIR_SHORT'"));
		if (hairBackSkeletalAsset15.Succeeded())
			__HairBackSkeletalMeshs.Emplace(hairBackSkeletalAsset15.Object, FVector::ZeroVector);
	}

	// Hair Accessory
	{
		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairAccessorySkeletalAsset1(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Accessory/SK_SUN_CASUAL_HEADBAND.SK_SUN_CASUAL_HEADBAND'"));
		if (hairAccessorySkeletalAsset1.Succeeded())
			__HairAccessorySkeletalMeshs.Emplace(hairAccessorySkeletalAsset1.Object, FVector(0.f, 0.f, -0.35f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh>		hairFrontSkeletalAsset6(TEXT("/Script/Engine.SkeletalMesh'/Game/Skeletal_Mesh/__PlayerbleAsset/Hair/Accessory/SK_LOLA_HAIR_BRAID.SK_LOLA_HAIR_BRAID'"));
		if (hairFrontSkeletalAsset6.Succeeded())
			__HairFrontSkeletalMeshs.Emplace(hairFrontSkeletalAsset6.Object, FVector(0.f, -1.f, 1.f));
	}
}

bool APlayerCharacter::FindPlayingMontageSectionName(USceneCharacterAnimInstance* _AnimationInstance, UAnimMontage* _CurrentMontage, FName _Name)
{
	if (!_CurrentMontage)
		return false;

	// Get the current montage position
	float CurrentPosition = _AnimationInstance->Montage_GetPosition(_CurrentMontage);

	// Get all sections
	const TArray<FCompositeSection>& Sections = _CurrentMontage->CompositeSections;

	// Iterate through sections to find the one that includes the current position
	for (int32 i = 0; i < Sections.Num(); ++i)
	{
		const FCompositeSection& CurrentSection = Sections[i];
		float SectionStartTime = CurrentSection.GetTime();

		// Determine end time of the current section
		float SectionEndTime;

		if (i < Sections.Num() - 1)
			SectionEndTime = Sections[i + 1].GetTime();
		else
			SectionEndTime = _CurrentMontage->GetPlayLength(); // Last section ends at the end of the montage


		if (CurrentPosition >= SectionStartTime && CurrentPosition < SectionEndTime)
			if (CurrentSection.SectionName == _Name)
				return true;
	}

	return false;
}

void APlayerCharacter::OnSubstitutionSkeletalMeshParts()
{

}

void APlayerCharacter::OnRandomPresetSkeletalMeshParts()
{
	int32 RandomIndex(0);

	RandomIndex = FMath::RandRange(0, GetFaceSkeletalMeshs().Num() - 1);
	__FaceSkeletalMeshComponent->SetSkeletalMesh(GetFaceSkeletalMeshs()[RandomIndex]);

	RandomIndex = FMath::RandRange(0, GetBodySkeletalMeshs().Num() - 1);
	__BodySkeletalMeshComponent->SetSkeletalMesh(GetBodySkeletalMeshs()[RandomIndex]);

	RandomIndex = FMath::RandRange(0, GetHairFrontSkeletalMeshs().Num() - 1);
	__HairFrontSkeletalMeshComponent->SetSkeletalMesh(GetHairFrontSkeletalMeshs()[RandomIndex].Key);
	__HairFrontSkeletalMeshComponent->SetRelativeLocation(GetHairFrontSkeletalMeshs()[RandomIndex].Value);

	RandomIndex = FMath::RandRange(0, GetHairBackSkeletalMeshs().Num() - 1);
	__HairBackSkeletalMeshComponent->SetSkeletalMesh(GetHairBackSkeletalMeshs()[RandomIndex].Key);
	__HairBackSkeletalMeshComponent->SetRelativeLocation(GetHairBackSkeletalMeshs()[RandomIndex].Value);

	if (FMath::RandRange(0, 1))
	{
		RandomIndex = FMath::RandRange(0, GetHairAccessorySkeletalMeshs().Num() - 1);
		__HairAccessorySkeletalMeshComponent->SetSkeletalMesh(GetHairAccessorySkeletalMeshs()[RandomIndex].Key);
		__HairAccessorySkeletalMeshComponent->SetRelativeLocation(GetHairAccessorySkeletalMeshs()[RandomIndex].Value);
	}
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Super::GetSceneUnitInform().__UnitName = TEXT("yourspring");

}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAction(TEXT("Preset Substitution"), EInputEvent::IE_Pressed, this, &APlayerCharacter::OnRandomPresetSkeletalMeshParts);

}

void APlayerCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (__FaceSkeletalMeshComponent)
		__FaceSkeletalMeshComponent->SetLeaderPoseComponent(GetMesh());

	if (__BodySkeletalMeshComponent)
		__BodySkeletalMeshComponent->SetLeaderPoseComponent(GetMesh());

	if (__HairFrontSkeletalMeshComponent)
		__HairFrontSkeletalMeshComponent->SetLeaderPoseComponent(GetMesh());

	if (__HairBackSkeletalMeshComponent)
		__HairBackSkeletalMeshComponent->SetLeaderPoseComponent(GetMesh());

	if (__HairAccessorySkeletalMeshComponent)
		__HairAccessorySkeletalMeshComponent->SetLeaderPoseComponent(GetMesh());
}
