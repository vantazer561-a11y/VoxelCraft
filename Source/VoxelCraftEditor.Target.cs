using UnrealBuildTool;
public class VoxelCraftEditorTarget : TargetRules { public VoxelCraftEditorTarget(TargetInfo Target) : base(Target) { Type = TargetType.Editor; DefaultBuildSettings = BuildSettingsVersion.V5; IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5; ExtraModuleNames.Add("VoxelCraft"); } }
