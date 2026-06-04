#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include <array>

namespace Game {

class World {
public:
    World(Renderer::Scene& scene);
    
    void update(float deltaTime, float playerX, float playerZ, float playerAngle);
    void reset();
    
    // Pylon management (obstacles)
    void spawnPylon(float playerX, float playerZ, float playerAngle);
    bool checkPylonCollision(float playerX, float playerZ, float playerWidth);
    
    // Collectible management
    void spawnCollectible(float playerX, float playerZ, float playerAngle);
    int checkCollectibles(float playerX, float playerZ, float playerWidth, float* outX, float* outZ);
    
private:
    void createGridPool();
    void updateGrid(float playerX, float playerZ);
    
    Renderer::Scene& m_scene;
    
    // Materials
    Renderer::Material m_gridMat;
    Renderer::Material m_pylonMat;
    Renderer::Material m_groundMat;
    Renderer::Material m_collectMat;
    
    // Dynamic grid - lines are repositioned based on player location
    static constexpr int GRID_SPACING = 150;
    static constexpr int GRID_VISIBLE_RANGE = 700;  // How far to show grid (20% larger)
    static constexpr int LINES_PER_AXIS = 11;        // Lines in each direction (odd for centering)
    static constexpr int LINE_THICKNESS = 4;         // Thicker = more stable rendering at angles
    
    // Pool of reusable grid line objects
    static constexpr int TOTAL_LINES = LINES_PER_AXIS * 2;  // X + Z lines
    struct GridLine {
        Renderer::Object* obj = nullptr;
        bool isXAxis;  // true = runs along X, false = runs along Z
    };
    std::array<GridLine, TOTAL_LINES> m_gridLines;
    
    // Ground plane (large, follows player)
    Renderer::Object* m_ground = nullptr;
    
    // Pylons (obstacles)
    static constexpr int MAX_PYLONS = 5;
    struct Pylon {
        Renderer::Object* obj = nullptr;
        float x = 0;
        float z = 0;
        bool active = false;
    };
    std::array<Pylon, MAX_PYLONS> m_pylons;
    float m_pylonTimer = 0;
    float m_pylonInterval = 1.5f;
    
    // Collectibles
    static constexpr int MAX_COLLECTIBLES = 6;
    struct Collectible {
        Renderer::Object* obj = nullptr;
        float x = 0;
        float z = 0;
        bool active = false;
    };
    std::array<Collectible, MAX_COLLECTIBLES> m_collectibles;
    float m_collectTimer = 0;
    float m_collectInterval = 0.8f;
};

} // namespace Game
