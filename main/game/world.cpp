#include "world.hpp"
#include <cmath>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

void World::hideHealthPickup(HealthPickup& pickup) {
    pickup.active = false;
    if (pickup.barH) pickup.barH->setPosition(0, -1000, 0);
    if (pickup.barV) pickup.barV->setPosition(0, -1000, 0);
}

void World::showHealthPickup(HealthPickup& pickup) {
    const int16_t y = 28;
    if (pickup.barH) pickup.barH->setPosition((int16_t)pickup.x, y, (int16_t)pickup.z);
    if (pickup.barV) pickup.barV->setPosition((int16_t)pickup.x, y, (int16_t)pickup.z);
}

World::World(Renderer::Scene& scene)
    : m_scene(scene)
    , m_gridMat(Colors::NEON_GREEN)
    , m_pylonMat(Colors::CYAN)
    , m_groundMat(Colors::BLACK)
    , m_collectMat(Colors::YELLOW)
    , m_healthMat(Colors::HEALTH_GREEN)
{
    m_gridMat.shadingMode = Renderer::ShadingMode::UNLIT;
    m_pylonMat.shadingMode = Renderer::ShadingMode::GOURAUD;
    m_groundMat.shadingMode = Renderer::ShadingMode::UNLIT;
    m_collectMat.shadingMode = Renderer::ShadingMode::UNLIT;
    m_healthMat.shadingMode = Renderer::ShadingMode::UNLIT;
    
    for (auto& p : m_pylons) {
        p.obj = nullptr;
        p.active = false;
    }
    for (auto& c : m_collectibles) {
        c.obj = nullptr;
        c.active = false;
    }
    for (auto& h : m_healthPickups) {
        h.barH = nullptr;
        h.barV = nullptr;
        h.active = false;
    }
    for (auto& g : m_gridLines) {
        g.obj = nullptr;
    }
    
    createGridPool();
}

void World::createGridPool() {
    // Create ground plane that follows player (will be repositioned in updateGrid)
    m_ground = Primitives::createPlane(GRID_VISIBLE_RANGE * 3, GRID_VISIBLE_RANGE * 3, &m_groundMat);
    m_ground->cullingMode = Renderer::CullingMode::NO_CULLING;
    m_ground->zBias = -10;
    m_scene.addObject(m_ground);
    
    // Create pool of grid lines - half for X-axis, half for Z-axis
    int lineIdx = 0;
    
    // Lines running along X axis (at different Z positions)
    for (int i = 0; i < LINES_PER_AXIS; i++) {
        auto* line = Primitives::createCube(GRID_VISIBLE_RANGE * 2, LINE_THICKNESS, LINE_THICKNESS, &m_gridMat);
        line->zBias = -5;
        m_scene.addObject(line);
        m_gridLines[lineIdx].obj = line;
        m_gridLines[lineIdx].isXAxis = true;
        lineIdx++;
    }
    
    // Lines running along Z axis (at different X positions)
    for (int i = 0; i < LINES_PER_AXIS; i++) {
        auto* line = Primitives::createCube(LINE_THICKNESS, LINE_THICKNESS, GRID_VISIBLE_RANGE * 2, &m_gridMat);
        line->zBias = -5;
        m_scene.addObject(line);
        m_gridLines[lineIdx].obj = line;
        m_gridLines[lineIdx].isXAxis = false;
        lineIdx++;
    }
}

void World::updateGrid(float playerX, float playerZ) {
    // Move ground plane to follow player
    m_ground->setPosition((int16_t)playerX, -2, (int16_t)playerZ);
    
    // Snap player position to grid to find nearest grid lines
    int gridX = ((int)playerX / GRID_SPACING) * GRID_SPACING;
    int gridZ = ((int)playerZ / GRID_SPACING) * GRID_SPACING;
    
    // Offset to center the lines around player
    int halfLines = LINES_PER_AXIS / 2;
    
    int lineIdx = 0;
    
    // Position X-axis lines (run along X, positioned at Z intervals)
    for (int i = 0; i < LINES_PER_AXIS; i++) {
        int z = gridZ + (i - halfLines) * GRID_SPACING;
        m_gridLines[lineIdx].obj->setPosition((int16_t)playerX, 0, (int16_t)z);
        lineIdx++;
    }
    
    // Position Z-axis lines (run along Z, positioned at X intervals)
    for (int i = 0; i < LINES_PER_AXIS; i++) {
        int x = gridX + (i - halfLines) * GRID_SPACING;
        m_gridLines[lineIdx].obj->setPosition((int16_t)x, 0, (int16_t)playerZ);
        lineIdx++;
    }
}

void World::update(float deltaTime, float playerX, float playerZ, float playerAngle) {
    // Update grid to follow player (infinite world!)
    updateGrid(playerX, playerZ);
    
    // Spawn pylons periodically
    m_pylonTimer += deltaTime;
    if (m_pylonTimer >= m_pylonInterval) {
        m_pylonTimer = 0;
        spawnPylon(playerX, playerZ, playerAngle);
    }
    
    // Spawn collectibles periodically
    m_collectTimer += deltaTime;
    if (m_collectTimer >= m_collectInterval) {
        m_collectTimer = 0;
        spawnCollectible(playerX, playerZ, playerAngle);
    }
    
    // Spawn health pickups less often
    m_healthSpawnTimer += deltaTime;
    if (m_healthSpawnTimer >= m_healthSpawnInterval) {
        m_healthSpawnTimer = 0;
        spawnHealthPickup(playerX, playerZ, playerAngle);
    }
    
    // Remove pylons and collectibles that are behind player
    float radians = playerAngle * M_PI / 180.0f;
    float forwardX = sinf(radians);
    float forwardZ = cosf(radians);
    
    for (auto& p : m_pylons) {
        if (!p.active) continue;
        float dx = p.x - playerX;
        float dz = p.z - playerZ;
        float dot = dx * forwardX + dz * forwardZ;
        if (dot < -150) {  // Behind player
            p.active = false;
            if (p.obj) p.obj->setPosition(0, -1000, 0);
        }
    }
    
    for (auto& c : m_collectibles) {
        if (!c.active) continue;
        float dx = c.x - playerX;
        float dz = c.z - playerZ;
        float dot = dx * forwardX + dz * forwardZ;
        if (dot < -150) {
            c.active = false;
            if (c.obj) c.obj->setPosition(0, -1000, 0);
        }
    }
    
    for (auto& h : m_healthPickups) {
        if (!h.active) continue;
        float dx = h.x - playerX;
        float dz = h.z - playerZ;
        float dot = dx * forwardX + dz * forwardZ;
        if (dot < -150) {
            hideHealthPickup(h);
        }
    }
}

void World::spawnHealthPickup(float playerX, float playerZ, float playerAngle) {
    HealthPickup* slot = nullptr;
    for (auto& h : m_healthPickups) {
        if (!h.active) {
            slot = &h;
            break;
        }
    }
    if (!slot) return;
    
    if (!slot->barH) {
        slot->barH = Primitives::createCube(28, 4, 4, &m_healthMat);
        slot->barV = Primitives::createCube(4, 28, 4, &m_healthMat);
        m_scene.addObject(slot->barH);
        m_scene.addObject(slot->barV);
    }
    
    float radians = playerAngle * M_PI / 180.0f;
    float spawnDist = 220 + (rand() % 180);
    float lateralOffset = (rand() % 160) - 80;
    
    float perpX = cosf(radians);
    float perpZ = -sinf(radians);
    
    slot->x = playerX + sinf(radians) * spawnDist + perpX * lateralOffset;
    slot->z = playerZ + cosf(radians) * spawnDist + perpZ * lateralOffset;
    slot->active = true;
    
    showHealthPickup(*slot);
}

int World::checkHealthPickups(float playerX, float playerZ, float playerWidth,
                              float* outX, float* outZ) {
    int healed = 0;
    float collisionDist = (playerWidth + 25) / 2;
    
    for (auto& h : m_healthPickups) {
        if (!h.active) continue;
        float dx = h.x - playerX;
        float dz = h.z - playerZ;
        float dist = sqrtf(dx * dx + dz * dz);
        if (dist < collisionDist) {
            healed = HEAL_AMOUNT;
            if (outX) *outX = h.x;
            if (outZ) *outZ = h.z;
            hideHealthPickup(h);
            break;  // One pickup per frame
        }
    }
    return healed;
}

void World::spawnPylon(float playerX, float playerZ, float playerAngle) {
    Pylon* slot = nullptr;
    for (auto& p : m_pylons) {
        if (!p.active) {
            slot = &p;
            break;
        }
    }
    if (!slot) return;
    
    if (!slot->obj) {
        slot->obj = Primitives::createPyramid(30, 80, &m_pylonMat);
        slot->obj->isBillboard = false;
        slot->obj->cullingMode = Renderer::CullingMode::NO_CULLING;
        // slot->obj->zBias = 5;
        m_scene.addObject(slot->obj);
    }
    
    float radians = playerAngle * M_PI / 180.0f;
    float spawnDist = 350 + (rand() % 150);
    float lateralOffset = (rand() % 200) - 100;
    
    float perpX = cosf(radians);
    float perpZ = -sinf(radians);
    
    slot->x = playerX + sinf(radians) * spawnDist + perpX * lateralOffset;
    slot->z = playerZ + cosf(radians) * spawnDist + perpZ * lateralOffset;
    slot->active = true;
    
    slot->obj->setPosition((int16_t)slot->x, 0, (int16_t)slot->z);
}

void World::spawnCollectible(float playerX, float playerZ, float playerAngle) {
    Collectible* slot = nullptr;
    for (auto& c : m_collectibles) {
        if (!c.active) {
            slot = &c;
            break;
        }
    }
    if (!slot) return;
    
    if (!slot->obj) {
        slot->obj = Primitives::createSphere(15, 4, &m_collectMat);
        // slot->obj->zBias = 5;
        m_scene.addObject(slot->obj);
    }
    
    float radians = playerAngle * M_PI / 180.0f;
    float spawnDist = 250 + (rand() % 200);
    float lateralOffset = (rand() % 140) - 70;
    
    float perpX = cosf(radians);
    float perpZ = -sinf(radians);
    
    slot->x = playerX + sinf(radians) * spawnDist + perpX * lateralOffset;
    slot->z = playerZ + cosf(radians) * spawnDist + perpZ * lateralOffset;
    slot->active = true;
    
    slot->obj->setPosition((int16_t)slot->x, 20, (int16_t)slot->z);
}

bool World::checkPylonCollision(float playerX, float playerZ, float playerWidth) {
    float collisionDist = (playerWidth + 30) / 2;
    
    for (const auto& p : m_pylons) {
        if (!p.active) continue;
        float dx = p.x - playerX;
        float dz = p.z - playerZ;
        float dist = sqrtf(dx * dx + dz * dz);
        if (dist < collisionDist) {
            return true;
        }
    }
    return false;
}

bool World::pointHitsActivePylon(float x, float z, float hitRadius) const {
    for (const auto& p : m_pylons) {
        if (!p.active) continue;
        float dx = p.x - x;
        float dz = p.z - z;
        float dist = sqrtf(dx * dx + dz * dz);
        if (dist < hitRadius) {
            return true;
        }
    }
    return false;
}

int World::checkCollectibles(float playerX, float playerZ, float playerWidth, float* outX, float* outZ) {
    int points = 0;
    float collisionDist = (playerWidth + 30) / 2;
    
    for (auto& c : m_collectibles) {
        if (!c.active) continue;
        float dx = c.x - playerX;
        float dz = c.z - playerZ;
        float dist = sqrtf(dx * dx + dz * dz);
        if (dist < collisionDist) {
            points += 10;
            if (outX) *outX = c.x;
            if (outZ) *outZ = c.z;
            c.active = false;
            if (c.obj) c.obj->setPosition(0, -1000, 0);
        }
    }
    return points;
}

void World::reset() {
    m_pylonTimer = 0;
    m_collectTimer = 0;
    m_healthSpawnTimer = 0;
    
    for (auto& p : m_pylons) {
        p.active = false;
        if (p.obj) p.obj->setPosition(0, -1000, 0);
    }
    for (auto& c : m_collectibles) {
        c.active = false;
        if (c.obj) c.obj->setPosition(0, -1000, 0);
    }
    for (auto& h : m_healthPickups) {
        hideHealthPickup(h);
    }
}

} // namespace Game
