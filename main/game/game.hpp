#pragma once

#include "Jet.hpp"
#include "types.hpp"
#include "player.hpp"
#include "world.hpp"
#include "input.hpp"
#include "digits.hpp"
#include "particles.hpp"
#include "projectile.hpp"
#include "enemy.hpp"

namespace Game {

class OutrunGame {
public:
    OutrunGame(uint16_t* framebuffer, int width, int height);
    ~OutrunGame();
    
    bool init();
    void update(float deltaTime);
    void render();
    
    float getScore() const { return m_score; }
    
private:
    void setupCamera();
    void setupLighting();
    void updateCamera();
    void handlePlayerFire(const TouchInput& touch);
    
    uint16_t* m_framebuffer;
    int m_width;
    int m_height;
    
    // Jet renderer components
    Renderer::Scene* m_scene = nullptr;
    Renderer::Camera* m_camera = nullptr;
    Renderer::DirectionalLight* m_sunLight = nullptr;
    Renderer::AmbientLight* m_ambient = nullptr;
    
    // Game components
    TouchInput_t* m_input = nullptr;
    World* m_world = nullptr;
    Player* m_player = nullptr;
    ParticleSystem* m_particles = nullptr;
    ProjectileSystem* m_projectiles = nullptr;
    Enemy* m_enemy = nullptr;
    
    // Camera follow parameters
    float m_cameraDistance = 150;
    float m_cameraHeight = 80;
    float m_cameraLookAhead = 100;
    
    // Game state
    GameState m_state = GameState::PLAYING;
    float m_score = 0;
    float m_gameOverTimer = 0;
    
    // Player health
    int m_playerHealth = 5;
    static constexpr int MAX_HEALTH = 5;
    float m_fireCooldown = 0;
    static constexpr float FIRE_COOLDOWN = 0.3f;
};

} // namespace Game
