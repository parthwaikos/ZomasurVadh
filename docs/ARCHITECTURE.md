# Architecture — Zomasur Vadh

## Technology Stack

| Layer | Technology |
|-------|-----------|
| Language | C++17 |
| Graphics | OpenGL ES 2.0 |
| Platform | Android NativeActivity + android_native_app_glue |
| Audio | OpenSL ES |
| Build | CMake 3.22.1 + Gradle 9.6.0 + NDK r28c |
| Assets | AAssetManager (Android native asset access) |

## Core Systems

### Engine Layer (`engine/`)

- **Engine** — Main application class. Manages EGL context, game loop with fixed timestep (60 Hz updates, variable rendering), game state machine, and coordinates all managers.
- **Renderer** — OpenGL ES 2.0 2D renderer with shape primitives (rect, circle, line). Supports camera transform for world rendering and screen-space mode for UI.
- **InputManager** — Multi-touch input tracking. Converts screen coordinates to world coordinates through camera transform.
- **AudioManager** — OpenSL ES wrapper for sound effect playback.
- **AssetManager** — Android AAssetManager wrapper for loading text and binary files from APK assets.
- **MathUtils** — Vec2, Rect, collision helpers, random number generation.
- **Timer** — High-resolution delta time tracking.

### Gameplay Layer (`game/`)

- **Entity** — Base class for all game objects with position, health, collision bounds, and rendering.
- **Player** — Player controller with movement, stamina, weapon management, damage, and invulnerability frames.
- **Weapon** — Data-driven weapon system with 6 weapon types, fire rates, reloading, ammo management.
- **Projectile** — Bullet physics with movement, range limits, and collision.
- **Zombie** — Enemy with FSM AI (Idle → Chase → Attack → Stagger → Dead).
- **TileMap** — Tile-based level loading and rendering with collision data.
- **CollisionSystem** — AABB collision detection and resolution for entities, projectiles, and tiles.
- **Pickup** — Collectible items (health, ammo, coins, weapons).
- **GameWorld** — Main gameplay coordinator. Manages all entities, camera, wave spawning, and mission objectives.
- **SaveManager** — Binary save/load with versioning for persistent progression.

### UI Layer (`ui/`)

- **VirtualJoystick** — Touch-based virtual joystick with dead zone and visual feedback.
- **UIButton** — Touch button with press/release detection.
- **HUD** — In-game heads-up display (health, stamina, ammo, wave, kills).
- **GameUI** — Complete control layout manager with movement joystick, aim joystick, and action buttons.
- **MenuScreen** — Menu rendering for main menu, pause, game over, and mission complete screens.

## Game Loop Architecture

```
android_main()
  └─ Engine::run()
       ├─ Process input events (android_native_app_glue)
       ├─ Fixed timestep update (16.67ms per tick)
       │    ├─ GameUI::update()
       │    ├─ GameWorld::update(dt)
       │    │    ├─ Player::update()
       │    │    ├─ Zombie::update() (for each)
       │    │    ├─ Projectile::update() (for each)
       │    │    ├─ CollisionSystem::check()
       │    │    ├─ SpawnManager::update()
       │    │    └─ MissionManager::check()
       │    └─ State transitions
       └─ Render
            ├─ Renderer::beginFrame()
            ├─ Renderer::setCamera(player)
            ├─ TileMap::render()
            ├─ Pickup::render() (for each)
            ├─ Player::render()
            ├─ Zombie::render() (for each)
            ├─ Projectile::render() (for each)
            ├─ Renderer::beginScreenSpace()
            ├─ HUD::render()
            ├─ GameUI::render()
            └─ Renderer::endFrame()
```

## Coordinate System
- Origin: top-left (0, 0)
- X: increases rightward
- Y: increases downward
- 1 unit = 1 pixel at default zoom
- Tile size: 64×64 units
