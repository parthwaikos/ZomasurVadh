# Changelog — Zomasur Vadh

## [0.1.0] - 2026-10-22

### Added
- Initial project structure with Gradle + CMake + NDK build system
- NativeActivity-based Android application
- OpenGL ES 2.0 2D renderer (shapes: rect, circle, line)
- EGL context management with Android lifecycle support
- Multi-touch input system
- Virtual joystick controls (movement + aiming)
- Touch button system (fire, reload, sprint, switch weapon, pause)
- Player controller (movement, sprint, stamina, invulnerability)
- Weapon system with 6 weapon types (Knife, Pistol, AR, Shotgun, Sniper, LMG)
- Projectile system with range-limited bullets
- Zombie AI with FSM (Idle, Chase, Attack, Stagger, Dead)
- 5 zombie types (Normal, Fast, Tank, Elite, Boss)
- Tile-based map loading from text format
- Pune Level 1 map (40x30 urban layout)
- AABB collision system for entities, projectiles, and tiles
- Pickup system (health, ammo, coins, weapons)
- Wave-based zombie spawning
- HUD (health bar, stamina bar, ammo, wave counter, kills)
- Game state machine (Splash, Menu, Playing, Paused, Game Over, Mission Complete)
- Main menu, pause menu, game over, and mission complete screens
- Save/load system with binary format
- OpenSL ES audio manager (initialized, no sound data yet)
- Project documentation (README, Architecture, Roadmap, Testing, Assets, Changelog)
