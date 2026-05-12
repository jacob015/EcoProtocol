// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class EcoProtocol : ModuleRules
{
	public EcoProtocol(ReadOnlyTargetRules Target) : base(Target)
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
			"AudioCaptureCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		if (Target.Platform.IsInGroup(UnrealPlatformGroup.Windows))
		{
			DynamicallyLoadedModuleNames.Add("AudioCaptureWasapi");
		}

		PublicIncludePaths.AddRange(new string[] {
			"EcoProtocol",
			"EcoProtocol/Variant_Horror",
			"EcoProtocol/Variant_Horror/UI",
			"EcoProtocol/Variant_Shooter",
			"EcoProtocol/Variant_Shooter/AI",
			"EcoProtocol/Variant_Shooter/UI",
			"EcoProtocol/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
