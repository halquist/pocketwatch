#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include <array>

namespace Game {

class ParticleSystem {
public:
    ParticleSystem(Renderer::Scene& scene);
    
    // Spawn explosion at location
    void spawnCollectEffect(float x, float z);  // Small yellow burst
    void spawnDeathEffect(float x, float z);    // Larger multi-color explosion
    
    void update(float deltaTime);
    void reset();
    
private:
    struct Particle {
        Renderer::Object* obj = nullptr;
        float x, y, z;
        float vx, vy, vz;
        float life;
        bool active = false;
    };
    
    Renderer::Scene& m_scene;
    
    // Materials for particles
    Renderer::Material m_yellowMat;
    Renderer::Material m_cyanMat;
    Renderer::Material m_pinkMat;
    Renderer::Material m_whiteMat;
    
    static constexpr int MAX_PARTICLES = 30;
    std::array<Particle, MAX_PARTICLES> m_particles;
    
    void spawnParticle(float x, float z, float speed, float life, Renderer::Material* mat);
};

} // namespace Game
