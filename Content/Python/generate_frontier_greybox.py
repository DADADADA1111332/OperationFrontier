import unreal

# Run inside Unreal Editor after the OperationFrontier C++ module has compiled.
# Creates a disposable greybox level using engine primitive meshes and project C++ actors.

LEVEL_PATH = "/Game/Maps/L_FrontierGreybox"
unreal.EditorLevelLibrary.new_level(LEVEL_PATH)

cube = unreal.load_asset("/Engine/BasicShapes/Cube.Cube")
if not cube:
    raise RuntimeError("Could not load /Engine/BasicShapes/Cube.Cube")

def spawn_block(name, location, scale):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, unreal.Vector(*location), unreal.Rotator(0, 0, 0))
    actor.set_actor_label(name)
    component = actor.get_component_by_class(unreal.StaticMeshComponent)
    component.set_static_mesh(cube)
    component.set_mobility(unreal.ComponentMobility.STATIC)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    return actor

def spawn_project_actor(class_path, name, location, scale=None):
    actor_class = unreal.load_class(None, class_path)
    if not actor_class:
        unreal.log_warning("Skipped missing project class: " + class_path)
        return None
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class, unreal.Vector(*location), unreal.Rotator(0, 0, 0))
    actor.set_actor_label(name)
    if scale:
        actor.set_actor_scale3d(unreal.Vector(*scale))
    return actor

# Ground plane and industrial cover.
spawn_block("Greybox_Ground", (0, 0, -100), (80, 80, 1))
spawn_block("Warehouse_Block_A", (900, 300, 100), (12, 8, 3))
spawn_block("Warehouse_Block_B", (1500, 300, 100), (8, 8, 3))
spawn_block("Container_Row_01", (300, 900, 0), (6, 2, 1))
spawn_block("Container_Row_02", (-300, 900, 0), (6, 2, 1))
spawn_block("Concrete_Cover_01", (0, 450, -10), (2, 5, 0.8))
spawn_block("Concrete_Cover_02", (-800, -200, -10), (2, 5, 0.8))
spawn_block("Hill_Blockout", (-1800, 900, 50), (10, 10, 2))

player_start = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.PlayerStart, unreal.Vector(0, 0, 46), unreal.Rotator(0, 0, 0))
player_start.set_actor_label("PlayerStart_Main")

spawn_block("Loot_Crate_Visual_A", (450, 150, 0), (1.2, 1.2, 1))
spawn_project_actor("/Script/OperationFrontier.FrontierLootContainer",
                    "Loot_Container_A", (450, 150, 50))
spawn_block("Loot_Crate_Visual_B", (1100, 900, 0), (1.2, 1.2, 1))
spawn_project_actor("/Script/OperationFrontier.FrontierLootContainer",
                    "Loot_Container_B", (1100, 900, 50))
enemy_visual = spawn_block("Enemy_Guard_Visual", (1800, -500, 46), (0.4, 0.4, 1.0))
enemy_visual.get_component_by_class(unreal.StaticMeshComponent).set_collision_enabled(unreal.CollisionEnabled.NO_COLLISION)
spawn_project_actor("/Script/OperationFrontier.FrontierEnemyCharacter",
                    "Enemy_Guard_A", (1800, -500, 46))
spawn_project_actor("/Script/OperationFrontier.FrontierExtractionZone",
                    "Extraction_Alpha", (-1400, -900, 100))

nav_class = unreal.load_class(None, "/Script/NavigationSystem.NavMeshBoundsVolume")
if nav_class:
    nav = unreal.EditorLevelLibrary.spawn_actor_from_class(
        nav_class, unreal.Vector(0, 0, 300), unreal.Rotator(0, 0, 0))
    nav.set_actor_label("NavMeshBounds_Greybox")
    nav.set_actor_scale3d(unreal.Vector(30, 30, 6))

unreal.EditorLevelLibrary.save_current_level()
unreal.log("OPERATION: FRONTIER greybox level generated. Build navigation, then Play.")
