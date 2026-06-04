#pragma once

#include "types.hpp"
#include "driver/i2c.h"

namespace Game {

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
