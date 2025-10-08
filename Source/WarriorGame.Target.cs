// LYQ All Rights Reserved

using UnrealBuildTool;
using System.Collections.Generic;

public class WarriorGameTarget : TargetRules
{
	public WarriorGameTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V4;

		ExtraModuleNames.AddRange( new string[] { "WarriorGame" } );
	}
}
