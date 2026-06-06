import unreal

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
mat = asset_tools.create_asset('M_VertexColor', '/Game/Materials', unreal.Material, unreal.MaterialFactoryNew())
vc = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionVertexColor, -400, 0)
unreal.MaterialEditingLibrary.connect_material_property(vc, '', unreal.MaterialProperty.MP_BASE_COLOR)
rough = unreal.MaterialEditingLibrary.create_material_expression(mat, unreal.MaterialExpressionConstant, -400, 160)
rough.r = 0.85
unreal.MaterialEditingLibrary.connect_material_property(rough, '', unreal.MaterialProperty.MP_ROUGHNESS)
unreal.MaterialEditingLibrary.recompile_material(mat)
unreal.EditorAssetLibrary.save_loaded_asset(mat)
print('Created /Game/Materials/M_VertexColor. Assign it to VoxelChunk Mesh material slot or to a VoxelChunk Blueprint default.')
