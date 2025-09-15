// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectSeedTarget : TargetRules
{
	public ProjectSeedTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("ProjectSeed");

        // Shipping
        BuildEnvironment = TargetBuildEnvironment.Shared; // 수정
        bOverrideBuildEnvironment = true; // 추가 설정
    }
}
