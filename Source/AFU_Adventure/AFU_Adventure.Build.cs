// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AFU_Adventure : ModuleRules
{
	public AFU_Adventure(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"AFU_Adventure",
			"AFU_Adventure/RPG",
			"AFU_Adventure/Variant_Platforming",
			"AFU_Adventure/Variant_Platforming/Animation",
			"AFU_Adventure/Variant_Combat",
			"AFU_Adventure/Variant_Combat/AI",
			"AFU_Adventure/Variant_Combat/Animation",
			"AFU_Adventure/Variant_Combat/Gameplay",
			"AFU_Adventure/Variant_Combat/Interfaces",
			"AFU_Adventure/Variant_Combat/UI",
			"AFU_Adventure/Variant_SideScrolling",
			"AFU_Adventure/Variant_SideScrolling/AI",
			"AFU_Adventure/Variant_SideScrolling/Gameplay",
			"AFU_Adventure/Variant_SideScrolling/Interfaces",
			"AFU_Adventure/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
