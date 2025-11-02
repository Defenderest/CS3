// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CS3 : ModuleRules
{
	public CS3(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
