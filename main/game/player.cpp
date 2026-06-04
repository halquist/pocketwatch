#include "player.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

Player::Player(Renderer::Scene& scene)
    : m_scene(scene)
    , m_bodyMat(Colors::MAGENTA)
{
    m_bodyMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    createJetModel();
}

void Player::createJetModel() {
    m_jet = Primitives::createPyramid(25, 40, &m_bodyMat);
    // m_jet->zBias = 50;  // Render in front of everything
    m_scene.addObject(m_jet);
}

void Player::update(const TouchInput& input, float deltaTime, int screenWidth) {
    if (m_exploding) {
        m_explodeTimer += deltaTime;
        return;
    }
    
    // Handle turning
    float turnInput = 0;
    if (input.touched) {
        int halfScreen = screenWidth / 2;
        if (input.x < halfScreen - 20) {
            turnInput = -1;  // Turn left
        } else if (input.x > halfScreen + 20) {
            turnInput = 1;   // Turn right
        }
    }
    
    // Update heading angle
    m_angle += turnInput * m_turnSpeed * deltaTime;
    
    // Update bank angle for visual effect
    float targetBank = turnInput * 25;  // Max 25 degree bank
    m_bankAngle += (targetBank - m_bankAngle) * 5.0f * deltaTime;
    
    // Move forward in the direction we're facing
    float radians = m_angle * M_PI / 180.0f;
    m_worldX += sinf(radians) * m_speed * deltaTime;
    m_worldZ += cosf(radians) * m_speed * deltaTime;
    
    // Update jet visual position and rotation
    // Jet tip parallel to ground, pointing in direction of travel
    m_jet->setPosition((int16_t)m_worldX, -20, (int16_t)m_worldZ);
    m_jet->setRotation(
        (int16_t)(-10),                        // Pitch: -90 = tip pointing forward (parallel to ground)
        (int16_t)(m_angle),                    // Yaw: rotate to match heading direction
        (int16_t)(-m_bankAngle)                // Roll: bank into turns
    );
}

void Player::reset() {
    m_worldX = 0;
    m_worldZ = 0;
    m_angle = 0;
    m_bankAngle = 0;
    m_exploding = false;
    m_explodeTimer = 0;
}

void Player::explode() {
    m_exploding = true;
    m_explodeTimer = 0;
}

} // namespace Game
