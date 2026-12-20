/*
 * Phan cai dat cua drivers::StatusLed. Cach dung: xem drivers/status_led.hpp.
 */

#include "drivers/status_led.hpp"

#include "esp_err.h"    /* esp_err_t, esp_err_to_name() */
#include "esp_log.h"    /* ESP_LOGE(): in loi ra log */
#include "led_strip.h"  /* led_strip_new_rmt_device(), led_strip_set_pixel()... */

namespace drivers {

/* namespace khong ten: kTag chi dung duoc trong file nay, khong trung file khac. */
namespace {
constexpr const char* kTag = "status_led";  /* ten hien o dau moi dong log */
}

/* Khoi tao LED tren chan pin. Neu that bai thi strip_ = nullptr, ok() = false. */
StatusLed::StatusLed(gpio_num_t pin) {
    /* Mo ta con LED. {} dua moi truong chua gan ve 0, tranh gia tri rac. */
    led_strip_config_t strip_config{};
    strip_config.strip_gpio_num = pin;
    strip_config.max_leds = 1;  /* tren mach chi co mot bong */
    strip_config.led_model = LED_MODEL_WS2812;
    /* WS2812 nhan mau theo thu tu: xanh la, do, xanh duong */
    strip_config.color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB;

    /* Cau hinh RMT: phan cung phat xung dieu khien LED */
    led_strip_rmt_config_t rmt_config{};
    rmt_config.clk_src = RMT_CLK_SRC_DEFAULT;
    rmt_config.resolution_hz = 10 * 1000 * 1000;  /* 10 MHz: moi nhip dai 0.1 us */

    /* Tao LED; thanh cong thi thu vien ghi "tay cam" vao strip_ */
    const esp_err_t err = led_strip_new_rmt_device(&strip_config, &rmt_config, &strip_);
    if (err != ESP_OK) {
        /* esp_err_to_name(): doi ma loi thanh ten de doc */
        ESP_LOGE(kTag, "Init failed on GPIO%d: %s", static_cast<int>(pin), esp_err_to_name(err));
        strip_ = nullptr;
        return;
    }
    off();  /* WS2812 co the con giu mau cu, nen tat truoc khi dung */
} /* ket thuc constructor */

/* Tra lai phan cung RMT. Khong tat LED: bong van co the giu mau cuoi cung. */
StatusLed::~StatusLed() {
    /* nullptr: khoi tao that bai, khong co gi de tra lai */
    if (strip_ != nullptr) {
        led_strip_del(strip_);
    }
} /* ket thuc destructor */

void StatusLed::set(Rgb color) {
    if (strip_ == nullptr) {
        return;
    }
    /* Buoc 1: ghi mau vao bo nho dem, LED chua doi mau. 0 = bong dau tien. */
    led_strip_set_pixel(strip_, 0, color.r, color.g, color.b);
    /* Buoc 2: gui bo nho dem ra LED, luc nay LED moi doi mau */
    led_strip_refresh(strip_);
} /* ket thuc set */

void StatusLed::off() {
    if (strip_ != nullptr) {
        led_strip_clear(strip_);  /* dat moi bong ve 0 va gui ra LED luon */
    }
} /* ket thuc off */

} /* ket thuc namespace drivers */
