#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include <cmath>

namespace Game {

class Player {
public:
    Player(Renderer::Scene& scene);
    
    void update(const TouchInput& input, float deltaTime, int screenWidth);
    void reset();
    
    // World position and orientation
    float getX() const { return m_worldX; }
    float getZ() const { return m_worldZ; }
    float getAngle() const { return m_angle; }  // Heading in degrees
    float getWidth() const { return 30.0f; }
    
    void explode();
    bool isExploding() const { return m_exploding; }

private:
    void createJetModel();
    
    Renderer::Scene& m_scene;
    Renderer::Object* m_jet = nullptr;
    Renderer::Material m_bodyMat;
    
    // World position
    float m_worldX = 0;
    float m_worldZ = 0;
    float m_angle = 0;       // Heading angle in degrees
    float m_bankAngle = 0;   // Visual banking
    
    float m_turnSpeed = 90;  // Degrees per second
    float m_speed = 200;     // Forward speed
    
    bool m_exploding = false;
    float m_explodeTimer = 0;
};

} // namespace Game
