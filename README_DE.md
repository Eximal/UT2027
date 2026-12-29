# UT2027 – EXIMAL ARENA

**Independent Game Development · Unreal Engine 5 · C++ · Arena Shooter**

UT2027 is an open development project for a futuristic first-person arena shooter. This repository currently contains an early playable-development foundation and an Unreal Editor arena generator.

> **Project status:** prototype / work in progress. This is not a finished, compiled, QA-tested release.

## Current foundation
- First-person movement, mouse look, jump and sprint
- Basic hitscan weapon and reload logic
- Health, eliminations, deaths and respawn foundation
- Simple bot-controller prototype
- Basic HUD and match timer
- Initial network-replication hooks
- Python script to generate a test arena in Unreal Editor

## Requirements
- Unreal Engine 5.4 (project descriptor currently targets 5.4)
- Visual Studio 2022 with the C++ game-development workload and a compatible Windows SDK
- Windows 10/11 64-bit

## Getting started
1. Clone or download this repository.
2. Open `UT2027.uproject` with Unreal Engine 5.4.
3. Generate project files if Unreal prompts you to.
4. Build the `Development Editor | Win64` target in Visual Studio.
5. Start Unreal Editor and enable **Python Editor Script Plugin** if needed.
6. Run `Scripts/Build_UT2027_Arena.py` via **Tools → Execute Python Script**.
7. Save the generated level as `/Game/Maps/DM_UT2027_Deck`.
8. Add a Nav Mesh Bounds Volume around walkable areas and verify navigation with the **P** key.
9. Set up a Blueprint character derived from `UT2027Character`, assign a mesh/animation blueprint, then press Play.

## Controls
| Action | Key |
|---|---|
| Move | W / A / S / D |
| Look | Mouse |
| Jump | Space |
| Sprint | Left Shift |
| Fire | Left Mouse Button |
| Reload | R |

## Known limitations
- No production-ready character, weapon or environment art assets are included.
- No finished animation, audio, VFX, menus, settings, scoreboard or winner screen.
- Bot logic is intentionally simple and requires a working NavMesh.
- Online lobby, matchmaking, dedicated-server deployment, anti-cheat and persistence are not implemented.
- Replication code is an initial foundation and requires multiplayer security and authority testing.
- The arena uses basic engine cube meshes and needs art, material, collision and lighting polish.

See [CONTENT_ASSET_CHECKLIST.md](CONTENT_ASSET_CHECKLIST.md) for the next content tasks.

## Development principles
- Build in public: document meaningful changes and known issues.
- Test each milestone in Unreal before describing it as working.
- Use original or properly licensed assets and record their licenses.
- Never commit credentials, private keys, tokens or local build artifacts.

## Official Unreal documentation
- https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-framework-in-unreal-engine
- https://dev.epicgames.com/documentation/en-us/unreal-engine/coder-01-set-up-and-compile-a-cplusplus-project-in-unreal-engine
- https://dev.epicgames.com/documentation/en-us/unreal-engine/scripting-the-unreal-editor-using-python
