# UT2027 – EXIMAL ARENA

**Independent Game Development · Unreal Engine 5.9 · C++ · First-Person Arena Shooter**

UT2027 is an independent, public game-development project: a fast, futuristic arena shooter built around movement, weapon mastery, readable combat spaces and competitive match flow. It takes inspiration from the classic arena-shooter genre; it is not an official Epic Games or Unreal Tournament product.

> **Status:** active prototype / work in progress. The repository is not yet a finished, compiled, QA-tested or distributable game. The UE 5.9 project descriptor and plugin configuration have been integrated; a successful local UE 5.9 build still needs to be confirmed.

## Project configuration

- Unreal Engine association: **5.9**
- Main module: `UT2027` (Runtime)
- C++ project, Windows-first development
- Enabled project plugins from the supplied project descriptor:
  - Modeling Tools Editor Mode (Editor)
  - Landmass
  - In-Editor Documentation (Editor; Win64, macOS, Linux)
  - AI Assistant

If Unreal reports that a plugin is missing in your installed 5.9 build, install the matching plugin or disable that plugin entry in the project descriptor and document the change. Do not silently remove the supplied plugin configuration.

## Current development foundation

- First-person movement, mouse look, jump and sprint foundation
- Basic hitscan weapon and reload logic
- Health, eliminations, deaths and respawn foundation
- Simple bot-controller prototype
- Basic HUD and match timer
- Initial network-replication hooks
- Python editor script for generating a blockout arena

These systems are foundations and must be compiled and tested in the target Unreal installation before they can be called production-ready.

## Requirements

- Unreal Engine **5.9**
- Visual Studio 2022 with the **Game development with C++** workload and a compatible Windows SDK
- Windows 10/11 64-bit for the current Windows-first workflow
- Python Editor Script Plugin enabled when running the arena generator

## Getting started

1. Clone or download this repository.
2. Open `UT2027.uproject` with Unreal Engine 5.9.
3. Allow Unreal to generate project files if prompted.
4. Build the `Development Editor | Win64` target in Visual Studio.
5. Launch Unreal Editor and resolve any missing-plugin or compiler messages before continuing.
6. Run `Scripts/Build_UT2027_Arena.py` via **Tools → Execute Python Script**.
7. Save the generated level as `/Game/Maps/DM_UT2027_Deck`.
8. Add a Nav Mesh Bounds Volume around walkable areas and verify navigation with the **P** key.
9. Set up a Blueprint character derived from `UT2027Character`, assign a mesh and animation blueprint, then test in Play-in-Editor.

## Controls (prototype)

| Action | Key |
|---|---|
| Move | W / A / S / D |
| Look | Mouse |
| Jump | Space |
| Sprint | Left Shift |
| Fire | Left Mouse Button |
| Reload | R |

## Production direction

The project is being developed in gated milestones. See [Docs/UT2027_PRODUCTION_ROADMAP.md](Docs/UT2027_PRODUCTION_ROADMAP.md) for the scope, dependencies and acceptance checks.

## Known limitations

- No production-ready character, weapon or environment art assets are included yet.
- Finished animation, audio, VFX, menus, settings, scoreboard and winner screen are not complete.
- Bot logic is intentionally simple and requires a working NavMesh.
- Online lobby, matchmaking, dedicated-server deployment, anti-cheat and persistence are not implemented.
- Existing replication hooks are only a starting point; server authority, damage validation and multiplayer edge cases require testing.
- The arena uses basic engine geometry and needs art, material, collision and lighting polish.
- No packaged Windows build or installer is provided.

## Development principles

- Build in public: document meaningful changes and known issues.
- Compile and test every milestone in Unreal Engine 5.9 before marking it complete.
- Use original or properly licensed assets and record their licenses.
- Never commit credentials, private keys, tokens or local build artifacts.
- Keep gameplay-critical decisions authoritative on the server in multiplayer.

## Official Unreal documentation

- [Gameplay Framework](https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-framework-in-unreal-engine)
- [Set up and compile a C++ project](https://dev.epicgames.com/documentation/en-us/unreal-engine/coder-01-set-up-and-compile-a-cplusplus-project-in-unreal-engine)
- [Input overview](https://dev.epicgames.com/documentation/en-us/unreal-engine/input-overview-in-unreal-engine)
- [Python editor scripting](https://dev.epicgames.com/documentation/en-us/unreal-engine/scripting-the-unreal-editor-using-python)
