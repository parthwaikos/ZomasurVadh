#include "TextureManager.h"
#include "Renderer.h"
#include "Log.h"
#include <cmath>
#include <cstring>
#include <algorithm>

namespace Engine {

// Simple deterministic PRNG for procedural texture generation
static uint32_t sSeed = 1337;
static uint32_t prng() {
    sSeed = sSeed * 1664525u + 1013904223u;
    return sSeed;
}
static float prngFloat() {
    return static_cast<float>(prng() & 0xFFFF) / 65535.0f;
}

bool TextureManager::init() {
    if (mInitialized) return true;

    generateProceduralAtlas();
    mInitialized = true;
    LOGI("TextureManager initialized successfully with 1024x1024 atlas (texture ID: %u)", mAtlasTexture);
    return true;
}

void TextureManager::shutdown() {
    if (mAtlasTexture) {
        glDeleteTextures(1, &mAtlasTexture);
        mAtlasTexture = 0;
    }
    mInitialized = false;
}

void TextureManager::drawSprite(Renderer& renderer, SpriteId id, float x, float y, float w, float h,
                                float angleRad, float r, float g, float b, float a) {
    if (!mInitialized || !mAtlasTexture) return;

    size_t idx = static_cast<size_t>(id);
    if (idx >= mSpriteUVs.size()) return;

    const SpriteUV& uv = mSpriteUVs[idx];
    renderer.drawSprite(mAtlasTexture, x, y, w, h, angleRad, uv.u0, uv.v0, uv.u1, uv.v1, r, g, b, a);
}

void TextureManager::generateProceduralAtlas() {
    const int W = mAtlasWidth;
    const int H = mAtlasHeight;
    std::vector<uint8_t> buffer(W * H * 4, 0);

    auto setPixel = [&](int px, int py, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        if (px < 0 || px >= W || py < 0 || py >= H) return;
        size_t idx = (static_cast<size_t>(py) * W + static_cast<size_t>(px)) * 4;
        buffer[idx + 0] = r;
        buffer[idx + 1] = g;
        buffer[idx + 2] = b;
        buffer[idx + 3] = a;
    };

    auto blendPixel = [&](int px, int py, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        if (px < 0 || px >= W || py < 0 || py >= H || a == 0) return;
        size_t idx = (static_cast<size_t>(py) * W + static_cast<size_t>(px)) * 4;
        float srcA = a / 255.0f;
        float dstA = buffer[idx + 3] / 255.0f;
        float outA = srcA + dstA * (1.0f - srcA);
        if (outA > 0.001f) {
            buffer[idx + 0] = static_cast<uint8_t>((r * srcA + buffer[idx + 0] * dstA * (1.0f - srcA)) / outA);
            buffer[idx + 1] = static_cast<uint8_t>((g * srcA + buffer[idx + 1] * dstA * (1.0f - srcA)) / outA);
            buffer[idx + 2] = static_cast<uint8_t>((b * srcA + buffer[idx + 2] * dstA * (1.0f - srcA)) / outA);
            buffer[idx + 3] = static_cast<uint8_t>(outA * 255.0f);
        }
    };

    auto fillRect = [&](int x0, int y0, int w, int h, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        for (int y = y0; y < y0 + h; ++y) {
            for (int x = x0; x < x0 + w; ++x) {
                blendPixel(x, y, r, g, b, a);
            }
        }
    };

    auto fillCircle = [&](int cx, int cy, int radius, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        int r2 = radius * radius;
        for (int dy = -radius; dy <= radius; ++dy) {
            for (int dx = -radius; dx <= radius; ++dx) {
                if (dx * dx + dy * dy <= r2) {
                    blendPixel(cx + dx, cy + dy, r, g, b, a);
                }
            }
        }
    };

    // Subdivide atlas into 16x16 cells of 64x64 pixels
    const int CELL_SIZE = 64;
    mSpriteUVs.resize(static_cast<size_t>(SpriteId::COUNT));

    auto getCellRect = [&](int cellIndex) {
        int col = cellIndex % 16;
        int row = cellIndex / 16;
        return std::make_pair(col * CELL_SIZE, row * CELL_SIZE);
    };

    auto registerSprite = [&](SpriteId id, int cellIndex, int spanW = 1, int spanH = 1) {
        auto [cx, cy] = getCellRect(cellIndex);
        float u0 = (cx + 0.5f) / static_cast<float>(W);
        float v0 = (cy + 0.5f) / static_cast<float>(H);
        float u1 = (cx + spanW * CELL_SIZE - 0.5f) / static_cast<float>(W);
        float v1 = (cy + spanH * CELL_SIZE - 0.5f) / static_cast<float>(H);
        mSpriteUVs[static_cast<size_t>(id)] = {u0, v0, u1, v1};
        return std::make_pair(cx, cy);
    };

    // ==========================================
    // 1. TERRAIN TILES
    // ==========================================
    // TILE_STREET_ASPHALT (Cell 0)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_STREET_ASPHALT, 0);
        for (int py = 0; py < CELL_SIZE; ++py) {
            for (int px = 0; px < CELL_SIZE; ++px) {
                uint8_t noise = static_cast<uint8_t>(prngFloat() * 24.0f);
                uint8_t base = 48 + noise;
                setPixel(x + px, y + py, base, base + 2, base + 4, 255);
            }
        }
        // Curb border
        fillRect(x, y, CELL_SIZE, 3, 70, 72, 75, 255);
        fillRect(x, y + CELL_SIZE - 3, CELL_SIZE, 3, 30, 30, 32, 255);
    }

    // TILE_STREET_CRACKED (Cell 1)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_STREET_CRACKED, 1);
        for (int py = 0; py < CELL_SIZE; ++py) {
            for (int px = 0; px < CELL_SIZE; ++px) {
                uint8_t noise = static_cast<uint8_t>(prngFloat() * 28.0f);
                uint8_t base = 44 + noise;
                setPixel(x + px, y + py, base + 4, base, base, 255);
            }
        }
        // Fissure cracks
        for (int i = 0; i < 40; ++i) {
            int cx = 10 + static_cast<int>(prngFloat() * 44.0f);
            int cy = 10 + static_cast<int>(prngFloat() * 44.0f);
            fillCircle(x + cx, y + cy, 2, 18, 15, 15, 240);
        }
        // Blood stain
        fillCircle(x + 36, y + 28, 10, 85, 12, 12, 180);
    }

    // TILE_PAVEMENT_STONE (Cell 2)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_PAVEMENT_STONE, 2);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 50, 48, 45, 255);
        // Cobblestone grid
        for (int r = 0; r < 4; ++r) {
            int rowY = y + r * 16;
            int offset = (r % 2 == 0) ? 0 : 8;
            for (int c = 0; c < 5; ++c) {
                int colX = x + c * 16 - offset;
                fillRect(colX + 2, rowY + 2, 12, 12, 90, 85, 78, 255);
                fillRect(colX + 3, rowY + 3, 10, 3, 115, 110, 100, 255);
            }
        }
    }

    // TILE_WALL_RUINED_BRICK (Cell 3)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_WALL_RUINED_BRICK, 3);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 65, 30, 25, 255);
        // Brick rows
        for (int r = 0; r < 8; ++r) {
            int by = y + r * 8;
            fillRect(x, by, CELL_SIZE, 2, 35, 20, 18, 255); // Mortar line
            int shift = (r % 2 == 0) ? 0 : 10;
            for (int c = 0; c < 4; ++c) {
                int bx = x + c * 20 - shift;
                fillRect(bx + 1, by + 2, 18, 5, 120, 48, 35, 255);
                fillRect(bx + 2, by + 2, 16, 2, 150, 70, 50, 255); // Brick highlight
            }
        }
        // Concrete top rim
        fillRect(x, y, CELL_SIZE, 5, 160, 155, 145, 255);
    }

    // TILE_WALL_CONCRETE (Cell 4)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_WALL_CONCRETE, 4);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 75, 78, 82, 255);
        // Weathered panels
        fillRect(x + 2, y + 2, CELL_SIZE - 4, CELL_SIZE - 4, 95, 98, 102, 255);
        fillRect(x + 4, y + 4, CELL_SIZE - 8, 4, 130, 135, 140, 255);
        // Rebar seam
        for (int i = 8; i < CELL_SIZE; i += 16) {
            fillCircle(x + 8, y + i, 3, 40, 35, 30, 255);
            fillCircle(x + CELL_SIZE - 8, y + i, 3, 40, 35, 30, 255);
        }
    }

    // TILE_WALL_TIN_ROOF (Cell 5) - Pune corrugated tin roof
    {
        auto [x, y] = registerSprite(SpriteId::TILE_WALL_TIN_ROOF, 5);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 80, 50, 35, 255);
        // Corrugation ridges
        for (int c = 0; c < CELL_SIZE; c += 8) {
            fillRect(x + c, y, 3, CELL_SIZE, 130, 95, 65, 255);
            fillRect(x + c + 3, y, 2, CELL_SIZE, 175, 145, 110, 255);
            fillRect(x + c + 5, y, 3, CELL_SIZE, 60, 40, 25, 255);
        }
        // Rust streaks
        fillRect(x + 12, y + 8, 18, 30, 140, 55, 25, 200);
        fillRect(x + 36, y + 20, 22, 38, 160, 65, 30, 220);
    }

    // TILE_WATER_PUDDLE (Cell 6)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_WATER_PUDDLE, 6);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 35, 38, 42, 255); // Wet asphalt ground
        fillCircle(x + 32, y + 32, 24, 25, 55, 90, 240);       // Main water puddle
        fillCircle(x + 30, y + 30, 18, 35, 75, 125, 240);      // Deeper center
        fillCircle(x + 26, y + 26, 8, 80, 140, 190, 180);      // Sky reflection highlight
    }

    // TILE_LAB_METAL_FLOOR (Cell 7) - Munnar Lab
    {
        auto [x, y] = registerSprite(SpriteId::TILE_LAB_METAL_FLOOR, 7);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 40, 50, 58, 255);
        // Metal grating
        for (int i = 0; i < CELL_SIZE; i += 8) {
            fillRect(x + i, y, 1, CELL_SIZE, 70, 85, 95, 255);
            fillRect(x, y + i, CELL_SIZE, 1, 70, 85, 95, 255);
        }
        // Cyan LED cable stripe
        fillRect(x + 28, y, 8, CELL_SIZE, 20, 30, 35, 255);
        fillRect(x + 31, y, 2, CELL_SIZE, 40, 220, 200, 255);
    }

    // TILE_LAB_WALL_PANEL (Cell 8)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_LAB_WALL_PANEL, 8);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 30, 38, 48, 255);
        fillRect(x + 4, y + 4, CELL_SIZE - 8, CELL_SIZE - 8, 55, 68, 82, 255);
        fillRect(x + 10, y + 10, CELL_SIZE - 20, 16, 20, 25, 35, 255);
        // Status diode
        fillCircle(x + 20, y + 18, 3, 50, 255, 120, 255);
    }

    // TILE_SNOW_GROUND (Cell 9) - Manali Snow
    {
        auto [x, y] = registerSprite(SpriteId::TILE_SNOW_GROUND, 9);
        for (int py = 0; py < CELL_SIZE; ++py) {
            for (int px = 0; px < CELL_SIZE; ++px) {
                uint8_t noise = static_cast<uint8_t>(prngFloat() * 18.0f);
                setPixel(x + px, y + py, 215 + noise, 225 + noise, 240, 255);
            }
        }
        // Frozen gravel patch
        fillCircle(x + 42, y + 36, 6, 80, 85, 95, 220);
    }

    // TILE_SNOW_BUNKER_WALL (Cell 10)
    {
        auto [x, y] = registerSprite(SpriteId::TILE_SNOW_BUNKER_WALL, 10);
        fillRect(x, y, CELL_SIZE, CELL_SIZE, 45, 52, 60, 255);
        fillRect(x + 2, y + 2, CELL_SIZE - 4, CELL_SIZE - 4, 65, 75, 85, 255);
        // Frost / snow rim
        fillRect(x, y, CELL_SIZE, 8, 220, 230, 245, 255);
    }

    // ==========================================
    // 2. URBAN PROPS & VEHICLES (Spans 1 or 2 cells)
    // ==========================================
    // PROP_CAR_AMBASSADOR (Cell 16, span 2 cells wide = 128x64)
    {
        auto [x, y] = registerSprite(SpriteId::PROP_CAR_AMBASSADOR, 16, 2, 1);
        int cw = 120;
        int ch = 56;
        int ox = x + 4;
        int oy = y + 4;

        // Tires
        fillRect(ox + 12, oy - 2, 22, 6, 20, 20, 20, 255);
        fillRect(ox + 86, oy - 2, 22, 6, 20, 20, 20, 255);
        fillRect(ox + 12, oy + ch - 4, 22, 6, 20, 20, 20, 255);
        fillRect(ox + 86, oy + ch - 4, 22, 6, 20, 20, 20, 255);

        // Body base: Weathered rust/orange (Ambassador taxi body)
        fillRect(ox, oy, cw, ch, 195, 95, 25, 255);
        // Front and rear curved bumpers
        fillRect(ox - 3, oy + 8, 5, ch - 16, 160, 165, 170, 255);
        fillRect(ox + cw - 2, oy + 8, 5, ch - 16, 160, 165, 170, 255);

        // Classic Indian Yellow Roof
        fillRect(ox + 35, oy + 8, 48, ch - 16, 235, 185, 20, 255);
        fillRect(ox + 38, oy + 11, 42, ch - 22, 255, 215, 30, 255);

        // Windshield (front right) & rear glass
        fillRect(ox + 84, oy + 12, 12, ch - 24, 45, 65, 80, 255);
        fillRect(ox + 22, oy + 12, 12, ch - 24, 40, 55, 70, 255);

        // Headlights
        fillCircle(ox + cw - 2, oy + 12, 4, 255, 245, 160, 255);
        fillCircle(ox + cw - 2, oy + ch - 12, 4, 255, 245, 160, 255);
    }

    // PROP_CAR_POLICE (Cell 18, span 2 cells wide = 128x64)
    {
        auto [x, y] = registerSprite(SpriteId::PROP_CAR_POLICE, 18, 2, 1);
        int cw = 120;
        int ch = 56;
        int ox = x + 4;
        int oy = y + 4;

        // Tires
        fillRect(ox + 12, oy - 2, 22, 6, 20, 20, 20, 255);
        fillRect(ox + 86, oy - 2, 22, 6, 20, 20, 20, 255);
        fillRect(ox + 12, oy + ch - 4, 22, 6, 20, 20, 20, 255);
        fillRect(ox + 86, oy + ch - 4, 22, 6, 20, 20, 20, 255);

        // Body: White with dark navy sides
        fillRect(ox, oy, cw, ch, 235, 238, 242, 255);
        fillRect(ox + 15, oy, 90, 8, 25, 40, 75, 255);
        fillRect(ox + 15, oy + ch - 8, 90, 8, 25, 40, 75, 255);

        // Windshields
        fillRect(ox + 84, oy + 10, 12, ch - 20, 50, 75, 100, 255);
        fillRect(ox + 22, oy + 10, 12, ch - 20, 45, 65, 85, 255);

        // Emergency Lightbar (Half Blue, Half Red)
        fillRect(ox + 50, oy + ch / 2 - 12, 8, 11, 230, 25, 25, 255); // Red strobe
        fillRect(ox + 50, oy + ch / 2 + 1, 8, 11, 25, 95, 245, 255);  // Blue strobe
        fillRect(ox + 52, oy + ch / 2 - 2, 4, 4, 255, 255, 255, 255); // Center siren
    }

    // PROP_BARRICADE_SANDBAG (Cell 20)
    {
        auto [x, y] = registerSprite(SpriteId::PROP_BARRICADE_SANDBAG, 20);
        // 3 stacked burlap sandbag rows
        for (int r = 0; r < 3; ++r) {
            int sy = y + 10 + r * 14;
            for (int c = 0; c < 3; ++c) {
                int sx = x + 4 + c * 18;
                fillRect(sx, sy, 16, 12, 140, 125, 85, 255);
                fillRect(sx + 2, sy + 2, 12, 3, 175, 160, 115, 255); // Highlight
                fillRect(sx + 1, sy + 10, 14, 2, 90, 80, 50, 255);   // Shadow
            }
        }
    }

    // PROP_CONTAINMENT_TUBE (Cell 21) - Munnar Specimen Tank
    {
        auto [x, y] = registerSprite(SpriteId::PROP_CONTAINMENT_TUBE, 21);
        // Base & Cap
        fillRect(x + 10, y + 4, 44, 8, 110, 120, 130, 255);
        fillRect(x + 10, y + 52, 44, 8, 110, 120, 130, 255);
        // Glass chamber with glowing toxic green fluid
        fillRect(x + 14, y + 12, 36, 40, 20, 180, 80, 220);
        fillRect(x + 20, y + 16, 24, 32, 50, 240, 120, 240);
        // Specimen silhouette inside
        fillCircle(x + 32, y + 30, 8, 15, 60, 30, 255);
    }

    // PROP_LAB_CONSOLE (Cell 22)
    {
        auto [x, y] = registerSprite(SpriteId::PROP_LAB_CONSOLE, 22);
        // Desk
        fillRect(x + 6, y + 12, 52, 40, 45, 52, 62, 255);
        // Dual CRT Monitors
        fillRect(x + 10, y + 16, 18, 14, 20, 160, 140, 255);
        fillRect(x + 34, y + 16, 18, 14, 20, 180, 60, 255);
        // Keyboard
        fillRect(x + 16, y + 36, 32, 10, 95, 105, 115, 255);
    }

    // ==========================================
    // 3. CHARACTERS: VIKRAM & PRIYA
    // ==========================================
    auto drawSurvivor = [&](int cellIndex, bool isFemale, int walkFrame) {
        auto [x, y] = getCellRect(cellIndex);
        int cx = x + 32;
        int cy = y + 32;

        // Boots (animated by walkFrame)
        int bootOffset = (walkFrame == 1) ? 5 : ((walkFrame == 2) ? -5 : 0);
        fillRect(cx - 14, cy + 12 + bootOffset, 8, 12, 30, 28, 26, 255);
        fillRect(cx + 6,  cy + 12 - bootOffset, 8, 12, 30, 28, 26, 255);

        // Torso / Tactical Vest
        if (!isFemale) {
            // Vikram: Olive military vest
            fillRect(cx - 16, cy - 8, 32, 22, 65, 80, 45, 255);
            fillRect(cx - 12, cy - 6, 24, 18, 85, 105, 60, 255);
            // Ammo pouches on chest
            fillRect(cx - 10, cy + 2, 8, 8, 45, 55, 30, 255);
            fillRect(cx + 2,  cy + 2, 8, 8, 45, 55, 30, 255);
        } else {
            // Priya: Midnight spec-ops vest
            fillRect(cx - 14, cy - 8, 28, 20, 35, 45, 65, 255);
            fillRect(cx - 11, cy - 6, 22, 16, 50, 65, 90, 255);
        }

        // Head & Hair
        fillCircle(cx, cy - 4, 11, 215, 175, 145, 255); // Face skin
        if (!isFemale) {
            fillCircle(cx, cy - 7, 10, 30, 25, 22, 255); // Short dark hair
        } else {
            fillCircle(cx, cy - 8, 11, 20, 18, 16, 255); // Ponytail hair
            fillRect(cx - 3, cy - 18, 6, 8, 20, 18, 16, 255);
        }

        // Muscular arms extending forward to hold weapon
        fillRect(cx + 12, cy - 4, 16, 6, 200, 160, 130, 255);
        fillRect(cx + 8,  cy - 12, 12, 6, 200, 160, 130, 255);

        // Tactical assault rifle / weapon in hands
        fillRect(cx + 10, cy - 2, 24, 5, 35, 38, 42, 255);  // Rifle body
        fillRect(cx + 34, cy - 1, 10, 3, 20, 22, 25, 255);  // Barrel
        fillRect(cx + 20, cy + 3, 5, 8, 45, 30, 20, 255);   // Curved magazine
    };

    // Register Vikram frames (Row 2, Cells 32, 33, 34)
    registerSprite(SpriteId::CHAR_VIKRAM_IDLE, 32);
    drawSurvivor(32, false, 0);

    registerSprite(SpriteId::CHAR_VIKRAM_WALK1, 33);
    drawSurvivor(33, false, 1);

    registerSprite(SpriteId::CHAR_VIKRAM_WALK2, 34);
    drawSurvivor(34, false, 2);

    // Register Priya frames (Row 2, Cells 35, 36, 37)
    registerSprite(SpriteId::CHAR_PRIYA_IDLE, 35);
    drawSurvivor(35, true, 0);

    registerSprite(SpriteId::CHAR_PRIYA_WALK1, 36);
    drawSurvivor(36, true, 1);

    registerSprite(SpriteId::CHAR_PRIYA_WALK2, 37);
    drawSurvivor(37, true, 2);

    // ==========================================
    // 4. ZOMBIE TYPES & HORDES
    // ==========================================
    auto drawZombie = [&](int cellIndex, int type, int walkFrame) {
        auto [x, y] = getCellRect(cellIndex);
        int cx = x + 32;
        int cy = y + 32;

        int legOffset = (walkFrame == 1) ? 6 : -6;

        if (type == 0) {
            // WALKER: Rotting grey-green zombie in torn civilian shirt
            fillRect(cx - 12, cy + 10 + legOffset, 7, 10, 45, 50, 60, 255); // Torn pants
            fillRect(cx + 5,  cy + 10 - legOffset, 7, 10, 45, 50, 60, 255);

            fillRect(cx - 15, cy - 8, 30, 20, 140, 50, 50, 255); // Torn red/plaid shirt
            fillRect(cx - 8,  cy - 2, 16, 12, 110, 140, 100, 255); // Decaying chest flesh
            fillCircle(cx, cy + 2, 4, 90, 15, 15, 255); // Blood wound

            fillCircle(cx, cy - 6, 11, 125, 155, 115, 255); // Sickly green head
            fillCircle(cx - 4, cy - 7, 2, 240, 30, 30, 255); // Glowing red infected eyes
            fillCircle(cx + 4, cy - 7, 2, 240, 30, 30, 255);

            // Reaching decayed arms
            fillRect(cx + 10, cy - 4, 18, 5, 115, 145, 105, 255);
            fillRect(cx + 8,  cy - 12, 18, 5, 115, 145, 105, 255);
            fillCircle(cx + 28, cy - 2, 3, 85, 20, 20, 255); // Bloody claws
            fillCircle(cx + 26, cy - 10, 3, 85, 20, 20, 255);
        } else if (type == 1) {
            // RUNNER: Agile, bloody, predatory infected
            fillRect(cx - 10, cy + 12 + legOffset * 2, 6, 14, 30, 30, 35, 255);
            fillRect(cx + 4,  cy + 12 - legOffset * 2, 6, 14, 30, 30, 35, 255);

            fillRect(cx - 12, cy - 6, 24, 18, 80, 30, 30, 255);
            fillCircle(cx, cy - 6, 9, 140, 130, 120, 255);
            fillCircle(cx - 3, cy - 7, 3, 255, 10, 10, 255); // Fierce crimson eyes
            fillCircle(cx + 3, cy - 7, 3, 255, 10, 10, 255);

            // Long sharp claws
            fillRect(cx + 8,  cy - 2, 22, 4, 150, 120, 110, 255);
            fillRect(cx + 6,  cy - 10, 22, 4, 150, 120, 110, 255);
        } else if (type == 2) {
            // SPITTER: Bloated toxic green pustules
            fillRect(cx - 14, cy + 10, 8, 12, 40, 55, 45, 255);
            fillRect(cx + 6,  cy + 10, 8, 12, 40, 55, 45, 255);

            fillRect(cx - 18, cy - 10, 36, 24, 75, 125, 60, 255);
            // Glowing radioactive pustules
            fillCircle(cx - 10, cy - 4, 6, 60, 255, 80, 255);
            fillCircle(cx + 10, cy - 2, 7, 80, 255, 90, 255);
            fillCircle(cx, cy + 4, 5, 50, 240, 70, 255);

            fillCircle(cx, cy - 8, 10, 85, 145, 75, 255);
        } else if (type == 3) {
            // ZOMASUR BOSS: Massive hulking mutated brute
            fillRect(cx - 24, cy - 16, 48, 36, 60, 35, 35, 255); // Heavy torso
            fillRect(cx - 20, cy - 12, 40, 30, 85, 45, 45, 255);

            // Jagged bone spikes on shoulders
            fillRect(cx - 28, cy - 14, 8, 6, 210, 195, 160, 255);
            fillRect(cx + 20, cy - 14, 8, 6, 210, 195, 160, 255);

            fillCircle(cx, cy - 12, 14, 55, 30, 30, 255); // Giant mutated head
            fillCircle(cx - 5, cy - 13, 3, 255, 0, 0, 255);
            fillCircle(cx + 5, cy - 13, 3, 255, 0, 0, 255);

            // Massive club arms
            fillRect(cx + 18, cy - 6, 24, 12, 75, 40, 40, 255);
            fillRect(cx - 6,  cy + 14, 20, 12, 75, 40, 40, 255);
        } else if (type == 4) {
            // ELITE STALKER: Armored midnight-indigo hunter with glowing violet/cyan eyes & blade claws
            fillRect(cx - 12, cy + 10 + legOffset, 7, 12, 25, 25, 45, 255);
            fillRect(cx + 5,  cy + 10 - legOffset, 7, 12, 25, 25, 45, 255);

            fillRect(cx - 16, cy - 10, 32, 22, 45, 35, 85, 255); // Armored tactical vest
            fillRect(cx - 12, cy - 8,  24, 18, 70, 50, 130, 255);
            fillRect(cx - 18, cy - 8,  6,  10, 130, 90, 210, 255); // Shoulder armor
            fillRect(cx + 12, cy - 8,  6,  10, 130, 90, 210, 255);

            fillCircle(cx, cy - 7, 10, 80, 70, 120, 255); // Pale violet head
            fillCircle(cx - 4, cy - 8, 2, 100, 245, 255, 255); // Electric cyan glowing eyes
            fillCircle(cx + 4, cy - 8, 2, 100, 245, 255, 255);

            // Razor claws
            fillRect(cx + 10, cy - 3, 22, 4, 190, 195, 220, 255);
            fillRect(cx + 8,  cy - 11, 22, 4, 190, 195, 220, 255);
        }
    };

    // Walkers (Cells 48, 49)
    registerSprite(SpriteId::ZOMBIE_WALKER_WALK1, 48);
    drawZombie(48, 0, 1);
    registerSprite(SpriteId::ZOMBIE_WALKER_WALK2, 49);
    drawZombie(49, 0, 2);

    // Runners (Cells 50, 51)
    registerSprite(SpriteId::ZOMBIE_RUNNER_WALK1, 50);
    drawZombie(50, 1, 1);
    registerSprite(SpriteId::ZOMBIE_RUNNER_WALK2, 51);
    drawZombie(51, 1, 2);

    // Spitters / Brute Tanks (Cells 52, 53)
    registerSprite(SpriteId::ZOMBIE_SPITTER_WALK1, 52);
    drawZombie(52, 2, 1);
    registerSprite(SpriteId::ZOMBIE_SPITTER_WALK2, 53);
    drawZombie(53, 2, 2);

    // Boss (Cells 54, 55)
    registerSprite(SpriteId::ZOMBIE_BOSS_WALK1, 54);
    drawZombie(54, 3, 1);
    registerSprite(SpriteId::ZOMBIE_BOSS_WALK2, 55);
    drawZombie(55, 3, 2);

    // Elite Stalkers (Cells 56, 57)
    registerSprite(SpriteId::ZOMBIE_ELITE_WALK1, 56);
    drawZombie(56, 4, 1);
    registerSprite(SpriteId::ZOMBIE_ELITE_WALK2, 57);
    drawZombie(57, 4, 2);

    // ==========================================
    // 5. DECALS, VFX & ICONS
    // ==========================================
    // DECAL_BLOOD_POOL1 (Cell 64)
    {
        auto [x, y] = registerSprite(SpriteId::DECAL_BLOOD_POOL1, 64);
        int cx = x + 32;
        int cy = y + 32;
        fillCircle(cx, cy, 20, 120, 15, 15, 230);
        fillCircle(cx + 10, cy - 5, 12, 90, 10, 10, 220);
        fillCircle(cx - 12, cy + 8, 8, 140, 20, 20, 210);
        fillCircle(cx + 18, cy + 14, 4, 110, 12, 12, 200);
    }

    // DECAL_BLOOD_POOL2 (Cell 65)
    {
        auto [x, y] = registerSprite(SpriteId::DECAL_BLOOD_POOL2, 65);
        int cx = x + 32;
        int cy = y + 32;
        fillCircle(cx, cy, 16, 110, 12, 12, 220);
        fillCircle(cx - 8, cy - 10, 10, 130, 18, 18, 200);
        fillCircle(cx + 14, cy + 6, 7, 95, 10, 10, 210);
    }

    // DECAL_BLOOD_SPLATTER (Cell 66)
    {
        auto [x, y] = registerSprite(SpriteId::DECAL_BLOOD_SPLATTER, 66);
        for (int i = 0; i < 24; ++i) {
            int bx = x + 10 + static_cast<int>(prngFloat() * 44.0f);
            int by = y + 10 + static_cast<int>(prngFloat() * 44.0f);
            fillCircle(bx, by, 2 + (i % 3), 130, 15, 15, 230);
        }
    }

    // VFX_MUZZLE_FLASH (Cell 67)
    {
        auto [x, y] = registerSprite(SpriteId::VFX_MUZZLE_FLASH, 67);
        int cx = x + 32;
        int cy = y + 32;
        fillCircle(cx, cy, 22, 255, 140, 20, 220);
        fillCircle(cx, cy, 14, 255, 220, 60, 255);
        fillCircle(cx, cy, 6,  255, 255, 220, 255);
        // Star spikes
        fillRect(cx - 24, cy - 2, 48, 4, 255, 200, 40, 255);
        fillRect(cx - 2, cy - 24, 4, 48, 255, 200, 40, 255);
    }

    // VFX_SHELL_CASING (Cell 68)
    {
        auto [x, y] = registerSprite(SpriteId::VFX_SHELL_CASING, 68);
        fillRect(x + 24, y + 28, 16, 8, 225, 185, 45, 255);
        fillRect(x + 22, y + 27, 3, 10, 180, 140, 30, 255);
    }

    // ICON_MEDKIT (Cell 69)
    {
        auto [x, y] = registerSprite(SpriteId::ICON_MEDKIT, 69);
        fillRect(x + 10, y + 14, 44, 36, 235, 235, 240, 255); // White case
        fillRect(x + 12, y + 16, 40, 32, 250, 250, 252, 255);
        // Red cross
        fillRect(x + 28, y + 22, 8, 20, 220, 30, 30, 255);
        fillRect(x + 22, y + 28, 20, 8, 220, 30, 30, 255);
    }

    // ICON_AMMO_CRATE (Cell 70)
    {
        auto [x, y] = registerSprite(SpriteId::ICON_AMMO_CRATE, 70);
        fillRect(x + 10, y + 16, 44, 32, 70, 85, 50, 255);   // Olive box
        fillRect(x + 12, y + 18, 40, 28, 90, 110, 65, 255);
        // Gold bullets icon on crate
        fillRect(x + 24, y + 24, 4, 16, 230, 190, 40, 255);
        fillRect(x + 30, y + 24, 4, 16, 230, 190, 40, 255);
        fillRect(x + 36, y + 24, 4, 16, 230, 190, 40, 255);
    }

    // ICON_GRENADE (Cell 71)
    {
        auto [x, y] = registerSprite(SpriteId::ICON_GRENADE, 71);
        fillCircle(x + 32, y + 36, 16, 50, 75, 40, 255); // Green pineapple
        fillRect(x + 28, y + 14, 8, 8, 120, 125, 130, 255);
        fillCircle(x + 38, y + 16, 4, 180, 185, 190, 255); // Pin ring
    }

    // ICON_RADAR_BLIP_ZOMBIE (Cell 72)
    {
        auto [x, y] = registerSprite(SpriteId::ICON_RADAR_BLIP_ZOMBIE, 72);
        fillCircle(x + 32, y + 32, 14, 255, 30, 30, 90);
        fillCircle(x + 32, y + 32, 8,  255, 50, 50, 180);
        fillCircle(x + 32, y + 32, 4,  255, 220, 220, 255);
    }

    // ICON_RADAR_BLIP_PLAYER (Cell 73)
    {
        auto [x, y] = registerSprite(SpriteId::ICON_RADAR_BLIP_PLAYER, 73);
        fillCircle(x + 32, y + 32, 12, 30, 255, 80, 120);
        fillCircle(x + 32, y + 32, 6,  50, 255, 100, 255);
        // Forward pointer
        fillRect(x + 30, y + 16, 4, 10, 255, 255, 255, 255);
    }

    // Upload to OpenGL ES 2.0 Texture
    glGenTextures(1, &mAtlasTexture);
    glBindTexture(GL_TEXTURE_2D, mAtlasTexture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, W, H, 0, GL_RGBA, GL_UNSIGNED_BYTE, buffer.data());
    glBindTexture(GL_TEXTURE_2D, 0);

    LOGI("Generated 1024x1024 Procedural Sprite Atlas with %zu sprites", mSpriteUVs.size());
}

} // namespace Engine
