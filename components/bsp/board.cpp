#include "bsp/board.hpp"

#include <cinttypes>        // PRIu32: prints uint32_t

#include "esp_chip_info.h"  // esp_chip_info(): chip revision, cores
#include "esp_flash.h"      // esp_flash_get_size()
#include "esp_log.h"        // ESP_LOGI(): prints to the log
#include "esp_psram.h"      // esp_psram_is_initialized(), esp_psram_get_size()

namespace bsp {

namespace  {
constexpr const char* kTag = "bsp";
}

// Reads the real flash size from the chip, in bytes.
// Flash keeps the program and data when the power is off.
uint32_t Board::flash_size_bytes() {
    uint32_t size = 0;  // stays 0 if the read fails
    // NULL = the main flash chip; &size = where to store the result
    esp_flash_get_size(NULL, &size);
    return size;
} // end of flash_size_bytes

// Returns the PSRAM size, in bytes.
// PSRAM is extra RAM outside the chip's own RAM; it is cleared at power-off.
size_t Board::psram_size_bytes() {
    // condition ? value if true : value if false
    return esp_psram_is_initialized() ? esp_psram_get_size() : 0;
} // end of psram_size_bytes

void Board::log_info() {
    // Ask ESP-IDF to fill in the chip details
    esp_chip_info_t chip{};
    esp_chip_info(&chip);

    // Convert bytes to MB
    const uint32_t flash_mb = flash_size_bytes() / (1024 * 1024);
    const unsigned psram_mb = static_cast<unsigned>(psram_size_bytes() / (1024 * 1024));

    ESP_LOGI(kTag, "Board  : %s", kName);
    // revision is major * 100 + minor, for example 2 = v0.2
    ESP_LOGI(kTag, "Chip   : ESP32-S3 rev v%d.%d, %d core(s)",
             chip.revision / 100, chip.revision % 100, chip.cores);
    ESP_LOGI(kTag, "Flash  : %" PRIu32 " MB", flash_mb);
    ESP_LOGI(kTag, "PSRAM  : %u MB", psram_mb);
} // end of log_info

} // end of namespace bsp