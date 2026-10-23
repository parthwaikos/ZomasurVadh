#pragma once

#include "MathUtils.h"
#include "Entity.h"
#include "TileMap.h"
#include "Projectile.h"

namespace Game {

class CollisionSystem {
public:
    static bool checkRectRect(const Engine::Rect& a, const Engine::Rect& b);
    static bool checkPointRect(const Engine::Vec2& point, const Engine::Rect& rect);
    static bool checkCircleRect(const Engine::Vec2& circleCenter, float radius, const Engine::Rect& rect);
    static bool checkCircleCircle(const Engine::Vec2& c1, float r1, const Engine::Vec2& c2, float r2);

    static bool checkProjectileEntity(const Projectile& projectile, const Entity& entity);
    static void resolveEntityTileMap(Entity& entity, const TileMap& tileMap);
    static void resolveEntityEntity(Entity& a, Entity& b);
};

} // namespace Game
