#include "player.hpp"
#include "input.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

Player::Player(Renderer::Scene& scene)
    : m_scene(scene)
    , m_hullMat(Colors::GRAY)
    , m_wingMat(Colors::MAGENTA)
    , m_cockpitMat(Colors::BLUE)
    , m_finMat(Colors::MAGENTA)
{
    m_hullMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    m_wingMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    m_cockpitMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    m_finMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    createShipModel();
}

void Player::createShipModel() {
    m_hull = Primitives::createPyramid(25, 40, &m_hullMat);
    m_wingL = Primitives::createPyramid(14, 24, &m_wingMat);
    m_wingR = Primitives::createPyramid(14, 24, &m_wingMat);
    m_cockpit = Primitives::createSphere(7, 4, &m_cockpitMat);
    // Tall thin fins rising from the rear of each wing pod
    m_finL = Primitives::createCube(3, 16, 6, &m_finMat);
    m_finR = Primitives::createCube(3, 16, 6, &m_finMat);
    
    m_scene.addObject(m_hull);
    m_scene.addObject(m_wingL);
    m_scene.addObject(m_wingR);
    m_scene.addObject(m_cockpit);
    m_scene.addObject(m_finL);
    m_scene.addObject(m_finR);
}

void Player::transformLocalToWorld(float localX, float localY, float localZ,
                                   float& worldX, float& worldY, float& worldZ) const {
    // Match Jet object transform: Rz * Ry * Rx (rotation.x/y/z = pitch/yaw/roll)
    const float pitch = SHIP_PITCH * M_PI / 180.0f;
    const float yaw = m_angle * M_PI / 180.0f;
    const float roll = (-m_bankAngle) * M_PI / 180.0f;
    
    const float cx = cosf(pitch), sx = sinf(pitch);
    const float cy = cosf(yaw), sy = sinf(yaw);
    const float cz = cosf(roll), sz = sinf(roll);
    
    // Ry * Rx
    const float kx = localX;
    const float ky = localY * cx - localZ * sx;
    const float kz = localY * sx + localZ * cx;
    
    const float rx = kx * cy + kz * sy;
    const float ry = ky;
    const float rz = -kx * sy + kz * cy;
    
    // Rz * (Ry * Rx)
    worldX = m_worldX + (rx * cz - ry * sz);
    worldY = SHIP_ALTITUDE + (rx * sz + ry * cz);
    worldZ = m_worldZ + rz;
}

void Player::placeShipPart(Renderer::Object* obj, float localX, float localY, float localZ) {
    if (!obj) return;
    
    float wx, wy, wz;
    transformLocalToWorld(localX, localY, localZ, wx, wy, wz);
    obj->setPosition((int16_t)wx, (int16_t)wy, (int16_t)wz);
    obj->setRotation(SHIP_PITCH, (int16_t)m_angle, (int16_t)(-m_bankAngle));
}

void Player::updateShipVisual() {
    placeShipPart(m_hull, 0.0f, 0.0f, 0.0f);
    placeShipPart(m_wingL, -18.0f, 0.0f, 2.0f);
    placeShipPart(m_wingR, 18.0f, 0.0f, 2.0f);
    placeShipPart(m_cockpit, 0.0f, 14.0f, 6.0f);
    placeShipPart(m_finL, -18.0f, 8.0f, -7.0f);
    placeShipPart(m_finR, 18.0f, 8.0f, -7.0f);
}

void Player::setShipHidden(bool hidden) {
    const int16_t y = hidden ? -1000 : SHIP_ALTITUDE;
    auto hide = [&](Renderer::Object* obj) {
        if (obj) obj->setPosition(0, y, 0);
    };
    hide(m_hull);
    hide(m_wingL);
    hide(m_wingR);
    hide(m_cockpit);
    hide(m_finL);
    hide(m_finR);
}

void Player::update(const TouchInput& input, float deltaTime, int screenWidth) {
    if (m_exploding) {
        m_explodeTimer += deltaTime;
        return;
    }
    
    float turnInput = 0;
    if (input.touched) {
        if (TouchZones::isSteerLeft(input.x, screenWidth)) {
            turnInput = -1;
        } else if (TouchZones::isSteerRight(input.x, screenWidth)) {
            turnInput = 1;
        }
    }
    
    m_angle += turnInput * m_turnSpeed * deltaTime;
    
    float targetBank = turnInput * 25;
    m_bankAngle += (targetBank - m_bankAngle) * 5.0f * deltaTime;
    
    float radians = m_angle * M_PI / 180.0f;
    m_worldX += sinf(radians) * m_speed * deltaTime;
    m_worldZ += cosf(radians) * m_speed * deltaTime;
    
    updateShipVisual();
}

void Player::reset() {
    m_worldX = 0;
    m_worldZ = 0;
    m_angle = 0;
    m_bankAngle = 0;
    m_exploding = false;
    m_explodeTimer = 0;
    updateShipVisual();
}

void Player::explode() {
    m_exploding = true;
    m_explodeTimer = 0;
    setShipHidden(true);
}

} // namespace Game
