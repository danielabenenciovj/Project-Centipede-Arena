// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class HumanCentipede : ModuleRules
{
	public HumanCentipede(ReadOnlyTargetRules Target) : base(Target)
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
            "Niagara"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"HumanCentipede",
			"HumanCentipede/Variant_Platforming",
			"HumanCentipede/Variant_Platforming/Animation",
			"HumanCentipede/Variant_Combat",
			"HumanCentipede/Variant_Combat/AI",
			"HumanCentipede/Variant_Combat/Animation",
			"HumanCentipede/Variant_Combat/Gameplay",
			"HumanCentipede/Variant_Combat/Interfaces",
			"HumanCentipede/Variant_Combat/UI",
			"HumanCentipede/Variant_SideScrolling",
			"HumanCentipede/Variant_SideScrolling/AI",
			"HumanCentipede/Variant_SideScrolling/Gameplay",
			"HumanCentipede/Variant_SideScrolling/Interfaces",
			"HumanCentipede/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
