#pragma once

#include <GLES2/gl2.h>
#include "MathUtils.h"
#include <string>
#include <vector>

namespace Engine {

class Renderer;

enum class SpriteId {
    // Terrain / Environment
    TILE_STREET_ASPHALT,
    TILE_STREET_CRACKED,
    TILE_PAVEMENT_STONE,
    TILE_WALL_RUINED_BRICK,
    TILE_WALL_CONCRETE,
    TILE_WALL_TIN_ROOF,
    TILE_WATER_PUDDLE,
    TILE_LAB_METAL_FLOOR,
    TILE_LAB_WALL_PANEL,
    TILE_SNOW_GROUND,
    TILE_SNOW_BUNKER_WALL,

    // Urban Props & Obstacles
    PROP_CAR_AMBASSADOR,    // Ruined yellow-top Ambassador taxi (Pune theme)
    PROP_CAR_POLICE,        // Mumbai police cruiser with beacon bar
    PROP_BARRICADE_SANDBAG,
    PROP_CRATE_WOOD,
    PROP_CONTAINMENT_TUBE,  // Munnar glowing green tube
    PROP_LAB_CONSOLE,       // Munnar terminal
    PROP_BARREL_BIOHAZARD,

    // Characters (Vikram & Priya)
    CHAR_VIKRAM_IDLE,
    CHAR_VIKRAM_WALK1,
    CHAR_VIKRAM_WALK2,
    CHAR_PRIYA_IDLE,
    CHAR_PRIYA_WALK1,
    CHAR_PRIYA_WALK2,

    // Zombie Types & Walk Cycles
    ZOMBIE_WALKER_WALK1,
    ZOMBIE_WALKER_WALK2,
    ZOMBIE_RUNNER_WALK1,
    ZOMBIE_RUNNER_WALK2,
    ZOMBIE_SPITTER_WALK1,
    ZOMBIE_SPITTER_WALK2,
    ZOMBIE_ELITE_WALK1,
    ZOMBIE_ELITE_WALK2,
    ZOMBIE_BOSS_WALK1,
    ZOMBIE_BOSS_WALK2,

    // Decals & VFX
    DECAL_BLOOD_POOL1,
    DECAL_BLOOD_POOL2,
    DECAL_BLOOD_SPLATTER,
    VFX_MUZZLE_FLASH,
    VFX_SHELL_CASING,

    // Items & Icons
    ICON_MEDKIT,
    ICON_AMMO_CRATE,
    ICON_GRENADE,
    ICON_RADAR_BLIP_ZOMBIE,
    ICON_RADAR_BLIP_PLAYER,

    COUNT
};

struct SpriteUV {
    float u0, v0, u1, v1;
};

class TextureManager {
public:
    static TextureManager& getInstance() {
        static TextureManager instance;
        return instance;
    }

    bool init();
    void shutdown();

    void drawSprite(Renderer& renderer, SpriteId id, float x, float y, float w, float h,
                    float angleRad = 0.0f, float r = 1.0f, float g = 1.0f, float b = 1.0f, float a = 1.0f);

    const SpriteUV& getUV(SpriteId id) const {
        return mSpriteUVs[static_cast<size_t>(id)];
    }

    GLuint getAtlasTextureId() const { return mAtlasTexture; }

private:
    TextureManager() = default;
    ~TextureManager() { shutdown(); }
    TextureManager(const TextureManager&) = delete;
    TextureManager& operator=(const TextureManager&) = delete;

    void generateProceduralAtlas();

    GLuint mAtlasTexture = 0;
    int mAtlasWidth = 1024;
    int mAtlasHeight = 1024;
    std::vector<SpriteUV> mSpriteUVs;
    bool mInitialized = false;
};

} // namespace Engine
