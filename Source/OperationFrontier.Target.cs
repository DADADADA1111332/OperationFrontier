using UnrealBuildTool;
using System.Collections.Generic;
public class OperationFrontierTarget : TargetRules
{
    public OperationFrontierTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("OperationFrontier");
    }
}
