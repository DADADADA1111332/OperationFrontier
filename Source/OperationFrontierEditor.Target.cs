using UnrealBuildTool;
using System.Collections.Generic;
public class OperationFrontierEditorTarget : TargetRules
{
    public OperationFrontierEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        BuildEnvironment = TargetBuildEnvironment.Unique;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
        ExtraModuleNames.Add("OperationFrontier");
    }
}
