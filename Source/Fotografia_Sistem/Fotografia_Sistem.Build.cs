// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Fotografia_Sistem : ModuleRules
{
	public Fotografia_Sistem(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Fotografia_Sistem",
			"Fotografia_Sistem/Variant_Platforming",
			"Fotografia_Sistem/Variant_Platforming/Animation",
			"Fotografia_Sistem/Variant_Combat",
			"Fotografia_Sistem/Variant_Combat/AI",
			"Fotografia_Sistem/Variant_Combat/Animation",
			"Fotografia_Sistem/Variant_Combat/Gameplay",
			"Fotografia_Sistem/Variant_Combat/Interfaces",
			"Fotografia_Sistem/Variant_Combat/UI",
			"Fotografia_Sistem/Variant_SideScrolling",
			"Fotografia_Sistem/Variant_SideScrolling/AI",
			"Fotografia_Sistem/Variant_SideScrolling/Gameplay",
			"Fotografia_Sistem/Variant_SideScrolling/Interfaces",
			"Fotografia_Sistem/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
