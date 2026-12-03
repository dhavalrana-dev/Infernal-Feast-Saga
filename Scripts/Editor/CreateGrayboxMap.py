"""Create and save the project-owned graybox startup map in Unreal Editor."""

import unreal

MAP_PATH = "/Game/Maps/L_Graybox"

if not unreal.EditorLevelLibrary.new_level(MAP_PATH):
    raise RuntimeError("Could not create " + MAP_PATH)

start = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.PlayerStart,
    unreal.Vector(0.0, 0.0, 115.0),
    unreal.Rotator(0.0, 0.0, 0.0),
)
if not start:
    raise RuntimeError("Could not place the PlayerStart")

if not unreal.EditorLevelLibrary.save_current_level():
    raise RuntimeError("Could not save " + MAP_PATH)

print("INFERNAL_FEAST_GRAYBOX_MAP_CREATED=" + MAP_PATH)
