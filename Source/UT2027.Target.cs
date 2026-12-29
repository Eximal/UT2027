using UnrealBuildTool;
using System.Collections.Generic;

public class UT2027Target : TargetRules
{
    public UT2027Target(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("UT2027");
    }
}
