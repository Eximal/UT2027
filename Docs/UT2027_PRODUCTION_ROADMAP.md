# UT2027 – EXIMAL ARENA | Production Roadmap

## Product direction

UT2027 is an original, independent arena-shooter project with the pace and competitive clarity associated with classic arena shooters. It is not an official Unreal Tournament title and is not affiliated with or endorsed by Epic Games.

### Core pillars

1. **Movement skill** – responsive acceleration, air control, jump timing and readable traversal.
2. **Weapon mastery** – distinct weapon roles, predictable projectile/hitscan behavior and clear feedback.
3. **Map control** – vertical routes, risk/reward pickups, sightlines and meaningful power positions.
4. **Competitive readability** – clear teams/targets, concise HUD, consistent damage feedback and fair spawn rules.
5. **Network integrity** – server-authoritative match state and combat validation before public online play.

## Milestone plan

### M0 – Project integrity and UE 5.9 migration
- [x] Integrate the supplied UE 5.9 project descriptor.
- [x] Preserve the existing UT2027 runtime module.
- [x] Preserve the supplied project plugin selections.
- [x] Update repository setup documentation to UE 5.9.
- [ ] Open the project in the user's UE 5.9 installation.
- [ ] Regenerate project files and compile Development Editor | Win64.
- [ ] Resolve missing plugins, compiler errors and warnings from real build logs.

**Acceptance:** project opens and compiles locally in UE 5.9. This has not yet been verified in this repository automation environment.

### M1 – Core playable loop
- [ ] Confirm character movement, camera, collision and input in PIE.
- [ ] Implement and test one complete weapon loop: fire, ammo, reload, hit confirmation.
- [ ] Verify health, death, respawn and kill/death accounting.
- [ ] Add a reliable match state machine: warm-up, in progress, finished.
- [ ] Add score limit and time limit configuration.
- [ ] Add end-of-match results and restart flow.

**Acceptance:** a local match can start, play, end, show results and restart without editor intervention.

### M2 – Arena blockout and pickups
- [ ] Validate the generated Deck arena and player-start placement.
- [ ] Add NavMesh coverage and bot pathing checks.
- [ ] Add health, armor and ammunition pickups with respawn timers.
- [ ] Add weapon spawn points and weapon pickup rules.
- [ ] Check spawn safety, line-of-sight and movement routes.

**Acceptance:** the map supports repeated matches without trapped spawns, broken navigation or unreachable pickups.

### M3 – Combat and bot quality
- [ ] Define weapon roles (starter, close-range, precision, area denial).
- [ ] Add weapon-specific tuning data and damage feedback.
- [ ] Improve bot perception, target selection, navigation and combat behavior.
- [ ] Add hit markers, damage indicators and elimination feedback.
- [ ] Test weapon balance with repeatable scenarios.

**Acceptance:** every weapon has a distinct role and bots can complete a match loop on the test map.

### M4 – Presentation and usability
- [ ] Create original character and weapon art or document licensed assets.
- [ ] Add animation blueprint, locomotion, weapon animation and hit reactions.
- [ ] Add original VFX, SFX and music with license records.
- [ ] Add main menu, pause menu, settings and key remapping.
- [ ] Add scoreboard, match results and accessibility options.
- [ ] Optimize lighting, materials, collision and level performance.

**Acceptance:** a new player can launch, configure, play and understand a full match.

### M5 – Multiplayer
- [ ] Audit every gameplay RPC and replicated variable.
- [ ] Move damage, ammo, scoring, pickups and match outcomes to server authority.
- [ ] Test listen-server sessions with multiple clients and packet loss/latency.
- [ ] Add session discovery and invite/join flow using a selected online subsystem.
- [ ] Add dedicated-server target, deployment configuration and operational monitoring.
- [ ] Conduct security and abuse testing; add anti-cheat only after threat model and platform selection.

**Acceptance:** clients cannot authoritatively grant damage, ammo, score or match outcomes; sessions remain stable under network testing.

### M6 – Release candidate
- [ ] Build clean packaged targets from a reproducible build environment.
- [ ] Run functional, performance, compatibility and regression tests.
- [ ] Verify third-party asset and plugin licenses.
- [ ] Add crash reporting, privacy notice and support channels as required.
- [ ] Publish versioned release notes and checksums.

**Acceptance:** release candidate passes the documented test matrix and can be installed on a clean supported machine.

## Immediate next action

The next required input is a real Unreal Engine 5.9 compile and editor log from the target Windows machine. Without that, C++ compatibility, plugin availability and actual playability cannot honestly be certified.
