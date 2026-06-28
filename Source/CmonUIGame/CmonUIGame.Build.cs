// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CmonUIGame : ModuleRules
{
	public CmonUIGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "CmonUI" });

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
