# Zomasur Vadh

**"The Dead Rise. India Fights Back."**

A top-down 2D zombie survival action game set in India, built with C++ and OpenGL ES 2.0 for Android.

## 🎮 Game Overview

Survive a zombie outbreak across four Indian regions — from the fallen streets of Pune to the last military stronghold in Manali. Scavenge supplies, fight the undead, rescue survivors, and upgrade your arsenal.

## 🛠 Build Requirements

- **Android Studio** Meerkat 2025.2.1 or newer
- **Android SDK** API 35+
- **Android NDK** r28c (28.2.13676358)
- **CMake** 3.22.1 (via SDK)
- **JDK** 17+ (Android Studio bundled JBR recommended)

## 📱 Build Instructions

### From Android Studio
1. Open this project folder in Android Studio
2. Let Gradle sync complete
3. Connect your Android device with USB debugging enabled
4. Click Run (▶)

### From Command Line
```powershell
# Navigate to project root
cd d:\ZOMASUR_VADH

# Build debug APK
.\gradlew.bat assembleDebug

# Install on connected device
$env:LOCALAPPDATA\Android\Sdk\platform-tools\adb.exe install -r app\build\outputs\apk\debug\app-debug.apk
```

## 🎯 Target Device
- OnePlus 13R (primary test device)
- Minimum: Android 7.0 (API 24)
- Target: Android 15 (API 35)

## 🏗 Architecture
- **Language**: C++17
- **Graphics**: OpenGL ES 2.0 (custom 2D renderer)
- **Platform**: Android NativeActivity
- **Audio**: OpenSL ES
- **Build**: CMake + Gradle + NDK

## 📁 Project Structure
```
ZomasurVadh/
├── app/
│   └── src/main/
│       ├── cpp/                    # Native C++ game code
│       │   ├── engine/            # Core engine (renderer, input, audio)
│       │   ├── game/              # Gameplay (player, weapons, zombies)
│       │   ├── ui/                # UI system (joystick, HUD, menus)
│       │   └── main.cpp           # Entry point
│       ├── java/.../GameActivity  # Android activity wrapper
│       ├── assets/                # Game assets (maps, textures, audio)
│       └── res/                   # Android resources
├── docs/                          # Documentation
├── tests/                         # Unit tests
└── README.md
```

## 🎮 Controls
- **Left joystick**: Move
- **Right joystick**: Aim
- **Fire button**: Shoot
- **Reload button**: Reload weapon
- **Sprint button**: Sprint (uses stamina)
- **Switch button**: Cycle weapons
- **Pause button**: Pause menu

## 📄 License
Original game. All code and placeholder assets created for this project.
