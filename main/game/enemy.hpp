#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include "projectile.hpp"

namespace Game {

class Enemy {
public:
    Enemy(Renderer::Scene& scene, ProjectileSystem& projectiles);
    
    void update(float deltaTime, float playerX, float playerZ);
    void reset(float playerX, float playerZ);
    
    float getX() const { return m_x; }
    float getZ() const { return m_z; }
    float getWidth() const { return 30.0f; }
    
    void takeDamage();
    bool isAlive() const { return m_health > 0; }
    void respawn(float playerX, float playerZ);
    
private:
    void updateAI(float deltaTime, float playerX, float playerZ);
    void updateVisual();
    
    Renderer::Scene& m_scene;
    ProjectileSystem& m_projectiles;
    Renderer::Object* m_body = nullptr;
    Renderer::Material m_bodyMat;
    
    // Position and movement
    float m_x = 0;
    float m_z = 0;
    float m_angle = 0;  // Facing direction
    float m_speed = 220.0f;
    
    // AI state
    enum class AIState {
        PATROL,
        CHASE,
        ATTACK
    };
    AIState m_state = AIState::PATROL;
    float m_stateTimer = 0;
    float m_patrolAngle = 0;
    float m_strafeSign = 1.0f;  // Alternates for attack strafe
    
    // Combat
    int m_health = 3;
    float m_fireTimer = 0;
    float m_fireInterval = 1.5f;
    
    // Detection ranges
    static constexpr float CHASE_RANGE = 400.0f;
    static constexpr float ATTACK_RANGE = 300.0f;
    static constexpr float DISENGAGE_RANGE = 600.0f;
};

} // namespace Game
