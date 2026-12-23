#include <cstdint>

#include "drivers/status_led.hpp"
#include "esp_log.h"

// TODO: include bsp/board_pins.hpp, drivers/status_led.hpp, os/task.hpp

namespace {
constexpr const char* kTag = "board_test";
constexpr const uint32_t kBlinkMs = 1000;
}

extern "C" void app_main() {
    ESP_LOGI(kTag, "Start");

    drivers::StatusLed 
    
    
    while (true) {
        
    }
    // TODO: tao LED
    // TODO: kiem tra led.ok()
    // TODO: vong lap: bat, delay, tat, delay
}
