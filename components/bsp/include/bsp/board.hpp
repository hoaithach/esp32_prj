#pragma once

#include <cstddef>
#include <cstdint>

namespace bsp {

// Information about the development board: name, flash size and PSRAM size.
//
// Every member is static, so no object is needed: bsp::Board::log_info();
class Board {
public:
    static constexpr const char* kName = "ESP32-S3-DevKitC-1 N16R8";

    // Memory sizes this board should have, in bytes. They are only compared with
    // the detected sizes; the real configuration is in sdkconfig.defaults.
    static constexpr uint32_t kExpectedFlashBytes = 16U * 1024U * 1024U;  // N16 = 16 MB
    static constexpr size_t   kExpectedPsramBytes = 8U * 1024U * 1024U;   // R8  = 8 MB

    // Detected flash size, in bytes. Returns 0 if it cannot be read.
    [[nodiscard]] static uint32_t flash_size_bytes();

    // Detected PSRAM size, in bytes. Returns 0 if PSRAM is not initialized.
    [[nodiscard]] static size_t psram_size_bytes();

    // Prints the board name, chip, flash size and PSRAM size to the log.
    static void log_info();
};

}  // namespace bsp
