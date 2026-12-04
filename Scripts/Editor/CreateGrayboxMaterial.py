"""Create the project-owned graybox color material in Unreal Editor.

The engine's default mesh material ignores the runtime "Color" parameter on
Android, so graybox element tint, hit flash and attack wind-up are invisible.
This material exposes "Color" (base color) and "EmissiveStrength" (a small
self-lit floor so shapes stay readable in the unlit arena).

Run with:
  UnrealEditor-Cmd.exe <project>.uproject -run=pythonscript -script=<this file>
"""

import unreal

PACKAGE_PATH = "/Game/Materials"
ASSET_NAME = "M_GrayboxColor"
ASSET_PATH = PACKAGE_PATH + "/" + ASSET_NAME

editor_assets = unreal.EditorAssetLibrary
material_lib = unreal.MaterialEditingLibrary

if editor_assets.does_asset_exist(ASSET_PATH):
    if not editor_assets.delete_asset(ASSET_PATH):
        raise RuntimeError("Could not replace " + ASSET_PATH)

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
material = asset_tools.create_asset(ASSET_NAME, PACKAGE_PATH, unreal.Material, unreal.MaterialFactoryNew())
if not material:
    raise RuntimeError("Could not create " + ASSET_PATH)

color = material_lib.create_material_expression(material, unreal.MaterialExpressionVectorParameter, -700, -100)
color.set_editor_property("parameter_name", "Color")
color.set_editor_property("default_value", unreal.LinearColor(0.5, 0.5, 0.5, 1.0))

strength = material_lib.create_material_expression(material, unreal.MaterialExpressionScalarParameter, -700, 150)
strength.set_editor_property("parameter_name", "EmissiveStrength")
strength.set_editor_property("default_value", 0.3)

emissive = material_lib.create_material_expression(material, unreal.MaterialExpressionMultiply, -350, 100)
roughness = material_lib.create_material_expression(material, unreal.MaterialExpressionConstant, -350, 300)
roughness.set_editor_property("r", 0.75)

if not material_lib.connect_material_property(color, "", unreal.MaterialProperty.MP_BASE_COLOR):
    raise RuntimeError("Could not connect base color")
material_lib.connect_material_expressions(color, "", emissive, "A")
material_lib.connect_material_expressions(strength, "", emissive, "B")
if not material_lib.connect_material_property(emissive, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR):
    raise RuntimeError("Could not connect emissive color")
material_lib.connect_material_property(roughness, "", unreal.MaterialProperty.MP_ROUGHNESS)

material_lib.recompile_material(material)
if not editor_assets.save_asset(ASSET_PATH, only_if_is_dirty=False):
    raise RuntimeError("Could not save " + ASSET_PATH)

print("INFERNAL_FEAST_GRAYBOX_MATERIAL_CREATED=" + ASSET_PATH)
