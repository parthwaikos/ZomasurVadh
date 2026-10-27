# Zomasur Vadh (जोमासुर वध)

**"The Dead Rise. India Fights Back."**

A complete, high-performance, top-down 2D zombie survival action game built from scratch in C++17 with direct **NativeActivity**, **EGL**, **OpenGL ES 2.0**, and **OpenSL ES** for Android devices (tested and optimized for OnePlus 13R and modern Android mobile hardware).

---

## 🎮 Game Overview

Survive a catastrophic zombie outbreak across four distinct Indian campaign regions — from the abandoned urban streets of Pune to the snow-covered military redoubts of Manali. Scavenge supplies, defeat waves of mutated undead, complete tactical objectives, unlock advanced military firearms at the Armory, and rescue survivors.

- **Genre**: Top-down 2D Survival Action
- **Platform**: Android Native (API 24+)
- **Architecture**: 100% Native C++ (NativeActivity + OpenGL ES 2.0), zero external engine overhead
- **Modes**: Single-Player Campaign & Wave Survival
- **Audio**: Low-latency OpenSL ES sound engine

---

## 🗺 Campaign Regions & Level Design

1. **Level 1 — Pune: The Fallen City (Tutorial)**
   - *Environment*: Urban residential blocks, barricaded roads, emergency medical outposts.
   - *Objectives*: Learn twin-stick controls, eliminate initial zombie packs, reach extraction point.
2. **Level 2 — Mumbai: The Coastal Quarantine (Intermediate)**
   - *Environment*: Docklands, shipping container yards, warehouses, police stations, flooded channels.
   - *Objectives*: Survive 7 waves, defeat 30 zombies, secure coastal extraction.
3. **Level 3 — Munnar: The Abandoned Research Facility (Hard)**
   - *Environment*: Mountain research corridors, virology laboratories, quarantine airlocks, drainage canals.
   - *Objectives*: Clear 8 waves, eliminate 50 infected, defeat the Lab Abomination Boss.
4. **Level 4 — Manali: The Last Military Stronghold (Expert / Climax)**
   - *Environment*: Snow-swept fortress grounds, barracks, armory depots, tactical war room.
   - *Objectives*: Endure 10 intense waves, 80 kills, destroy the Goliath Boss, reach the extraction helipad.

---

## 🔫 Weapons & Combat Arsenal

| Weapon | Type | Damage | Fire Rate | Mag Size | Description |
|---|---|---|---|---|---|
| **Combat Knife** | Melee | 35 | Fast | Infinite | High-risk emergency close-quarters weapon |
| **Service Pistol** | Handgun | 20 | 3.0/s | 12 | Quick reloading sidearm with pinpoint accuracy |
| **Assault Rifle** | Rifle | 25 | 7.5/s | 30 | Fully automatic standard issue rifle |
| **Tactical Shotgun**| Shotgun | 18x6 | 1.2/s | 6 | Devastating 6-pellet close range blast |
| **Precision Sniper**| Sniper | 120 | 0.8/s | 5 | Piercing high-damage long-range rifle |
| **Heavy LMG** | Machine Gun| 30 | 9.0/s | 100 | Sustained suppression fire with 100-round drum |

---

## 🧟 Enemy Types & AI State Machine

All enemies utilize a finite state machine (**IDLE**, **PATROL**, **CHASE**, **ATTACK**, **STAGGER**, **DEAD**):
- **Normal Zombie (Walker)**: Standard infected, dangerous in groups.
- **Fast Zombie (Runner)**: Agile flanker that sprints directly towards gunfire.
- **Tank Zombie (Brute)**: Armored mutation with high health pool and heavy knockback.
- **Elite Zombie (Stalker)**: Fast, resilient threat with aggressive tactical tracking.
- **Boss Zombie (Goliath / Abomination)**: Gigantic multi-phase titan with massive hit points and lethal melee sweep.

---

## 📱 Mobile Controls & Interface

- **Left Virtual Stick**: Smooth omnidirectional character movement with auto-centering.
- **Right Virtual Stick**: 360-degree precision aim with auto-fire on target direction.
- **Action Buttons**:
  - **SPRINT**: Fast tactical dash (consumes stamina).
  - **RELOAD**: Quick magazine replenishment.
  - **SWITCH WEAPON**: Cycles between unlocked firearms.
  - **PAUSE**: In-game tactical menu.
- **HUD**: Displays Health bar, Stamina bar, Ammo counter, Wave indicator, Kill tally, and Mission progress.

---

## 🛒 Armory Shop & Progression

- Earn coins by eliminating zombies and completing wave objectives.
- Purchase unlocked weapons directly from the in-game Shop.
- Replenish Health Kits and Universal Ammo Crates between combat rounds.
- Progress, unlocks, and high scores are automatically saved to internal storage via the binary `SaveManager`.

---

## 🛠 Build & Installation Instructions

### Pre-requisites
- **Android SDK** API 35+ with Build-Tools 36.0.0
- **Android NDK** r28c (`28.2.13676358`)
- **CMake** 3.22.1+
- **JDK** 17+ (or Android Studio bundled JBR)

### 1. Build Debug APK
Open a terminal in the project directory (`d:\ZOMASUR_VADH`):
```powershell
.\gradlew.bat assembleDebug
```
The compiled APK will be generated at:
```
app\build\outputs\apk\debug\app-debug.apk
```

### 2. Install on Device (e.g. OnePlus 13R)
Ensure USB Debugging or Wireless Debugging is enabled on your phone:
```powershell
adb install -r app\build\outputs\apk\debug\app-debug.apk
```

### 3. Launch the Game
```powershell
adb shell am start -n com.zomasurvadh.game/.GameActivity
```

---

## 📂 Source Code Structure

```
d:\ZOMASUR_VADH\
├── app\
│   ├── src\main\
│   │   ├── AndroidManifest.xml        # Full-screen landscape NativeActivity
│   │   ├── java\                      # GameActivity thin wrapper
│   │   ├── assets\maps\               # 4 Campaign tilemaps (.txt)
│   │   │   ├── pune_level1.txt
│   │   │   ├── mumbai_level2.txt
│   │   │   ├── munnar_level3.txt
│   │   │   └── manali_level4.txt
│   │   └── cpp\                       # Native C++ Game Engine
│   │       ├── engine\                # Core engine modules
│   │       │   ├── Engine.cpp/.h      # Lifecycle, EGL display, state machine
│   │       │   ├── Renderer.cpp/.h    # OpenGL ES 2.0 dynamic batching
│   │       │   ├── AudioManager.cpp/.h# OpenSL ES audio subsystem
│   │       │   ├── InputManager.cpp/.h# Multi-touch event queue
│   │       │   ├── AssetManager.cpp/.h# AAssetManager wrapper
│   │       │   ├── Timer.cpp/.h       # High-precision delta timer
│   │       │   ├── MathUtils.h        # Vectors, Rects, Fast RNG
│   │       │   └── Log.h              # Android Logcat integration
│   │       ├── game\                  # Gameplay systems
│   │       │   ├── GameWorld.cpp/.h   # Master gameplay coordinator
│   │       │   ├── Player.cpp/.h      # Survivor entity & stamina
│   │       │   ├── Zombie.cpp/.h      # Zombie entity & FSM AI
│   │       │   ├── Weapon.cpp/.h      # Ballistics & 6 weapon classes
│   │       │   ├── Projectile.cpp/.h  # Bullet physics & collision
│   │       │   ├── Pickup.cpp/.h      # Health, Ammo, Coin drops
│   │       │   ├── TileMap.cpp/.h     # Tile grid & ASCII parser
│   │       │   ├── CollisionSystem.cpp/.h # Sweep AABB resolution
│   │       │   ├── MissionManager.cpp/.h # Objective tracking
│   │       │   ├── Shop.cpp/.h        # Armory economy
│   │       │   └── SaveManager.cpp/.h # Binary serialization
│   │       ├── ui\                    # User Interface
│   │       │   ├── GameUI.cpp/.h      # On-screen HUD & Joysticks
│   │       │   ├── MenuScreen.cpp/.h  # Menus, Shop, Settings, Selectors
│   │       │   ├── VirtualJoystick.cpp/.h
│   │       │   └── UIButton.cpp/.h
│   │       └── main.cpp               # android_main entry point
│   └── CMakeLists.txt
├── build.gradle
├── settings.gradle
└── README.md
```
