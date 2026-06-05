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
    , m_bodyMat(Colors::PINK)
{
    m_bodyMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    
    m_body = Primitives::createPyramid(30, 50, &m_bodyMat);
    m_scene.addObject(m_body);
}

void Enemy::startIdle(float duration) {
    m_isIdle = true;
    m_idleTimer = duration;
}

void Enemy::spawnAheadOfPlayer(float playerX, float playerZ, float playerAngle, AIState initialState) {
    float radians = playerAngle * M_PI / 180.0f;
    float spawnDist = SPAWN_DIST_MIN + (rand() % (int)(SPAWN_DIST_MAX - SPAWN_DIST_MIN + 1.0f));
    float lateralOffset = (rand() % (int)(SPAWN_LATERAL_SPAN + 1.0f)) - SPAWN_LATERAL_SPAN * 0.5f;
    
    float perpX = cosf(radians);
    float perpZ = -sinf(radians);
    
    m_x = playerX + sinf(radians) * spawnDist + perpX * lateralOffset;
    m_z = playerZ + cosf(radians) * spawnDist + perpZ * lateralOffset;
    
    float dx = playerX - m_x;
    float dz = playerZ - m_z;
    m_angle = atan2f(dx, dz) * 180.0f / M_PI;
    m_patrolAngle = m_angle;
    m_health = 1;
    m_state = initialState;
    m_stateTimer = 0;
    m_isIdle = false;
    m_idleTimer = 0;
    m_fireTimer = 0;
    
    updateVisual();
}

bool Enemy::isBehindPlayer(float playerX, float playerZ, float playerAngle) const {
    float radians = playerAngle * M_PI / 180.0f;
    float forwardX = sinf(radians);
    float forwardZ = cosf(radians);
    float dx = m_x - playerX;
    float dz = m_z - playerZ;
    return (dx * forwardX + dz * forwardZ) < -DESPAWN_BEHIND_DIST;
}

void Enemy::reset(float playerX, float playerZ, float playerAngle) {
    m_fireTimer = 0;
    spawnAheadOfPlayer(playerX, playerZ, playerAngle, AIState::PATROL);
}

void Enemy::respawn(float playerX, float playerZ, float playerAngle) {
    spawnAheadOfPlayer(playerX, playerZ, playerAngle, AIState::PATROL);
}

void Enemy::respawnNearPlayer(float playerX, float playerZ, float playerAngle) {
    spawnAheadOfPlayer(playerX, playerZ, playerAngle, AIState::CHASE);
}

float Enemy::distanceTo(float targetX, float targetZ) const {
    float dx = targetX - m_x;
    float dz = targetZ - m_z;
    return sqrtf(dx * dx + dz * dz);
}

void Enemy::update(float deltaTime, float playerX, float playerZ, float playerAngle) {
    if (m_health <= 0) return;
    
    if (isBehindPlayer(playerX, playerZ, playerAngle)) {
        respawnNearPlayer(playerX, playerZ, playerAngle);
        return;
    }
    
    updateAI(deltaTime, playerX, playerZ);
    updateVisual();
}

void Enemy::updateAI(float deltaTime, float playerX, float playerZ) {
    float dx = playerX - m_x;
    float dz = playerZ - m_z;
    float distToPlayer = sqrtf(dx * dx + dz * dz);
    
    float angleToPlayer = atan2f(dx, dz) * 180.0f / M_PI;
    
    m_stateTimer += deltaTime;
    m_fireTimer += deltaTime;
    
    if (m_isIdle) {
        m_idleTimer -= deltaTime;
        if (m_idleTimer <= 0) {
            m_isIdle = false;
        }
    }
    
    AIState prevState = m_state;
    
    switch (m_state) {
        case AIState::PATROL:
            if (distToPlayer < ENGAGE_RANGE) {
                m_state = AIState::CHASE;
                m_stateTimer = 0;
                m_isIdle = false;
            }
            break;
            
        case AIState::CHASE:
            if (distToPlayer <= PREFERRED_DIST_MAX) {
                m_state = AIState::ATTACK;
                m_stateTimer = 0;
            } else if (distToPlayer > DISENGAGE_RANGE) {
                m_state = AIState::PATROL;
                m_stateTimer = 0;
            }
            break;
            
        case AIState::ATTACK:
            if (distToPlayer > PREFERRED_DIST_MAX * 1.15f) {
                m_state = AIState::CHASE;
                m_stateTimer = 0;
            } else if (distToPlayer > DISENGAGE_RANGE) {
                m_state = AIState::PATROL;
                m_stateTimer = 0;
            }
            break;
    }
    
    if (m_state != prevState) {
        m_isIdle = false;
    }
    
    float targetAngle = m_angle;
    float moveSpeed = 0;
    
    switch (m_state) {
        case AIState::PATROL:
            targetAngle = m_patrolAngle;
            
            if (m_isIdle) {
                moveSpeed = 0;
            } else {
                if (m_stateTimer > 0.9f) {
                    if ((rand() % 100) < 40) {
                        startIdle(1.0f + (rand() % 120) / 100.0f);
                    } else {
                        m_patrolAngle += (rand() % 80) - 40;
                    }
                    m_stateTimer = 0;
                }
                moveSpeed = m_speed * 0.7f;
            }
            break;
            
        case AIState::CHASE:
            // Only close in until preferred range — never ram the player
            if (distToPlayer > PREFERRED_DIST_MAX) {
                targetAngle = angleToPlayer;
                if (!m_isIdle) {
                    moveSpeed = m_speed * 0.55f;
                }
            } else {
                m_state = AIState::ATTACK;
                moveSpeed = 0;
            }
            break;
            
        case AIState::ATTACK:
            if (m_isIdle) {
                // Hold still, face player, shoot
                targetAngle = angleToPlayer;
                moveSpeed = 0;
            } else if (distToPlayer < PREFERRED_DIST_MIN) {
                // Too close — back away facing retreat direction
                targetAngle = angleToPlayer + 180.0f;
                moveSpeed = m_speed * 0.45f;
            } else if (distToPlayer > PREFERRED_DIST_MAX) {
                targetAngle = angleToPlayer;
                moveSpeed = m_speed * 0.5f;
            } else {
                // In range: stop and shoot; pause often so player can hit them
                targetAngle = angleToPlayer;
                moveSpeed = 0;
                
                if (m_stateTimer > 1.2f) {
                    if ((rand() % 100) < 55) {
                        startIdle(1.4f + (rand() % 110) / 100.0f);
                    }
                    m_stateTimer = 0;
                }
            }
            
            if (m_fireTimer >= m_fireInterval) {
                m_fireTimer = 0;
                m_projectiles.fireEnemyProjectile(m_x, m_z, playerX, playerZ);
            }
            break;
    }
    
    float angleDiff = targetAngle - m_angle;
    while (angleDiff > 180) angleDiff -= 360;
    while (angleDiff < -180) angleDiff += 360;
    
    if (moveSpeed > 0 && !m_isIdle) {
        // Move along pyramid tip direction (intended heading, not lagging yaw)
        float radians = targetAngle * M_PI / 180.0f;
        m_x += sinf(radians) * moveSpeed * deltaTime;
        m_z += cosf(radians) * moveSpeed * deltaTime;
        m_angle = targetAngle;
    } else {
        // Turn in place to face player while idle / shooting
        m_angle += angleDiff * 8.0f * deltaTime;
    }
}

void Enemy::updateVisual() {
    m_body->setPosition((int16_t)m_x, 0, (int16_t)m_z);
    m_body->setRotation(VISUAL_PITCH, (int16_t)m_angle, 0);
}

void Enemy::takeDamage() {
    m_health--;
}

} // namespace Game
