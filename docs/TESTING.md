# Testing — Zomasur Vadh

## Test Categories

### Build Verification
| Test | Status | Notes |
|------|--------|-------|
| Gradle sync | ⬜ | Pending first build |
| assembleDebug | ⬜ | Pending first build |
| Native compilation (arm64-v8a) | ⬜ | Pending |
| Native compilation (armeabi-v7a) | ⬜ | Pending |
| APK packaging | ⬜ | Pending |

### Device Testing (OnePlus 13R)
| Test | Status | Notes |
|------|--------|-------|
| APK install | ⬜ | Device not connected |
| App launch | ⬜ | |
| OpenGL ES rendering | ⬜ | |
| Touch input | ⬜ | |
| Landscape orientation | ⬜ | |
| Android lifecycle | ⬜ | |
| Save/load persistence | ⬜ | |

### Unit Tests (Planned)
| System | Test | Status |
|--------|------|--------|
| Player | Damage/death | ⬜ |
| Weapon | Fire rate, reload, ammo | ⬜ |
| Zombie | FSM transitions | ⬜ |
| Collision | AABB intersection | ⬜ |
| Pickup | Item collection | ⬜ |
| SaveManager | Save/load round trip | ⬜ |
| Economy | Currency validation | ⬜ |

## Known Limitations
- Placeholder graphics only (colored shapes)
- No text rendering yet (labels shown as colored indicators)
- Audio stubs (OpenSL ES initialized but no sound data loaded)
- No real-device testing yet
