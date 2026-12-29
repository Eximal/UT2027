using UnrealBuildTool;
using System.Collections.Generic;

public class UT2027EditorTarget : TargetRules
{
    public UT2027EditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("UT2027");
    }
}
