// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class FirstProject_Flowers : ModuleRules
{
	public FirstProject_Flowers(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "GameplayTasks", "UMG", "Niagara"  });
	}
}
