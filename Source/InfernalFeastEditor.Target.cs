using UnrealBuildTool;

public class InfernalFeastEditorTarget : TargetRules
{
	public InfernalFeastEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("InfernalFeast");
	}
}
