#pragma once

#include <cstdint>

namespace Game {

// Color helpers - standard RGB565
namespace Colors {
    constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
        return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
    }
    
    // Synthwave palette
    constexpr uint16_t BLACK       = 0x0000;
    constexpr uint16_t PINK        = rgb(255, 0, 128);
    constexpr uint16_t HOT_PINK    = rgb(255, 20, 147);
    constexpr uint16_t MAGENTA     = rgb(255, 0, 255);
    constexpr uint16_t GRAY        = rgb(140, 140, 150);
    constexpr uint16_t BLUE        = rgb(60, 120, 255);
    constexpr uint16_t CYAN        = rgb(0, 255, 255);
    constexpr uint16_t PURPLE      = rgb(128, 0, 255);
    constexpr uint16_t ORANGE      = rgb(255, 100, 0);
    constexpr uint16_t YELLOW      = rgb(255, 200, 0);
    constexpr uint16_t DARK_PURPLE = rgb(20, 0, 40);
    constexpr uint16_t GRID_PINK   = rgb(255, 0, 100);
    constexpr uint16_t NEON_GREEN  = rgb(0, 120, 0);     // Dark neon green
    constexpr uint16_t HEALTH_GREEN = rgb(0, 255, 80);   // Bright green crosses
    constexpr uint16_t SUN_ORANGE  = rgb(255, 80, 0);
    constexpr uint16_t SUN_YELLOW  = rgb(255, 180, 50);
}

enum class GameState {
    PLAYING,
    GAME_OVER
};

struct TouchInput {
    bool touched;
    int16_t x;
    int16_t y;
};

} // namespace Game
