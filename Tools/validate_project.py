import ast
import json
from pathlib import Path
import re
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
    "Source/OperationFrontier/FrontierCharacter.h",
    "Source/OperationFrontier/FrontierCharacter.cpp",
    "Source/OperationFrontier/FrontierEquipmentCatalog.h",
    "Source/OperationFrontier/FrontierEquipmentCatalog.cpp",
    "Source/OperationFrontier/FrontierEquipmentComponent.h",
    "Source/OperationFrontier/FrontierEquipmentComponent.cpp",
    "Source/OperationFrontier/FrontierGameMode.h",
    "Source/OperationFrontier/FrontierGameMode.cpp",
    "Source/OperationFrontier/FrontierGameInstance.h",
    "Source/OperationFrontier/FrontierGameInstance.cpp",
    "Source/OperationFrontier/FrontierHUDWidget.h",
    "Source/OperationFrontier/FrontierHUDWidget.cpp",
    "Source/OperationFrontier/FrontierPlayerController.h",
    "Source/OperationFrontier/FrontierPlayerController.cpp",
    "Content/Python/generate_frontier_greybox.py",
    "Source/OperationFrontier/Tests/FrontierGameplayTests.cpp",
]
for relative in required_files:
    require((ROOT / relative).is_file(), f"Required project file missing: {relative}")

# Catch two common generated-source defects before Unreal Build Tool runs.
health_header = ROOT / "Source/OperationFrontier/FrontierHealthComponent.h"
if health_header.exists():
    health_text = health_header.read_text(encoding="utf-8")
    require(health_text.count("enum class EFrontierBodyPart") == 1,
            "EFrontierBodyPart must be declared exactly once")
    require(health_text.count("struct FFrontierBodyInjury") == 1,
            "FFrontierBodyInjury must be declared exactly once")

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
    require("GameDefaultMap=/Game/Maps/L_FrontierGreybox" in config,
            "Greybox default map is not configured")

python_script = ROOT / "Content/Python/generate_frontier_greybox.py"
if python_script.exists():
    try:
        ast.parse(python_script.read_text(encoding="utf-8"), filename=str(python_script))
    except SyntaxError as exc:
        errors.append(f"Greybox generator Python syntax error: {exc}")

build_cs = ROOT / "Source/OperationFrontier/OperationFrontier.Build.cs"
if build_cs.exists():
    build = build_cs.read_text(encoding="utf-8")
    require('"UMG"' in build, "UMG module dependency is missing")

if errors:
    print("SOURCE VALIDATION FAILED")
    for error in errors:
        print(f" - {error}")
    sys.exit(1)

tests = ROOT / "Source/OperationFrontier/Tests/FrontierGameplayTests.cpp"
if tests.exists():
    test_source = tests.read_text(encoding="utf-8")
    require("OperationFrontier.Inventory.StackingAndRemoval" in test_source, "Inventory automation test is missing")
    require("OperationFrontier.Health.DamageAndDeath" in test_source, "Health automation test is missing")
    require("OperationFrontier.Equipment.CatalogAndArmor" in test_source, "Equipment automation test is missing")

if errors:
    print("SOURCE VALIDATION FAILED")
    for error in errors:
        print(f" - {error}")
    sys.exit(1)

print("SOURCE VALIDATION PASSED")
print("Note: this checks repository structure/configuration and Python syntax only.")
print("It does NOT compile Unreal C++, cook content, launch the game, or verify runtime behavior.")
