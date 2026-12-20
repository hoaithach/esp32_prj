#pragma once

/*
 * drivers::StatusLed: dieu khien LED RGB WS2812 co san tren mach (1 bong).
 *
 * WS2812 nhan mau qua mot day du lieu, yeu cau thoi gian rat chinh xac. Thu vien
 * espressif/led_strip tao tin hieu do bang RMT (phan cung phat xung cua ESP32).
 *
 * - Constructor khoi tao phan cung, destructor tra lai phan cung (RAII).
 * - Moi LED chi co mot chu so huu, nen khong duoc copy.
 *
 * Vi du:
 *   drivers::StatusLed led{bsp::pins::kRgbLed};
 *   if (led.ok()) {
 *       led.set({25, 0, 0});    -> mau do, do sang khoang 10%
 *       led.off();              -> tat
 *   }
 */

#include <cstdint>  /* uint8_t */

#include "driver/gpio.h"  /* gpio_num_t */

/*
 * Khai bao truoc kieu "tay cam" cua thu vien led_strip. Header nay chi luu con
 * tro nen khong can led_strip.h; chi status_led.cpp moi can include file do.
 * Phai dat ngoai namespace de trung voi kieu cua thu vien.
 */
typedef struct led_strip_t* led_strip_handle_t;

namespace drivers {

/* Mot mau RGB. Moi kenh tu 0 (tat) den 255 (sang nhat); mac dinh la tat. */
struct Rgb {
    uint8_t r = 0;  /* do */
    uint8_t g = 0;  /* xanh la */
    uint8_t b = 0;  /* xanh duong */
}; /* ket thuc struct Rgb */

class StatusLed {
public:
    /*
     * Khoi tao LED tren chan pin.
     * Co the that bai, nen hay goi ok() de kiem tra.
     * explicit: khong cho tu dong doi mot so chan thanh StatusLed.
     */
    explicit StatusLed(gpio_num_t pin);

    /* Tu dong chay khi object bi huy: tra lai phan cung RMT. */
    ~StatusLed();

    /* Cam copy: neu hai object giu chung mot LED, LED se bi giai phong hai lan. */
    StatusLed(const StatusLed&) = delete;
    StatusLed& operator=(const StatusLed&) = delete;

    /*
     * Tra ve true neu khoi tao thanh cong.
     * [[nodiscard]]: canh bao neu goi ham ma bo qua ket qua.
     * const: ham chi doc, khong sua object.
     */
    [[nodiscard]] bool ok() const { return strip_ != nullptr; }

    /* Doi mau LED. Khong lam gi neu khoi tao that bai. */
    void set(Rgb color);

    /* Tat LED. Khong lam gi neu khoi tao that bai. */
    void off();

private:
    /* "Tay cam" cua LED do led_strip cap; nullptr = khoi tao that bai. */
    led_strip_handle_t strip_ = nullptr;
}; /* ket thuc class StatusLed */

} /* ket thuc namespace drivers */
