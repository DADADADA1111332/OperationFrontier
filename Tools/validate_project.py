import ast
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
errors = []

def require(condition, message):
    if not condition:
        errors.append(message)

project_path = ROOT / "OperationFrontier.uproject"
try:
    project = json.loads(project_path.read_text(encoding="utf-8"))
    require(project.get("EngineAssociation") == "5.8", "Project must target Unreal Engine 5.8")
    modules = project.get("Modules", [])
    require(any(m.get("Name") == "OperationFrontier" and m.get("Type") == "Runtime" for m in modules),
            "Runtime module OperationFrontier is missing")
except Exception as exc:
    errors.append(f"Invalid .uproject JSON: {exc}")

required_files = [
    "Source/OperationFrontier/OperationFrontier.Build.cs",
    "Source/OperationFrontierServer.Target.cs",
    "Source/OperationFrontier/FrontierCharacter.h",
    "Source/OperationFrontier/FrontierCharacter.cpp",
    "Source/OperationFrontier/FrontierEquipmentCatalog.h",
    "Source/OperationFrontier/FrontierEquipmentCatalog.cpp",
    "Source/OperationFrontier/FrontierEquipmentComponent.h",
    "Source/OperationFrontier/FrontierEquipmentComponent.cpp",
    "Source/OperationFrontier/FrontierGameMode.h",
    "Source/OperationFrontier/FrontierLobbyGameMode.h",
    "Source/OperationFrontier/FrontierLobbyGameMode.cpp",
    "Source/OperationFrontier/FrontierFrontEndWidget.h",
    "Source/OperationFrontier/FrontierFrontEndWidget.cpp",
    "Source/OperationFrontier/FrontierGameMode.cpp",
    "Source/OperationFrontier/FrontierPlayerState.h",
    "Source/OperationFrontier/FrontierPlayerState.cpp",
    "Source/OperationFrontier/FrontierGameInstance.h",
    "Source/OperationFrontier/FrontierGameInstance.cpp",
    "Source/OperationFrontier/FrontierHUDWidget.h",
    "Source/OperationFrontier/FrontierHUDWidget.cpp",
    "Source/OperationFrontier/FrontierPlayerController.h",
    "Source/OperationFrontier/FrontierPlayerController.cpp",
    "Content/Python/generate_frontier_greybox.py",
    "Content/Python/generate_frontier_lobby.py",
    "Source/OperationFrontier/Tests/FrontierGameplayTests.cpp",
]
for relative in required_files:
    require((ROOT / relative).is_file(), f"Required project file missing: {relative}")

# Catch common generated-source defects before Unreal Build Tool runs.
health_header = ROOT / "Source/OperationFrontier/FrontierHealthComponent.h"
if health_header.exists():
    health_text = health_header.read_text(encoding="utf-8")
    require(health_text.count("enum class EFrontierBodyPart") == 1,
            "EFrontierBodyPart must be declared exactly once")
    require(health_text.count("struct FFrontierBodyInjury") == 1,
            "FFrontierBodyInjury must be declared exactly once")

server_target = ROOT / "Source/OperationFrontierServer.Target.cs"
if server_target.exists():
    server_target_text = server_target.read_text(encoding="utf-8")
    require("Type = TargetType.Server" in server_target_text,
            "Dedicated Server target must use TargetType.Server")

lobby_mode_cpp = ROOT / "Source/OperationFrontier/FrontierLobbyGameMode.cpp"
if lobby_mode_cpp.exists():
    lobby_mode_text = lobby_mode_cpp.read_text(encoding="utf-8")
    require("DefaultPawnClass = nullptr" in lobby_mode_text,
            "Lobby GameMode must not spawn a combat pawn")

health_cpp = ROOT / "Source/OperationFrontier/FrontierHealthComponent.cpp"
if health_cpp.exists():
    health_source = health_cpp.read_text(encoding="utf-8")
    require("SetIsReplicatedByDefault(true)" in health_source,
            "Health component must replicate")
    require("DOREPLIFETIME(UFrontierHealthComponent, CurrentHealth)" in health_source,
            "Player health replication is missing")

inventory_cpp = ROOT / "Source/OperationFrontier/FrontierInventoryComponent.cpp"
if inventory_cpp.exists():
    inventory_source = inventory_cpp.read_text(encoding="utf-8")
    require("SetIsReplicatedByDefault(true)" in inventory_source,
            "Inventory component must replicate")
    require("DOREPLIFETIME(UFrontierInventoryComponent, Items)" in inventory_source,
            "Inventory item replication is missing")

loot_cpp = ROOT / "Source/OperationFrontier/FrontierLootContainer.cpp"
if loot_cpp.exists():
    loot_source = loot_cpp.read_text(encoding="utf-8")
    require("bReplicates = true" in loot_source and "if (!HasAuthority()) return false" in loot_source,
            "Loot containers must replicate and only mutate on the server")

extraction_cpp = ROOT / "Source/OperationFrontier/FrontierExtractionZone.cpp"
if extraction_cpp.exists():
    extraction_source = extraction_cpp.read_text(encoding="utf-8")
    require("TWeakObjectPtr<AActor>" in extraction_source and "CompleteExtraction(Character)" in extraction_source,
            "Extraction must track and settle the actor who actually extracted")

economy_header = ROOT / "Source/OperationFrontier/FrontierGameInstance.h"
economy_cpp = ROOT / "Source/OperationFrontier/FrontierGameInstance.cpp"
if economy_header.exists() and economy_cpp.exists():
    economy_header_text = economy_header.read_text(encoding="utf-8")
    economy_source = economy_cpp.read_text(encoding="utf-8")
    require("IsKnownEconomyItem" in economy_header_text and "GetCraftingRecipeDescription" in economy_header_text,
            "Economy catalog validation and recipe display APIs are missing")
    require("!IsKnownEconomyItem(ItemId)" in economy_source,
            "Shop and crafting must reject unknown item IDs")
    require("static_cast<int64>(Credits) + static_cast<int64>(Amount)" in economy_source,
            "Credit rewards must widen arithmetic before addition")
    require("const int64 TotalCost" in economy_source and "static_cast<int64>(UnitPrice) * static_cast<int64>(Quantity)" in economy_source,
            "Purchase totals must use overflow-safe 64-bit arithmetic")
    require("Quantity > 999" in economy_source and "Quantity > 99" in economy_source,
            "Purchase and crafting quantity limits are missing")

front_end_cpp = ROOT / "Source/OperationFrontier/FrontierFrontEndWidget.cpp"
if front_end_cpp.exists():
    front_end_text = front_end_cpp.read_text(encoding="utf-8")
    require("L_FrontierIndustrial" in front_end_text,
            "Front-end deploy action must open Frontier Industrial")
    require("L_FrontierLobby" in front_end_text or "HandleQuitClicked" in front_end_text,
            "Front-end menu actions are incomplete")
    require("HandleBuyClicked" in front_end_text and "HandleCraftClicked" in front_end_text,
            "Lobby quartermaster buy/craft actions are missing")
    require("GetCraftingRecipeDescription" in front_end_text and "StashSummaryText" in front_end_text,
            "Lobby economy UI must show recipes and stash contents")

game_mode_header = ROOT / "Source/OperationFrontier/FrontierGameMode.h"
if game_mode_header.exists():
    game_mode_text = game_mode_header.read_text(encoding="utf-8")
    require("TargetMinimumPlayersPerMatch = 16" in game_mode_text,
            "Multiplayer target must remain at least 16 players per match")
    require("MaxPlayersPerSquad = 3" in game_mode_text,
            "Squad size must remain three players")

weapon_header = ROOT / "Source/OperationFrontier/FrontierWeaponComponent.h"
weapon_cpp = ROOT / "Source/OperationFrontier/FrontierWeaponComponent.cpp"
if weapon_header.exists() and weapon_cpp.exists():
    weapon_header_text = weapon_header.read_text(encoding="utf-8")
    weapon_cpp_text = weapon_cpp.read_text(encoding="utf-8")
    require("UFUNCTION(Server, Reliable)" in weapon_header_text,
            "Weapon input must be routed through reliable server RPCs")
    require("ServerStartFire" in weapon_header_text and "ServerReload" in weapon_header_text,
            "Server fire/reload RPC declarations are missing")
    require("SetIsReplicatedByDefault(true)" in weapon_cpp_text,
            "Weapon component must replicate")
    require("DOREPLIFETIME(UFrontierWeaponComponent, MagazineAmmo)" in weapon_cpp_text,
            "Magazine ammo replication is missing")

player_state_header = ROOT / "Source/OperationFrontier/FrontierPlayerState.h"
if player_state_header.exists():
    player_state_text = player_state_header.read_text(encoding="utf-8")
    require("UPROPERTY(Replicated" in player_state_text,
            "Squad index must be replicated to clients")

for source_path in (ROOT / "Source/OperationFrontier").glob("*.cpp"):
    source_text = source_path.read_text(encoding="utf-8")
    require(r"\\n    " not in source_text,
            f"Literal escaped newline found in C++ source: {source_path.name}")

config_path = ROOT / "Config/DefaultEngine.ini"
if config_path.exists():
    config = config_path.read_text(encoding="utf-8")
    require("GlobalDefaultGameMode=/Script/OperationFrontier.FrontierGameMode" in config,
            "Default GameMode is not configured")
    require("GameInstanceClass=/Script/OperationFrontier.FrontierGameInstance" in config,
            "Custom GameInstance is not configured")
    require("GameDefaultMap=/Game/Maps/L_FrontierLobby" in config,
            "Lobby default map is not configured")
    require("MapsToCook=(FilePath=\"/Game/Maps/L_FrontierIndustrial\")" in config,
            "Frontier Industrial is not included in packaged maps")

for script_name in ("generate_frontier_greybox.py", "generate_frontier_lobby.py"):
    python_script = ROOT / "Content/Python" / script_name
    if python_script.exists():
        try:
            ast.parse(python_script.read_text(encoding="utf-8"), filename=str(python_script))
        except SyntaxError as exc:
            errors.append(f"{script_name} Python syntax error: {exc}")

build_cs = ROOT / "Source/OperationFrontier/OperationFrontier.Build.cs"
if build_cs.exists():
    build = build_cs.read_text(encoding="utf-8")
    require('"UMG"' in build, "UMG module dependency is missing")

tests = ROOT / "Source/OperationFrontier/Tests/FrontierGameplayTests.cpp"
if tests.exists():
    test_source = tests.read_text(encoding="utf-8")
    require("OperationFrontier.Inventory.StackingAndRemoval" in test_source, "Inventory automation test is missing")
    require("OperationFrontier.Health.DamageAndDeath" in test_source, "Health automation test is missing")
    require("OperationFrontier.Equipment.CatalogAndArmor" in test_source, "Equipment automation test is missing")
    require("OperationFrontier.Economy.CatalogValidationAndRecipes" in test_source, "Economy catalog automation test is missing")

if errors:
    print("SOURCE VALIDATION FAILED")
    for error in errors:
        print(f" - {error}")
    sys.exit(1)

print("SOURCE VALIDATION PASSED")
print("Note: this checks repository structure/configuration and Python syntax only.")
print("It does NOT compile Unreal C++, cook content, launch the game, or verify runtime behavior.")
