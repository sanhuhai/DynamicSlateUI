// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Claw : ModuleRules
{
	public Claw(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore",
			"Slate",
			"SlateCore",
			"Json",
			"JsonUtilities"
		});

		PrivateDependencyModuleNames.AddRange(new string[] 
		{ 
			// 私有依赖模块
		});

		// 如果有需要，可以在这里添加其他设置
		// ...
	}
}