import unreal

# Generates a playable industrial combat blockout. Run after the C++ module compiles.
LEVEL_PATH = "/Game/Maps/L_FrontierIndustrial"
unreal.EditorLevelLibrary.new_level(LEVEL_PATH)

CUBE = unreal.load_asset("/Engine/BasicShapes/Cube.Cube")
CYLINDER = unreal.load_asset("/Engine/BasicShapes/Cylinder.Cylinder")
if not CUBE:
    raise RuntimeError("Could not load the engine cube mesh")

def set_game_mode(class_path):
    game_mode = unreal.load_class(None, class_path)
    if not game_mode:
        raise RuntimeError("Required GameMode class missing: " + class_path)
    world = unreal.EditorLevelLibrary.get_editor_world()
    world.get_world_settings().set_editor_property("default_game_mode", game_mode)

def spawn_box(name, location, dimensions, mesh=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, unreal.Vector(*location), unreal.Rotator(0, 0, 0))
    actor.set_actor_label(name)
    component = actor.get_component_by_class(unreal.StaticMeshComponent)
    component.set_static_mesh(mesh or CUBE)
    component.set_mobility(unreal.ComponentMobility.STATIC)
    component.set_collision_enabled(unreal.CollisionEnabled.QUERY_AND_PHYSICS)
    actor.set_actor_scale3d(unreal.Vector(
        dimensions[0] / 100.0, dimensions[1] / 100.0, dimensions[2] / 100.0))
    return actor

def spawn_actor(class_path, name, location, scale=None):
    actor_class = unreal.load_class(None, class_path)
    if not actor_class:
        raise RuntimeError("Required project class missing: " + class_path)
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class, unreal.Vector(*location), unreal.Rotator(0, 0, 0))
    actor.set_actor_label(name)
    if scale:
        actor.set_actor_scale3d(unreal.Vector(*scale))
    return actor

def spawn_light(class_path, name, location, rotation=(0, 0, 0)):
    actor_class = unreal.load_class(None, class_path)
    if not actor_class:
        unreal.log_warning("Optional environment actor unavailable: " + class_path)
        return None
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class, unreal.Vector(*location), unreal.Rotator(*rotation))
    actor.set_actor_label(name)
    return actor

def build_warehouse(name, cx, cy, width, depth, height):
    wall = 80
    spawn_box(name + "_Floor", (cx, cy, -35), (width, depth, 70))
    spawn_box(name + "_Wall_Back", (cx, cy + depth / 2, height / 2), (width, wall, height))
    spawn_box(name + "_Wall_Left", (cx - width / 2, cy, height / 2), (wall, depth, height))
    spawn_box(name + "_Wall_Right", (cx + width / 2, cy, height / 2), (wall, depth, height))
    # Leave a wide loading entrance in the front wall.
    side_width = (width - 650) / 2
    spawn_box(name + "_Front_Left", (cx - (650 + side_width) / 2, cy - depth / 2, height / 2),
              (side_width, wall, height))
    spawn_box(name + "_Front_Right", (cx + (650 + side_width) / 2, cy - depth / 2, height / 2),
              (side_width, wall, height))
    # Roof beams leave skylight gaps and keep the interior navigable.
    for offset in (-depth / 3, depth / 3):
        spawn_box(name + "_Roof_Beam_" + str(offset), (cx, cy + offset, height),
                  (width, 100, 90))
    # Interior cargo and waist-high cover.
    for index, offset in enumerate((-width / 3, 0, width / 3)):
        spawn_box(name + "_Cargo_" + str(index), (cx + offset, cy + 120, 110), (220, 180, 220))
    spawn_box(name + "_Interior_Cover", (cx + 300, cy - 100, 65), (500, 90, 130))

def spawn_loot(name, location, item_id, quantity):
    crate = spawn_box(name + "_Visual", location, (120, 120, 100))
    loot = spawn_actor("/Script/OperationFrontier.FrontierLootContainer",
                       name, (location[0], location[1], location[2] + 60))
    loot.set_editor_property("item_id", unreal.Name(item_id))
    loot.set_editor_property("remaining_quantity", quantity)
    return loot

def spawn_extraction(name, location):
    spawn_box(name + "_Pad", (location[0], location[1], location[2] - 35), (700, 700, 70))
    spawn_box(name + "_Beacon", (location[0], location[1], location[2] + 180), (70, 70, 360))
    return spawn_actor("/Script/OperationFrontier.FrontierExtractionZone",
                       name, (location[0], location[1], location[2] + 100))

set_game_mode("/Script/OperationFrontier.FrontierGameMode")

# Outdoor industrial atmosphere.
sun = spawn_light("/Script/Engine.DirectionalLight", "Frontier_Sun", (0, 0, 2400), (-38, -32, 0))
if sun:
    light = sun.get_component_by_class(unreal.DirectionalLightComponent)
    light.set_mobility(unreal.ComponentMobility.MOVABLE)
    light.set_intensity(9.0)
    light.set_use_temperature(True)
    light.set_temperature(5600.0)

sky = spawn_light("/Script/Engine.SkyLight", "Frontier_SkyLight", (0, 0, 900))
if sky:
    component = sky.get_component_by_class(unreal.SkyLightComponent)
    component.set_mobility(unreal.ComponentMobility.MOVABLE)
    component.set_intensity(1.0)
    component.set_editor_property("source_type", unreal.SkyLightSourceType.SLS_CAPTURED_SCENE)
    component.recapture_sky()

spawn_light("/Script/Engine.SkyAtmosphere", "Frontier_SkyAtmosphere")
spawn_light("/Script/Engine.ExponentialHeightFog", "Frontier_Industrial_Haze")

# Main terrain, perimeter and truck lanes.
spawn_box("Terrain_Industrial_Yard", (0, 0, -160), (16000, 14000, 300))
for x in (-7600, 7600):
    spawn_box("Perimeter_Wall_X_" + str(x), (x, 0, 80), (180, 14000, 420))
for y in (-6800, 6800):
    spawn_box("Perimeter_Wall_Y_" + str(y), (0, y, 80), (15200, 180, 420))
spawn_box("Main_Truck_Route_West", (-1000, 0, 8), (520, 11000, 16))
spawn_box("Main_Truck_Route_East", (3000, 0, 8), (520, 11000, 16))
spawn_box("Cross_Route_North", (800, 2600, 10), (7000, 420, 20))
spawn_box("Cross_Route_South", (800, -2600, 10), (7000, 420, 20))

# Named playable districts.
build_warehouse("Warehouse_A", 1700, 1800, 2100, 1500, 700)
build_warehouse("Warehouse_B", 4700, 1500, 1800, 1300, 620)
build_warehouse("Maintenance_Hangar", -2500, 2200, 1900, 1400, 600)
build_warehouse("Cold_Storage", -4400, -1800, 1700, 1200, 560)

# Container yard with lanes and waist-high cover.
for row in range(4):
    for column in range(5):
        x = -2500 + column * 620
        y = -900 + row * 430
        spawn_box("Shipping_Container_R%d_C%d" % (row, column),
                  (x, y, 125), (560, 220, 250))
for index in range(8):
    spawn_box("Concrete_Barrier_%02d" % index,
              (-5000 + index * 520, 500, 70), (300, 100, 140))

# Fuel depot, pipe racks, loading docks and a control tower.
for index, x in enumerate((5600, 6500, 7400)):
    spawn_box("Fuel_Tank_%d" % index, (x, -2300, 250), (620, 620, 500), CYLINDER)
    spawn_box("Fuel_Tank_Base_%d" % index, (x, -2300, 25), (700, 700, 50))
for index in range(5):
    spawn_box("Pipe_Rack_%d" % index, (3500 + index * 500, -3600, 260), (420, 120, 520))
spawn_box("Loading_Dock", (2600, 3100, 90), (1800, 500, 180))
spawn_box("Control_Tower_Base", (-6000, 3600, 160), (500, 500, 320))
spawn_box("Control_Tower_Deck", (-6000, 3600, 520), (700, 700, 100))
for dx in (-220, 220):
    for dy in (-220, 220):
        spawn_box("Control_Tower_Pillar", (-6000 + dx, 3600 + dy, 340), (70, 70, 360))
spawn_box("Office_Block", (-5700, -3900, 180), (1300, 900, 360))
spawn_box("Checkpoint_Booth", (600, -5200, 110), (500, 400, 220))

# Spawn point and navigation bounds.
start = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.PlayerStart, unreal.Vector(0, -500, 86), unreal.Rotator(0, 0, 0))
start.set_actor_label("PlayerStart_Industrial_Insertion")
nav_class = unreal.load_class(None, "/Script/NavigationSystem.NavMeshBoundsVolume")
if nav_class:
    nav = unreal.EditorLevelLibrary.spawn_actor_from_class(
        nav_class, unreal.Vector(0, 0, 500), unreal.Rotator(0, 0, 0))
    nav.set_actor_label("NavMeshBounds_Industrial")
    nav.set_actor_scale3d(unreal.Vector(165, 145, 20))

# Loot is spread between the warehouse, container yard and fuel depot.
spawn_loot("Loot_Warehouse_A_01", (1200, 1700, 80), "SCRAP_METAL", 8)
spawn_loot("Loot_Warehouse_A_02", (2200, 2100, 80), "POLYMER", 6)
spawn_loot("Loot_Warehouse_B_01", (4500, 1300, 80), "ELECTRONICS", 4)
spawn_loot("Loot_Maintenance_01", (-2600, 2100, 80), "CHEMICALS", 7)
spawn_loot("Loot_Container_Yard_01", (-1800, -900, 80), "SCRAP_METAL", 10)
spawn_loot("Loot_Container_Yard_02", (-600, 400, 80), "POLYMER", 8)
spawn_loot("Loot_Cold_Storage_01", (-4400, -1800, 80), "MEDKIT", 2)
spawn_loot("Loot_Fuel_Depot_01", (6500, -2500, 80), "ELECTRONICS", 3)
spawn_loot("Loot_Control_Tower_01", (-6000, 3600, 620), "AMMO_556_BALL", 30)
spawn_loot("Loot_Checkpoint_01", (600, -5200, 250), "ARMOR_REPAIR_KIT", 2)

# Multiple extraction locations; the active route is selected by reaching the pad.
spawn_extraction("Extraction_Alpha_West_Gate", (-6500, -5600, 100))
spawn_extraction("Extraction_Bravo_East_Dock", (6900, 5000, 100))

# AI guards around the warehouse approaches, container yard and fuel depot.
enemy_locations = [
    (900, 2600, 96), (3000, 1700, 96), (4700, 500, 96),
    (-2500, 900, 96), (-1200, -1400, 96), (-4400, -900, 96),
    (6200, -3300, 96), (-5600, 2800, 96)
]
for index, location in enumerate(enemy_locations):
    visual = spawn_box("Guard_Visual_%02d" % index,
                       (location[0], location[1], location[2] + 70), (55, 55, 140))
    visual.get_component_by_class(unreal.StaticMeshComponent).set_collision_enabled(
        unreal.CollisionEnabled.NO_COLLISION)
    spawn_actor("/Script/OperationFrontier.FrontierEnemyCharacter",
                "Industrial_Guard_%02d" % index, location)

unreal.EditorLevelLibrary.save_current_level()
unreal.log("Frontier Industrial gameplay blockout generated. Build navigation before Play.")
