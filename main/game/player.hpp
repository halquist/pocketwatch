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
    void createShipModel();
    void updateShipVisual();
    void setShipHidden(bool hidden);
    void transformLocalToWorld(float localX, float localY, float localZ,
                               float& worldX, float& worldY, float& worldZ) const;
    void placeShipPart(Renderer::Object* obj, float localX, float localY, float localZ);
    
    Renderer::Scene& m_scene;
    
    Renderer::Object* m_hull = nullptr;
    Renderer::Object* m_wingL = nullptr;
    Renderer::Object* m_wingR = nullptr;
    Renderer::Object* m_cockpit = nullptr;
    Renderer::Object* m_finL = nullptr;
    Renderer::Object* m_finR = nullptr;
    
    Renderer::Material m_hullMat;
    Renderer::Material m_wingMat;
    Renderer::Material m_cockpitMat;
    Renderer::Material m_finMat;
    
    // World position
    float m_worldX = 0;
    float m_worldZ = 0;
    float m_angle = 0;       // Heading angle in degrees
    float m_bankAngle = 0;   // Visual banking
    
    float m_turnSpeed = 90;  // Degrees per second
    float m_speed = 200;     // Forward speed
    
    bool m_exploding = false;
    float m_explodeTimer = 0;
    
    static constexpr int SHIP_PITCH = -10;
    static constexpr int SHIP_ALTITUDE = -20;
};

} // namespace Game
