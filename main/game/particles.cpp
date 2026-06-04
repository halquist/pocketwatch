#include "particles.hpp"
#include <cmath>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

ParticleSystem::ParticleSystem(Renderer::Scene& scene)
    : m_scene(scene)
    , m_yellowMat(Colors::YELLOW)
    , m_cyanMat(Colors::CYAN)
    , m_pinkMat(Colors::HOT_PINK)
    , m_whiteMat(0xFFFF)  // White
{
    m_yellowMat.shadingMode = Renderer::ShadingMode::UNLIT;
    m_cyanMat.shadingMode = Renderer::ShadingMode::UNLIT;
    m_pinkMat.shadingMode = Renderer::ShadingMode::UNLIT;
    m_whiteMat.shadingMode = Renderer::ShadingMode::UNLIT;
    
    for (auto& p : m_particles) {
        p.obj = nullptr;
        p.active = false;
    }
}

void ParticleSystem::spawnParticle(float x, float z, float speed, float life, Renderer::Material* mat) {
    // Find inactive particle
    Particle* slot = nullptr;
    for (auto& p : m_particles) {
        if (!p.active) {
            slot = &p;
            break;
        }
    }
    if (!slot) return;
    
    // Create object if needed
    if (!slot->obj) {
        slot->obj = Primitives::createCube(6, 6, 6, mat);
        // slot->obj->zBias = 20;  // Render in front
        m_scene.addObject(slot->obj);
    }
    
    // Random direction
    float angle = (rand() % 360) * M_PI / 180.0f;
    float elevation = ((rand() % 60) + 30) * M_PI / 180.0f;  // 30-90 degrees up
    
    slot->x = x;
    slot->y = 20;  // Start above ground
    slot->z = z;
    slot->vx = cosf(angle) * cosf(elevation) * speed;
    slot->vy = sinf(elevation) * speed;
    slot->vz = sinf(angle) * cosf(elevation) * speed;
    slot->life = life;
    slot->active = true;
    
    slot->obj->setPosition((int16_t)slot->x, (int16_t)slot->y, (int16_t)slot->z);
}

void ParticleSystem::spawnCollectEffect(float x, float z) {
    // Small burst of 3 yellow particles
    for (int i = 0; i < 5; i++) {
        spawnParticle(x, z, 80 + (rand() % 40), 0.3f, &m_yellowMat);
    }
}

void ParticleSystem::spawnDeathEffect(float x, float z) {
    // Explosion with multiple colors (reduced count)
    for (int i = 0; i < 8; i++) {
        spawnParticle(x, z, 100 + (rand() % 60), 0.6f, &m_cyanMat);
    }
    for (int i = 0; i < 8; i++) {
        spawnParticle(x, z, 100 + (rand() % 60), 0.6f, &m_pinkMat);
    }
}

void ParticleSystem::update(float deltaTime) {
    for (auto& p : m_particles) {
        if (!p.active) continue;
        
        // Update position
        p.x += p.vx * deltaTime;
        p.y += p.vy * deltaTime;
        p.z += p.vz * deltaTime;
        
        // Gravity
        p.vy -= 200 * deltaTime;
        
        // Update life
        p.life -= deltaTime;
        
        if (p.life <= 0 || p.y < -10) {
            p.active = false;
            if (p.obj) {
                p.obj->setPosition(0, -1000, 0);  // Hide
            }
        } else {
            p.obj->setPosition((int16_t)p.x, (int16_t)p.y, (int16_t)p.z);
        }
    }
}

void ParticleSystem::reset() {
    for (auto& p : m_particles) {
        p.active = false;
        if (p.obj) {
            p.obj->setPosition(0, -1000, 0);
        }
    }
}

} // namespace Game
