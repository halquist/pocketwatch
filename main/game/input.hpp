#pragma once

#include "types.hpp"
#include "driver/i2c.h"

namespace Game {

// Screen is 240px wide; center strip fires, outer strips steer (with gaps).
struct TouchZones {
    static constexpr int FIRE_HALF_WIDTH = 50;
    static constexpr int STEER_GAP = 8;  // Dead zone between fire and steer

    static int centerX(int screenWidth) { return screenWidth / 2; }

    static bool isFire(int x, int screenWidth) {
        int c = centerX(screenWidth);
        return x > c - FIRE_HALF_WIDTH && x < c + FIRE_HALF_WIDTH;
    }

    static bool isSteerLeft(int x, int screenWidth) {
        int c = centerX(screenWidth);
        return x < c - FIRE_HALF_WIDTH - STEER_GAP;
    }

    static bool isSteerRight(int x, int screenWidth) {
        int c = centerX(screenWidth);
        return x > c + FIRE_HALF_WIDTH + STEER_GAP;
    }
};

class TouchInput_t {
public:
    bool init();
    TouchInput read();
    
private:
    static constexpr uint8_t CHSC6X_ADDR = 0x2e;
    static constexpr uint8_t CHSC6X_READ_LEN = 5;
    static constexpr gpio_num_t I2C_SDA = GPIO_NUM_5;   // D4
    static constexpr gpio_num_t I2C_SCL = GPIO_NUM_6;   // D5
    static constexpr gpio_num_t TOUCH_INT = GPIO_NUM_44; // D7
    
    bool isPressed();
    bool readBytes(uint8_t* data, size_t len);
};

} // namespace Game
