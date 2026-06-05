#include "game.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Game {

OutrunGame::OutrunGame(uint16_t* framebuffer, int width, int height)
    : m_framebuffer(framebuffer)
    , m_width(width)
    , m_height(height)
{
}

OutrunGame::~OutrunGame() {
    delete m_enemy;
    delete m_projectiles;
    delete m_particles;
    delete m_player;
    delete m_world;
    delete m_input;
    delete m_ambient;
    delete m_sunLight;
    delete m_camera;
    delete m_scene;
}

bool OutrunGame::init() {
    m_camera = new Renderer::Camera();
    setupCamera();
    
    m_scene = new Renderer::Scene(m_framebuffer, nullptr, m_width, m_height);
    m_scene->setBackcolor(Colors::DARK_PURPLE);
    m_scene->setCamera(m_camera);
    
    setupLighting();
    
    m_input = new TouchInput_t();
    if (!m_input->init()) {
        return false;
    }
    
    m_world = new World(*m_scene);
    m_player = new Player(*m_scene);
    m_particles = new ParticleSystem(*m_scene);
    m_projectiles = new ProjectileSystem(*m_scene);
    m_enemy = new Enemy(*m_scene, *m_projectiles);
    m_enemy->reset(m_player->getX(), m_player->getZ(), m_player->getAngle());
    
    updateCamera();
    
    return true;
}

void OutrunGame::setupCamera() {
    m_camera->setFOV(static_cast<int32_t>(60), static_cast<int32_t>(m_width));
    m_camera->nearPlane = 10;
    m_camera->farPlane = 1500;
}

void OutrunGame::setupLighting() {
    m_sunLight = new Renderer::DirectionalLight(
        Vector3{20, -30, 0},
        Color{255, 200, 150},
        150
    );
    
    m_ambient = new Renderer::AmbientLight(
        Color{100, 80, 120}
    );
    
    m_scene->setDirectionalLight(m_sunLight);
    m_scene->setAmbientLight(m_ambient);
}

void OutrunGame::updateCamera() {
    float playerX = m_player->getX();
    float playerZ = m_player->getZ();
    float playerAngle = m_player->getAngle();
    
    float radians = playerAngle * M_PI / 180.0f;
    
    float camX = playerX - sinf(radians) * m_cameraDistance;
    float camZ = playerZ - cosf(radians) * m_cameraDistance;
    float camY = m_cameraHeight;
    
    float lookX = playerX + sinf(radians) * m_cameraLookAhead;
    float lookZ = playerZ + cosf(radians) * m_cameraLookAhead;
    float lookY = 20;
    
    m_camera->setPosition((int16_t)camX, (int16_t)camY, (int16_t)camZ);
    m_camera->lookAt(Vector3{(int16_t)lookX, (int16_t)lookY, (int16_t)lookZ});
}

void OutrunGame::handlePlayerFire(const TouchInput& touch) {
    if (m_fireCooldown > 0) return;
    
    if (!touch.touched) return;
    
    if (TouchZones::isFire(touch.x, m_width)) {
        m_projectiles->firePlayerProjectile(
            m_player->getX(),
            m_player->getZ(),
            m_player->getAngle()
        );
        m_fireCooldown = FIRE_COOLDOWN;
    }
}

void OutrunGame::update(float deltaTime) {
    TouchInput touch = m_input->read();
    
    // Update cooldowns
    if (m_fireCooldown > 0) m_fireCooldown -= deltaTime;
    
    // Always update particles and projectiles
    m_particles->update(deltaTime);
    m_projectiles->update(deltaTime);
    
    if (m_state == GameState::PLAYING) {
        // Update player
        m_player->update(touch, deltaTime, m_width);
        
        // Handle player firing
        handlePlayerFire(touch);
        
        // Update world
        m_world->update(deltaTime, 
                       m_player->getX(), 
                       m_player->getZ(), 
                       m_player->getAngle());
        
        // Update enemy
        m_enemy->update(deltaTime, m_player->getX(), m_player->getZ(), m_player->getAngle());
        
        // Respawn enemy if dead
        if (!m_enemy->isAlive()) {
            m_score += 50;  // Bonus for killing enemy
            m_particles->spawnDeathEffect(m_enemy->getX(), m_enemy->getZ());
            m_enemy->respawn(m_player->getX(), m_player->getZ(), m_player->getAngle());
        }
        
        // Update camera
        updateCamera();
        
        // Destroy projectiles that hit pylons
        m_projectiles->checkPylonHits(*m_world);
        
        // Check for collectibles
        float collectX, collectZ;
        int points = m_world->checkCollectibles(m_player->getX(),
                                                m_player->getZ(),
                                                m_player->getWidth(),
                                                &collectX, &collectZ);
        if (points > 0) {
            m_score += points;
            m_particles->spawnCollectEffect(collectX, collectZ);
        }
        
        // Green cross health pickups
        float healthX, healthZ;
        int healed = m_world->checkHealthPickups(m_player->getX(),
                                                 m_player->getZ(),
                                                 m_player->getWidth(),
                                                 &healthX, &healthZ);
        if (healed > 0) {
            m_playerHealth += healed;
            if (m_playerHealth > MAX_HEALTH) {
                m_playerHealth = MAX_HEALTH;
            }
            m_particles->spawnCollectEffect(healthX, healthZ);
        }
        
        // Check player projectile hitting enemy
        if (m_projectiles->checkEnemyHit(m_enemy->getX(), 
                                          m_enemy->getZ(), 
                                          m_enemy->getWidth())) {
            m_enemy->takeDamage();
            m_particles->spawnCollectEffect(m_enemy->getX(), m_enemy->getZ());
        }
        
        // Check enemy projectile hitting player
        if (m_projectiles->checkPlayerHit(m_player->getX(),
                                          m_player->getZ(),
                                          m_player->getWidth())) {
            m_playerHealth--;
            m_particles->spawnCollectEffect(m_player->getX(), m_player->getZ());
        }
        
        // Check pylon collision (damage, not instant death)
        if (m_world->checkPylonCollision(m_player->getX(), 
                                         m_player->getZ(), 
                                         m_player->getWidth())) {
            m_playerHealth--;
            m_particles->spawnCollectEffect(m_player->getX(), m_player->getZ());
        }
        
        // Check if player is dead
        if (m_playerHealth <= 0) {
            m_player->explode();
            m_particles->spawnDeathEffect(m_player->getX(), m_player->getZ());
            m_state = GameState::GAME_OVER;
            m_gameOverTimer = 0;
        }
        
    } else if (m_state == GameState::GAME_OVER) {
        m_gameOverTimer += deltaTime;
        
        if (m_gameOverTimer > 2.0f && touch.touched) {
            m_state = GameState::PLAYING;
            m_player->reset();
            m_world->reset();
            m_particles->reset();
            m_projectiles->reset();
            m_enemy->reset(m_player->getX(), m_player->getZ(), m_player->getAngle());
            m_playerHealth = MAX_HEALTH;
            m_score = 0;
            updateCamera();
        }
    }
}

void OutrunGame::render() {
    m_scene->render();
    
    // Draw score at top center
    Digits::drawNumber(m_framebuffer, m_width, m_height,
                       (int)m_score, m_width / 2, 8, Colors::YELLOW);
    
    // Draw health bar below score
    Digits::drawHealthBar(m_framebuffer, m_width, m_height,
                          m_playerHealth, MAX_HEALTH,
                          m_width / 2, 20, 
                          Colors::HOT_PINK, Colors::DARK_PURPLE);
}

} // namespace Game
