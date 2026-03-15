// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class EditorClipboardHelper : ModuleRules
{
	public EditorClipboardHelper(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"ApplicationCore",
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"UnrealEd",
				"LevelEditor",
				"EditorScriptingUtilities",
			}
		);
	}
}
