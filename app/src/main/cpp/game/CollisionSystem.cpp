#include "CollisionSystem.h"
#include <algorithm>
#include <cmath>

namespace Game {

bool CollisionSystem::checkRectRect(const Engine::Rect& a, const Engine::Rect& b) {
    return a.intersects(b);
}

bool CollisionSystem::checkPointRect(const Engine::Vec2& point, const Engine::Rect& rect) {
    return rect.contains(point);
}

bool CollisionSystem::checkCircleRect(const Engine::Vec2& circleCenter, float radius, const Engine::Rect& rect) {
    float closestX = Engine::clamp(circleCenter.x, rect.x, rect.x + rect.w);
    float closestY = Engine::clamp(circleCenter.y, rect.y, rect.y + rect.h);

    float distX = circleCenter.x - closestX;
    float distY = circleCenter.y - closestY;

    return (distX * distX + distY * distY) <= (radius * radius);
}

bool CollisionSystem::checkCircleCircle(const Engine::Vec2& c1, float r1, const Engine::Vec2& c2, float r2) {
    float totalRadius = r1 + r2;
    return c1.distanceSquared(c2) <= (totalRadius * totalRadius);
}

bool CollisionSystem::checkProjectileEntity(const Projectile& projectile, const Entity& entity) {
    if (!projectile.isActive() || !entity.isActive()) {
        return false;
    }
    return projectile.getBounds().intersects(entity.getBounds());
}

void CollisionSystem::resolveEntityTileMap(Entity& entity, const TileMap& tileMap) {
    if (!entity.isActive()) return;

    Engine::Rect bounds = entity.getBounds();

    int minTileX = std::max(0, static_cast<int>(bounds.x / TileMap::TILE_SIZE));
    int maxTileX = std::min(tileMap.getWidth() - 1, static_cast<int>((bounds.x + bounds.w) / TileMap::TILE_SIZE));
    int minTileY = std::max(0, static_cast<int>(bounds.y / TileMap::TILE_SIZE));
    int maxTileY = std::min(tileMap.getHeight() - 1, static_cast<int>((bounds.y + bounds.h) / TileMap::TILE_SIZE));

    for (int ty = minTileY; ty <= maxTileY; ++ty) {
        for (int tx = minTileX; tx <= maxTileX; ++tx) {
            if (!tileMap.isWalkableTile(tx, ty)) {
                Engine::Rect tileRect(
                    static_cast<float>(tx) * TileMap::TILE_SIZE,
                    static_cast<float>(ty) * TileMap::TILE_SIZE,
                    TileMap::TILE_SIZE,
                    TileMap::TILE_SIZE
                );

                if (bounds.intersects(tileRect)) {
                    float overlapLeft = (bounds.x + bounds.w) - tileRect.x;
                    float overlapRight = (tileRect.x + tileRect.w) - bounds.x;
                    float overlapTop = (bounds.y + bounds.h) - tileRect.y;
                    float overlapBottom = (tileRect.y + tileRect.h) - bounds.y;

                    float minX = (overlapLeft < overlapRight) ? -overlapLeft : overlapRight;
                    float minY = (overlapTop < overlapBottom) ? -overlapTop : overlapBottom;

                    Engine::Vec2 pos = entity.getPosition();
                    if (std::abs(minX) < std::abs(minY)) {
                        pos.x += minX;
                    } else {
                        pos.y += minY;
                    }
                    entity.setPosition(pos);
                    bounds = entity.getBounds();
                }
            }
        }
    }

    // World border constraint
    Engine::Vec2 curPos = entity.getPosition();
    float maxWorldX = tileMap.getWorldWidth() - bounds.w;
    float maxWorldY = tileMap.getWorldHeight() - bounds.h;

    if (curPos.x < 0.0f) curPos.x = 0.0f;
    if (curPos.y < 0.0f) curPos.y = 0.0f;
    if (curPos.x > maxWorldX) curPos.x = maxWorldX;
    if (curPos.y > maxWorldY) curPos.y = maxWorldY;
    entity.setPosition(curPos);
}

void CollisionSystem::resolveEntityEntity(Entity& a, Entity& b) {
    if (!a.isActive() || !b.isActive()) return;

    Engine::Rect boundsA = a.getBounds();
    Engine::Rect boundsB = b.getBounds();

    if (!boundsA.intersects(boundsB)) return;

    Engine::Vec2 centerA = a.getCenter();
    Engine::Vec2 centerB = b.getCenter();
    Engine::Vec2 diff = centerA - centerB;
    float dist = diff.length();

    float minDist = (boundsA.w + boundsB.w) * 0.45f;
    if (dist < 1e-4f) {
        diff = Engine::Vec2(1.0f, 0.0f);
        dist = 1.0f;
    }

    if (dist < minDist) {
        float pushDist = (minDist - dist) * 0.5f;
        Engine::Vec2 push = (diff / dist) * pushDist;

        a.setPosition(a.getPosition() + push);
        b.setPosition(b.getPosition() - push);
    }
}

} // namespace Game
