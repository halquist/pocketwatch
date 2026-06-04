#include "enemy.hpp"
#include <cmath>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

Enemy::Enemy(Renderer::Scene& scene, ProjectileSystem& projectiles)
    : m_scene(scene)
    , m_projectiles(projectiles)
    , m_bodyMat(Colors::PINK)  // Red-ish enemy
{
    m_bodyMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    
    m_body = Primitives::createPyramid(30, 50, &m_bodyMat);
    m_scene.addObject(m_body);
}

void Enemy::reset(float playerX, float playerZ) {
    m_health = 3;
    m_state = AIState::PATROL;
    m_stateTimer = 0;
    m_fireTimer = 0;
    respawn(playerX, playerZ);
}

void Enemy::respawn(float playerX, float playerZ) {
    // Spawn at random angle from player, at a distance
    float spawnAngle = (rand() % 360) * M_PI / 180.0f;
    float spawnDist = 300 + (rand() % 200);
    
    m_x = playerX + cosf(spawnAngle) * spawnDist;
    m_z = playerZ + sinf(spawnAngle) * spawnDist;
    m_angle = (rand() % 360);
    m_patrolAngle = m_angle;
    m_health = 3;
    m_state = AIState::PATROL;
    
    updateVisual();
}

void Enemy::update(float deltaTime, float playerX, float playerZ) {
    if (m_health <= 0) return;
    
    updateAI(deltaTime, playerX, playerZ);
    updateVisual();
}

void Enemy::updateAI(float deltaTime, float playerX, float playerZ) {
    // Calculate distance to player
    float dx = playerX - m_x;
    float dz = playerZ - m_z;
    float distToPlayer = sqrtf(dx * dx + dz * dz);
    
    // Angle to player
    float angleToPlayer = atan2f(dx, dz) * 180.0f / M_PI;
    
    m_stateTimer += deltaTime;
    m_fireTimer += deltaTime;
    
    // State transitions
    switch (m_state) {
        case AIState::PATROL:
            if (distToPlayer < CHASE_RANGE) {
                m_state = AIState::CHASE;
                m_stateTimer = 0;
            }
            break;
            
        case AIState::CHASE:
            if (distToPlayer < ATTACK_RANGE) {
                m_state = AIState::ATTACK;
                m_stateTimer = 0;
            } else if (distToPlayer > DISENGAGE_RANGE) {
                m_state = AIState::PATROL;
                m_stateTimer = 0;
            }
            break;
            
        case AIState::ATTACK:
            if (distToPlayer > ATTACK_RANGE * 1.2f) {
                m_state = AIState::CHASE;
                m_stateTimer = 0;
            }
            break;
    }
    
    // Behavior based on state
    float targetAngle = m_angle;
    float moveSpeed = m_speed;
    
    switch (m_state) {
        case AIState::PATROL:
            // Wander more often with sharper turns
            if (m_stateTimer > 0.7f) {
                m_patrolAngle += (rand() % 120) - 60;
                m_stateTimer = 0;
            }
            targetAngle = m_patrolAngle;
            moveSpeed = m_speed * 0.85f;
            break;
            
        case AIState::CHASE:
            targetAngle = angleToPlayer;
            moveSpeed = m_speed * 1.15f;
            break;
            
        case AIState::ATTACK:
            // Strafe perpendicular to player while facing them
            if (m_stateTimer > 0.9f) {
                m_strafeSign = -m_strafeSign;
                m_stateTimer = 0;
            }
            targetAngle = angleToPlayer + m_strafeSign * 90.0f;
            moveSpeed = m_speed * 0.9f;
            
            if (m_fireTimer >= m_fireInterval) {
                m_fireTimer = 0;
                m_projectiles.fireEnemyProjectile(m_x, m_z, playerX, playerZ);
            }
            break;
    }
    
    // Faster turn rate
    float angleDiff = targetAngle - m_angle;
    while (angleDiff > 180) angleDiff -= 360;
    while (angleDiff < -180) angleDiff += 360;
    m_angle += angleDiff * 6.0f * deltaTime;
    
    // Move forward
    float radians = m_angle * M_PI / 180.0f;
    m_x += sinf(radians) * moveSpeed * deltaTime;
    m_z += cosf(radians) * moveSpeed * deltaTime;
}

void Enemy::updateVisual() {
    m_body->setPosition((int16_t)m_x, 0, (int16_t)m_z);
    m_body->setRotation(-90, (int16_t)m_angle, 0);
}

void Enemy::takeDamage() {
    m_health--;
}

} // namespace Game
