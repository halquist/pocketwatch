#include "projectile.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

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

void ProjectileSystem::firePlayerProjectile(float x, float z, float angle) {
    Projectile* slot = nullptr;
    for (auto& p : m_projectiles) {
        if (!p.active) {
            slot = &p;
            break;
        }
    }
    if (!slot) return;
    
    if (!slot->obj) {
        slot->obj = Primitives::createSphere(8, 4, &m_playerProjMat);
        m_scene.addObject(slot->obj);
    }
    
    float radians = angle * M_PI / 180.0f;
    slot->x = x;
    slot->z = z;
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
    
    if (!slot->obj) {
        slot->obj = Primitives::createSphere(6, 4, &m_enemyProjMat);
        m_scene.addObject(slot->obj);
    }
    
    // Direction to target
    float dx = targetX - x;
    float dz = targetZ - z;
    float dist = sqrtf(dx * dx + dz * dz);
    if (dist < 1.0f) dist = 1.0f;
    
    slot->x = x;
    slot->z = z;
    slot->vx = (dx / dist) * PROJECTILE_SPEED * 0.7f;  // Slower than player
    slot->vz = (dz / dist) * PROJECTILE_SPEED * 0.7f;
    slot->life = PROJECTILE_LIFE;
    slot->active = true;
    slot->isPlayerProjectile = false;
    
    slot->obj->setPosition((int16_t)slot->x, 25, (int16_t)slot->z);
}

void ProjectileSystem::update(float deltaTime) {
    for (auto& p : m_projectiles) {
        if (!p.active) continue;
        
        p.x += p.vx * deltaTime;
        p.z += p.vz * deltaTime;
        p.life -= deltaTime;
        
        if (p.life <= 0) {
            p.active = false;
            if (p.obj) p.obj->setPosition(0, -1000, 0);
        } else {
            p.obj->setPosition((int16_t)p.x, 25, (int16_t)p.z);
        }
    }
}

bool ProjectileSystem::checkPlayerHit(float playerX, float playerZ, float playerWidth) {
    float hitDist = playerWidth / 2 + 20;  // 2x projectile hit radius
    
    for (auto& p : m_projectiles) {
        if (!p.active || p.isPlayerProjectile) continue;
        
        float dx = p.x - playerX;
        float dz = p.z - playerZ;
        float dist = sqrtf(dx * dx + dz * dz);
        
        if (dist < hitDist) {
            p.active = false;
            if (p.obj) p.obj->setPosition(0, -1000, 0);
            return true;
        }
    }
    return false;
}

bool ProjectileSystem::checkEnemyHit(float enemyX, float enemyZ, float enemyWidth) {
    float hitDist = enemyWidth / 2 + 20;  // 2x projectile hit radius
    
    for (auto& p : m_projectiles) {
        if (!p.active || !p.isPlayerProjectile) continue;
        
        float dx = p.x - enemyX;
        float dz = p.z - enemyZ;
        float dist = sqrtf(dx * dx + dz * dz);
        
        if (dist < hitDist) {
            p.active = false;
            if (p.obj) p.obj->setPosition(0, -1000, 0);
            return true;
        }
    }
    return false;
}

void ProjectileSystem::reset() {
    for (auto& p : m_projectiles) {
        p.active = false;
        if (p.obj) p.obj->setPosition(0, -1000, 0);
    }
}

} // namespace Game
