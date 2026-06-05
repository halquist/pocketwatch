#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include <array>

namespace Game {

class World;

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
    
    // Destroy any projectiles that hit active pylons
    void checkPylonHits(const World& world);
    
private:
    struct Projectile {
        Renderer::Object* obj = nullptr;
        float x, z;
        float prevX, prevZ;
        float vx, vz;
        float life;
        bool active = false;
        bool isPlayerProjectile;
    };
    
    void destroyProjectile(Projectile& p);
    void applyProjectileVisual(Projectile& p, bool isPlayer);
    
    Renderer::Scene& m_scene;
    Renderer::Material m_playerProjMat;
    Renderer::Material m_enemyProjMat;
    
    static constexpr int MAX_PROJECTILES = 20;
    std::array<Projectile, MAX_PROJECTILES> m_projectiles;
    
    // Must reach horizon spawns (~1300); 400*2s=800 was too short
    static constexpr float PROJECTILE_SPEED = 650.0f;
    static constexpr float PROJECTILE_LIFE = 3.0f;
    static constexpr float PLAYER_MUZZLE_OFFSET = 20.0f;
    static constexpr float ENEMY_HIT_RADIUS = 50.0f;
};

} // namespace Game
