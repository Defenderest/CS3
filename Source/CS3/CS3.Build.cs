// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;

public class CS3 : ModuleRules
{
	public CS3(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
		
		PrivateIncludePaths.AddRange(new string[] {
			Path.Combine(ModuleDirectory, "Characters"),
			Path.Combine(ModuleDirectory, "Components"),
			Path.Combine(ModuleDirectory, "Core"),
			Path.Combine(ModuleDirectory, "GameModes"),
			Path.Combine(ModuleDirectory, "GameStates"),
			Path.Combine(ModuleDirectory, "Player"),
			Path.Combine(ModuleDirectory, "Projectiles"),
			Path.Combine(ModuleDirectory, "UI"),
			Path.Combine(ModuleDirectory, "Weapon")
		});
	}
}
