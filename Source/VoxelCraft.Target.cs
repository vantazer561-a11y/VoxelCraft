using UnrealBuildTool;
public class VoxelCraftTarget : TargetRules { public VoxelCraftTarget(TargetInfo Target) : base(Target) { Type = TargetType.Game; DefaultBuildSettings = BuildSettingsVersion.V5; IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5; ExtraModuleNames.Add("VoxelCraft"); } }
