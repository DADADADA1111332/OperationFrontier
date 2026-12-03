import unreal

LEVEL_PATH = "/Game/Maps/L_FrontierLobby"
unreal.EditorLevelLibrary.new_level(LEVEL_PATH)

cube = unreal.load_asset("/Engine/BasicShapes/Cube.Cube")
if not cube:
    raise RuntimeError("Could not load engine cube mesh")

def box(name, location, dimensions):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, unreal.Vector(*location), unreal.Rotator(0, 0, 0))
    actor.set_actor_label(name)
    component = actor.get_component_by_class(unreal.StaticMeshComponent)
    component.set_static_mesh(cube)
    component.set_mobility(unreal.ComponentMobility.STATIC)
    actor.set_actor_scale3d(unreal.Vector(
        dimensions[0] / 100.0, dimensions[1] / 100.0, dimensions[2] / 100.0))
    return actor

game_mode = unreal.load_class(None, "/Script/OperationFrontier.FrontierLobbyGameMode")
if not game_mode:
    raise RuntimeError("FrontierLobbyGameMode class is missing")
world = unreal.EditorLevelLibrary.get_editor_world()
world.get_world_settings().set_editor_property("default_game_mode", game_mode)

sun_class = unreal.load_class(None, "/Script/Engine.DirectionalLight")
sun = unreal.EditorLevelLibrary.spawn_actor_from_class(
    sun_class, unreal.Vector(0, 0, 1800), unreal.Rotator(-35, -25, 0))
sun.set_actor_label("Lobby_Sun")
sun.get_component_by_class(unreal.DirectionalLightComponent).set_intensity(8.0)

sky_class = unreal.load_class(None, "/Script/Engine.SkyLight")
sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
    sky_class, unreal.Vector(0, 0, 900), unreal.Rotator(0, 0, 0))
sky.set_actor_label("Lobby_SkyLight")
sky_component = sky.get_component_by_class(unreal.SkyLightComponent)
sky_component.set_mobility(unreal.ComponentMobility.MOVABLE)
sky_component.set_editor_property("source_type", unreal.SkyLightSourceType.SLS_CAPTURED_SCENE)
sky_component.recapture_sky()

box("Lobby_Floor", (0, 0, -100), (6000, 6000, 200))
box("Lobby_Backdrop", (0, 2800, 900), (6000, 120, 2000))
box("Lobby_Platform", (0, 400, 40), (1800, 900, 80))
box("Lobby_Left_Display", (-1900, 700, 450), (700, 500, 900))
box("Lobby_Right_Display", (1900, 700, 450), (700, 500, 900))
box("Lobby_Ceiling_Beam_A", (-1200, 1800, 1500), (2600, 120, 120))
box("Lobby_Ceiling_Beam_B", (1200, 1800, 1500), (2600, 120, 120))

unreal.EditorLevelLibrary.save_current_level()
unreal.log("Frontier lobby level generated.")
