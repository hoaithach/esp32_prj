#pragma once

#include <cstdint>

// Panel settings for the GMT130-V1.0 screen. These describe the screen itself,
// not the wiring. The GPIO numbers are in board_pins.hpp.
namespace bsp::lcd {

    // ------------------------------------------------------------------------
    // Resolution: the visible area, in pixels
    //
    // Each pixel takes 2 bytes (RGB565), so one full frame is
    // 240 x 240 x 2 = 115,200 bytes.
    // ------------------------------------------------------------------------
    inline constexpr uint16_t kWidth  = 240;  // columns (X axis)
    inline constexpr uint16_t kHeight = 240;  // rows (Y axis)

    // ------------------------------------------------------------------------
    // Offset: where the visible area starts in the ST7789 memory, in pixels
    //
    // The ST7789 has memory for 240 x 320 pixels, but this screen shows only
    // 240 x 240 of them. With no rotation, the visible area starts at (0, 0).
    //
    // Change these if the picture is shifted or has a strip of noise at an edge.
    // If you rotate the picture, one of them may need to be 80 (320 - 240).
    // ------------------------------------------------------------------------
    inline constexpr uint16_t kOffsetX = 0;  // columns to skip
    inline constexpr uint16_t kOffsetY = 0;  // rows to skip

    // ------------------------------------------------------------------------
    // SPI mode: how the clock behaves (0 to 3)
    //
    //   Mode 0: the clock rests low;  data is read on the rising edge
    //   Mode 3: the clock rests high; data is read on the rising edge
    //
    // Modules without a CS pin usually need mode 3. With the wrong mode, the
    // backlight turns on but the screen stays blank.
    // ------------------------------------------------------------------------
    inline constexpr uint8_t kSpiMode = 3;

    // ------------------------------------------------------------------------
    // Color inversion
    //
    // IPS panels such as this one need inversion turned on to show true colors.
    // If the picture looks like a photo negative (black appears white, red
    // appears cyan), flip this value.
    // ------------------------------------------------------------------------
    inline constexpr bool kInvertColors = true;

    // ------------------------------------------------------------------------
    // SPI clock speed, in Hz (one bit per clock pulse)
    //
    // A full frame is 115,200 x 8 = 921,600 bits, so at 20 MHz it takes about
    // 46 ms to send: at most about 21 full frames per second. Updating only
    // part of the screen is faster.
    //
    // 20 MHz is a safe speed for breadboard wires. Short, solid wiring may allow
    // a higher speed, such as 40 MHz. Lower it if you see random wrong pixels.
    // ------------------------------------------------------------------------
    inline constexpr uint32_t kPixelClockHz = 20'000'000;  // ' only separates digits

}
