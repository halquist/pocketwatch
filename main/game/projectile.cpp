#include "projectile.hpp"
#include "world.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

namespace {

float distPointToSegment(float px, float pz,
                         float ax, float az, float bx, float bz) {
    float segDx = bx - ax;
    float segDz = bz - az;
    float segLen2 = segDx * segDx + segDz * segDz;
    if (segLen2 < 0.01f) {
        float dx = px - ax;
        float dz = pz - az;
        return sqrtf(dx * dx + dz * dz);
    }
    float t = ((px - ax) * segDx + (pz - az) * segDz) / segLen2;
    if (t < 0.0f) t = 0.0f;
    else if (t > 1.0f) t = 1.0f;
    float cx = ax + t * segDx;
    float cz = az + t * segDz;
    float dx = px - cx;
    float dz = pz - cz;
    return sqrtf(dx * dx + dz * dz);
}

} // namespace

ProjectileSystem::ProjectileSystem(Renderer::Scene& scene)
    : m_scene(scene)
    , m_playerProjMat(Colors::CYAN)
    , m_enemyProjMat(Colors::ORANGE)
{
    m_playerProjMat.shadingMode = Renderer::ShadingMode::UNLIT;
    m_enemyProjMat.shadingMode = Renderer::ShadingMode::UNLIT;
    
    for (auto& p : m_projectiles) {
        p.obj = nullptr;
        p.active = false;
    }
}

void ProjectileSystem::applyProjectileVisual(Projectile& p, bool isPlayer) {
    Renderer::Material* mat = isPlayer ? &m_playerProjMat : &m_enemyProjMat;
    const int radius = isPlayer ? 8 : 6;
    
    if (!p.obj) {
        p.obj = Primitives::createSphere(radius, 4, mat);
        m_scene.addObject(p.obj);
    } else {
        for (auto& tri : p.obj->triangles) {
            tri.material = mat;
        }
    }
}

void ProjectileSystem::firePlayerProjectile(float x, float z, float angle) {
    Projectile* slot = nullptr;
    for (auto& p : m_projectiles) {
        if (!p.active) {
            slot = &p;
            break;
        }
    }
    if (!slot) return;
    
    applyProjectileVisual(*slot, true);
    
    float radians = angle * M_PI / 180.0f;
    slot->x = x + sinf(radians) * PLAYER_MUZZLE_OFFSET;
    slot->z = z + cosf(radians) * PLAYER_MUZZLE_OFFSET;
    slot->prevX = slot->x;
    slot->prevZ = slot->z;
    slot->vx = sinf(radians) * PROJECTILE_SPEED;
    slot->vz = cosf(radians) * PROJECTILE_SPEED;
    slot->life = PROJECTILE_LIFE;
    slot->active = true;
    slot->isPlayerProjectile = true;
    
    slot->obj->setPosition((int16_t)slot->x, 25, (int16_t)slot->z);
}

void ProjectileSystem::fireEnemyProjectile(float x, float z, float targetX, float targetZ) {
    Projectile* slot = nullptr;
    for (auto& p : m_projectiles) {
        if (!p.active) {
            slot = &p;
            break;
        }
    }
    if (!slot) return;
    
    applyProjectileVisual(*slot, false);
    
    // Direction to target
    float dx = targetX - x;
    float dz = targetZ - z;
    float dist = sqrtf(dx * dx + dz * dz);
    if (dist < 1.0f) dist = 1.0f;
    
    slot->x = x;
    slot->z = z;
    slot->prevX = x;
    slot->prevZ = z;
    slot->vx = (dx / dist) * PROJECTILE_SPEED * 0.7f;  // Slower than player
    slot->vz = (dz / dist) * PROJECTILE_SPEED * 0.7f;
    slot->life = PROJECTILE_LIFE;
    slot->active = true;
    slot->isPlayerProjectile = false;
    
    slot->obj->setPosition((int16_t)slot->x, 25, (int16_t)slot->z);
}

void ProjectileSystem::destroyProjectile(Projectile& p) {
    p.active = false;
    if (p.obj) {
        p.obj->setPosition(0, -1000, 0);
    }
}

void ProjectileSystem::update(float deltaTime) {
    for (auto& p : m_projectiles) {
        if (!p.active) continue;
        
        p.prevX = p.x;
        p.prevZ = p.z;
        p.x += p.vx * deltaTime;
        p.z += p.vz * deltaTime;
        p.life -= deltaTime;
        
        if (p.life <= 0) {
            destroyProjectile(p);
        } else {
            p.obj->setPosition((int16_t)p.x, 25, (int16_t)p.z);
        }
    }
}

void ProjectileSystem::checkPylonHits(const World& world) {
    static constexpr float PYLON_HIT_RADIUS = 28.0f;
    
    for (auto& p : m_projectiles) {
        if (!p.active) continue;
        if (world.pointHitsActivePylon(p.x, p.z, PYLON_HIT_RADIUS)) {
            destroyProjectile(p);
        }
    }
}

bool ProjectileSystem::checkPlayerHit(float playerX, float playerZ, float playerWidth) {
    float hitDist = playerWidth / 2 + 20;
    
    for (auto& p : m_projectiles) {
        if (!p.active || p.isPlayerProjectile) continue;
        
        float dx = p.x - playerX;
        float dz = p.z - playerZ;
        float dist = sqrtf(dx * dx + dz * dz);
        
        if (dist < hitDist) {
            destroyProjectile(p);
            return true;
        }
    }
    return false;
}

bool ProjectileSystem::checkEnemyHit(float enemyX, float enemyZ, float enemyWidth) {
    (void)enemyWidth;
    
    for (auto& p : m_projectiles) {
        if (!p.active || !p.isPlayerProjectile) continue;
        
        float dx = p.x - enemyX;
        float dz = p.z - enemyZ;
        float dist = sqrtf(dx * dx + dz * dz);
        
        float segDist = distPointToSegment(
            enemyX, enemyZ, p.prevX, p.prevZ, p.x, p.z);
        float closest = (dist < segDist) ? dist : segDist;
        
        if (closest < ENEMY_HIT_RADIUS) {
            destroyProjectile(p);
            return true;
        }
    }
    return false;
}

void ProjectileSystem::reset() {
    for (auto& p : m_projectiles) {
        destroyProjectile(p);
    }
}

} // namespace Game
