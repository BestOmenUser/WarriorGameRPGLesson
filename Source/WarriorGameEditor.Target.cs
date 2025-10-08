// LYQ All Rights Reserved

using UnrealBuildTool;
using System.Collections.Generic;

public class WarriorGameEditorTarget : TargetRules
{
	public WarriorGameEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V4;

		ExtraModuleNames.AddRange( new string[] { "WarriorGame" } );
	}
}
