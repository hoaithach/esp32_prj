/*
 * App board_test: kiem tra phan cung tren mach.
 * Hien tai: nhap nhay LED RGB mau do, sang 500 ms, tat 500 ms.
 */

#include "bsp/board_pins.hpp"      /* bsp::pins::kRgbLed: so chan cua LED */
#include "drivers/status_led.hpp"  /* drivers::StatusLed */
#include "os/task.hpp"             /* os::delay_ms() */

/*
 * Diem bat dau cua chuong trinh, ESP-IDF tu goi khi mach khoi dong.
 * extern "C": giu ten ham theo kieu C, vi ESP-IDF viet bang C.
 */
extern "C" void app_main() {
    /* Tao LED; constructor khoi tao phan cung ngay tai day */
    drivers::StatusLed led{bsp::pins::kRgbLed};

    /* Khoi tao that bai thi dung lai; driver da in loi ra log */
    if (!led.ok()) {
        return;
    }

    /* Lap mai mai, nen led khong bi huy */
    while (true) {
        led.set({25, 0, 0});  /* {do, xanh la, xanh duong}, moi mau 0-255 */
        os::delay_ms(500);    /* cho 500 ms, nhuong CPU cho task khac */
        led.off();
        os::delay_ms(500);
    }
} /* ket thuc app_main */
