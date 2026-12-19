#pragma once
/*
 * ESP32-S3-DevKitC-1 (N16R8: 16 MB flash, 8 MB octal PSRAM) - full pinout
 *
 * Board held with the antenna at the top and the USB ports at the bottom.
 * "Project use" is how this project wires the pin; "-" means free.
 *
 * LEFT HEADER (J1), top to bottom
 *  No | Pin    | Other functions                  | Project use
 * ----+--------+----------------------------------+---------------------------
 *   1 | 3V3    | 3.3 V power                      | Power
 *   2 | 3V3    | 3.3 V power                      | Power
 *   3 | RST    | Chip reset (EN)                  | RESET button
 *   4 | GPIO4  | ADC1_CH3, TOUCH4                 | Microphone WS
 *   5 | GPIO5  | ADC1_CH4, TOUCH5                 | Microphone SCK
 *   6 | GPIO6  | ADC1_CH5, TOUCH6                 | Microphone SD
 *   7 | GPIO7  | ADC1_CH6, TOUCH7                 | Speaker DIN
 *   8 | GPIO15 | ADC2_CH4, U0RTS, XTAL_32K_P      | Speaker BCLK
 *   9 | GPIO16 | ADC2_CH5, U0CTS, XTAL_32K_N      | Speaker LRC
 *  10 | GPIO17 | ADC2_CH6, U1TXD                  | -
 *  11 | GPIO18 | ADC2_CH7, U1RXD                  | -
 *  12 | GPIO8  | ADC1_CH7, TOUCH8                 | LCD RES
 *  13 | GPIO3  | ADC1_CH2, TOUCH3                 | Avoid: strapping pin
 *  14 | GPIO46 | -                                | Avoid: strapping pin
 *  15 | GPIO9  | ADC1_CH8, TOUCH9, FSPIHD         | LCD DC
 *  16 | GPIO10 | ADC1_CH9, TOUCH10, FSPICS0       | - (the LCD has no CS pin)
 *  17 | GPIO11 | ADC2_CH0, TOUCH11, FSPID         | LCD SDA (MOSI)
 *  18 | GPIO12 | ADC2_CH1, TOUCH12, FSPICLK       | LCD SCK
 *  19 | GPIO13 | ADC2_CH2, TOUCH13, FSPIQ         | -
 *  20 | GPIO14 | ADC2_CH3, TOUCH14, FSPIWP        | LCD BLK (backlight)
 *  21 | 5V     | 5 V power                        | Power
 *  22 | GND    | Ground                           | Ground
 *
 * RIGHT HEADER (J3), top to bottom
 *  No | Pin    | Other functions                  | Project use
 * ----+--------+----------------------------------+---------------------------
 *   1 | GND    | Ground                           | Ground
 *   2 | GPIO43 | U0TXD                            | Reserved: serial log (TX)
 *   3 | GPIO44 | U0RXD                            | Reserved: serial log (RX)
 *   4 | GPIO1  | ADC1_CH0, TOUCH1                 | -
 *   5 | GPIO2  | ADC1_CH1, TOUCH2                 | -
 *   6 | GPIO42 | MTMS (JTAG)                      | -
 *   7 | GPIO41 | MTDI (JTAG)                      | Button C
 *   8 | GPIO40 | MTDO (JTAG)                      | Button B
 *   9 | GPIO39 | MTCK (JTAG)                      | Button A
 *  10 | GPIO38 | FSPIWP                           | RGB LED on board v1.1
 *  11 | GPIO37 | SPIDQS                           | Do not use: octal PSRAM
 *  12 | GPIO36 | SPIIO7                           | Do not use: octal PSRAM
 *  13 | GPIO35 | SPIIO6                           | Do not use: octal PSRAM
 *  14 | GPIO0  | -                                | BOOT button (strapping pin)
 *  15 | GPIO45 | -                                | Avoid: strapping pin
 *  16 | GPIO48 | SPICLK_N                         | RGB LED on board v1.0
 *  17 | GPIO47 | SPICLK_P                         | -
 *  18 | GPIO21 | -                                | -
 *  19 | GPIO20 | ADC2_CH9, USB_D+                 | Reserved: native USB
 *  20 | GPIO19 | ADC2_CH8, USB_D-                 | Reserved: native USB
 *  21 | GND    | Ground                           | Ground
 *  22 | GND    | Ground                           | Ground
 *
 * Notes
 *  - GPIO logic is 3.3 V. Never apply 5 V to a GPIO.
 *  - Strapping pins (GPIO0, 3, 45, 46) are sampled at reset and affect booting.
 *  - Prefer ADC1 for analog inputs: ADC2 readings can fail while Wi-Fi is on.
 *  - GPIO26-34 are used by the flash/PSRAM and are not on the headers.
 */

#include <cstdint>

#include "driver/gpio.h"
#include "sdkconfig.h"

namespace bsp::pins {

    // ------------------------------------------------------------------------
    // I2S audio
    //
    // I2S is a digital audio bus with three signals:
    //   - Bit clock (SCK / BCLK): one pulse per data bit.
    //   - Word select (WS / LRC): low = left channel, high = right channel.
    //     Its frequency equals the sample rate.
    //   - Data (SD / DIN): the audio samples, most significant bit first.
    //
    // RX and TX are named from the ESP32's point of view. The ESP32 is the I2S
    // master in both directions, so it always generates both clocks.
    // The microphone and the amplifier use separate pins, so each one can run
    // on its own I2S port with its own sample format.
    // ------------------------------------------------------------------------

    // Microphone INMP441 (I2S RX: microphone -> ESP32)
    //   Power : VDD -> 3V3 only (not 5 V), GND -> GND
    //   L/R   : tied to GND, so the microphone sends on the left channel
    //   Format: 24-bit samples, each sent in a 32-bit slot
    //   Clock : sample rate x 32 bits x 2 channels (16 kHz -> 1.024 MHz)
    inline constexpr gpio_num_t kMicSck = GPIO_NUM_5;  // SCK, output: bit clock
    inline constexpr gpio_num_t kMicWs  = GPIO_NUM_4;  // WS,  output: word select
    inline constexpr gpio_num_t kMicSd  = GPIO_NUM_6;  // SD,  input:  audio data from the microphone

    // Amplifier MAX98357A (I2S TX: ESP32 -> amplifier -> speaker)
    //   Power : Vin -> 5V for more volume, GND -> GND (shared with the ESP32)
    //   GAIN  : left unconnected = 9 dB, the default gain
    //   SD    : left unconnected. Here SD means "shutdown", not "serial data"
    //   Output: connect the speaker to the + and - terminals only; never
    //           connect either terminal to GND
    inline constexpr gpio_num_t kSpkBclk = GPIO_NUM_15;  // BCLK, output: bit clock
    inline constexpr gpio_num_t kSpkLrc  = GPIO_NUM_16;  // LRC,  output: word select
    inline constexpr gpio_num_t kSpkDin  = GPIO_NUM_7;   // DIN,  output: audio data (an input on the amplifier)

    // ------------------------------------------------------------------------
    // LCD ST7789 (SPI): module GMT130-V1.0, 1.3" IPS, 240 x 240
    //
    // SPI sends pixels one bit at a time: the clock (SCK) sets the pace and the
    // data line (SDA) carries the bits. The link is write-only: the module has
    // no MISO pin, so the ESP32 cannot read anything back from the screen.
    //
    //   Module pins: GND, VCC, SCK, SDA, RES, DC, BLK
    //   Power      : VCC -> 3V3, GND -> GND
    //   No CS pin  : the screen is always selected, so do not share this SPI
    //                bus with another device
    // ------------------------------------------------------------------------
    inline constexpr gpio_num_t kLcdSclk = GPIO_NUM_12;  // SCK, output: SPI clock
    inline constexpr gpio_num_t kLcdMosi = GPIO_NUM_11;  // SDA, output: SPI data (MOSI, not I2C)
    inline constexpr gpio_num_t kLcdCs   = GPIO_NUM_NC;  // not connected: the module has no CS pin
    inline constexpr gpio_num_t kLcdDc   = GPIO_NUM_9;   // DC,  output: low = command, high = data
    inline constexpr gpio_num_t kLcdRst  = GPIO_NUM_8;   // RES, output: reset, active low
    inline constexpr gpio_num_t kLcdBl   = GPIO_NUM_14;  // BLK, output: backlight, high = on

    // ------------------------------------------------------------------------
    // Buttons
    //
    // BOOT (on the board)
    //   Level    : active low (pressed = 0, released = 1)
    //   Strapping: do not hold it during power-up or reset, or the chip enters
    //              download mode instead of running the program
    //   The other on-board button, RST, resets the chip and cannot be read.
    //
    // A, B, C (external 3-pin button modules)
    //   Wiring: VCC -> 3V3 (not 5 V), GND -> GND, OUT -> GPIO
    //   Level : depends on the module. Some output 0 when pressed, others
    //           output 1, so check the module or let the driver detect it.
    //
    // Contacts bounce for a few milliseconds, so the driver must debounce them.
    // ------------------------------------------------------------------------
    inline constexpr gpio_num_t kBtnBoot = GPIO_NUM_0;   // input, on-board BOOT button, active low
    inline constexpr gpio_num_t kBtnA    = GPIO_NUM_39;  // input, OUT of module A
    inline constexpr gpio_num_t kBtnB    = GPIO_NUM_40;  // input, OUT of module B
    inline constexpr gpio_num_t kBtnC    = GPIO_NUM_41;  // input, OUT of module C

    // ------------------------------------------------------------------------
    // On-board RGB LED: WS2812
    //
    // One data wire carries the color as 24 bits (8 each for green, red, blue).
    // The timing is strict, so a driver must generate the signal; setting the
    // pin high or low does not turn the LED on.
    //
    // The GPIO depends on the board version: v1.0 = GPIO48, v1.1 = GPIO38.
    // It is set in menuconfig: "esp32_prj BSP" -> "GPIO of on-board RGB LED".
    // The default is 48.
    // ------------------------------------------------------------------------
    inline constexpr gpio_num_t kRgbLed = static_cast<gpio_num_t>(CONFIG_BSP_RGB_LED_GPIO);  // output, WS2812 data
}
