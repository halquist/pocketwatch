#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include "projectile.hpp"

namespace Game {

class Enemy {
public:
    Enemy(Renderer::Scene& scene, ProjectileSystem& projectiles);
    
    void update(float deltaTime, float playerX, float playerZ, float playerAngle);
    void reset(float playerX, float playerZ, float playerAngle);
    
    float getX() const { return m_x; }
    float getZ() const { return m_z; }
    float getWidth() const { return 30.0f; }
    
    void takeDamage();
    bool isAlive() const { return m_health > 0; }
    void respawn(float playerX, float playerZ, float playerAngle);
    void respawnNearPlayer(float playerX, float playerZ, float playerAngle);
    float distanceTo(float targetX, float targetZ) const;
    
private:
    enum class AIState {
        PATROL,
        CHASE,
        ATTACK
    };
    
    void spawnAheadOfPlayer(float playerX, float playerZ, float playerAngle, AIState initialState);
    bool isBehindPlayer(float playerX, float playerZ, float playerAngle) const;
    void updateAI(float deltaTime, float playerX, float playerZ);
    void updateVisual();
    void startIdle(float duration);
    
    Renderer::Scene& m_scene;
    ProjectileSystem& m_projectiles;
    Renderer::Object* m_body = nullptr;
    Renderer::Material m_bodyMat;
    
    float m_x = 0;
    float m_z = 0;
    float m_angle = 0;
    float m_speed = 220.0f;
    
    AIState m_state = AIState::PATROL;
    float m_stateTimer = 0;
    float m_patrolAngle = 0;
    
    bool m_isIdle = false;
    float m_idleTimer = 0;
    
    int m_health = 1;
    float m_fireTimer = 0;
    float m_fireInterval = 1.2f;
    
    // Detection and spacing
    static constexpr float ENGAGE_RANGE = 450.0f;
    static constexpr float PREFERRED_DIST_MIN = 200.0f;  // Back away if closer
    static constexpr float PREFERRED_DIST_MAX = 320.0f;  // Approach if farther
    static constexpr float DISENGAGE_RANGE = 650.0f;
    static constexpr float DESPAWN_BEHIND_DIST = 400.0f;  // Respawn when player outruns enemy
    
    // Match OutrunGame camera (game.cpp farPlane / m_cameraDistance)
    static constexpr float CAMERA_BEHIND_DIST = 150.0f;
    static constexpr float VIEW_FAR_PLANE = 1500.0f;
    static constexpr float SPAWN_VIEW_INSET = 50.0f;   // Slightly inside far plane
    static constexpr float SPAWN_DIST_MIN =
        VIEW_FAR_PLANE - CAMERA_BEHIND_DIST - SPAWN_VIEW_INSET - 40.0f;
    static constexpr float SPAWN_DIST_MAX =
        VIEW_FAR_PLANE - CAMERA_BEHIND_DIST - SPAWN_VIEW_INSET;
    static constexpr float SPAWN_LATERAL_SPAN = 1800.0f;
    
    static constexpr int VISUAL_PITCH = -90;  // Pyramid tip along heading
};

} // namespace Game
