#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include <array>

namespace Game {

class ProjectileSystem {
public:
    ProjectileSystem(Renderer::Scene& scene);
    
    // Fire projectile from position in direction
    void firePlayerProjectile(float x, float z, float angle);
    void fireEnemyProjectile(float x, float z, float targetX, float targetZ);
    
    void update(float deltaTime);
    void reset();
    
    // Check if any enemy projectile hits player
    bool checkPlayerHit(float playerX, float playerZ, float playerWidth);
    
    // Check if any player projectile hits position
    bool checkEnemyHit(float enemyX, float enemyZ, float enemyWidth);
    
private:
    struct Projectile {
        Renderer::Object* obj = nullptr;
        float x, z;
        float vx, vz;
        float life;
        bool active = false;
        bool isPlayerProjectile;
    };
    
    Renderer::Scene& m_scene;
    Renderer::Material m_playerProjMat;
    Renderer::Material m_enemyProjMat;
    
    static constexpr int MAX_PROJECTILES = 20;
    std::array<Projectile, MAX_PROJECTILES> m_projectiles;
    
    static constexpr float PROJECTILE_SPEED = 400.0f;
    static constexpr float PROJECTILE_LIFE = 2.0f;
};

} // namespace Game
