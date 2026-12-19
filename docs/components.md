# Các thư mục trong `components/`

## Component là gì, vì sao phải chia?

Trong ESP-IDF, **component** là một thư viện nhỏ: một thư mục có file `CMakeLists.txt` gọi `idf_component_register(...)`.
App muốn dùng component nào thì ghi tên nó vào `PRIV_REQUIRES`.

Project chia thành 5 component, mỗi cái trả lời một câu hỏi:

| Component | Câu hỏi nó trả lời | Ví dụ |
|---|---|---|
| `bsp` | Mạch này đấu dây thế nào? | Loa nối GPIO 15, 16, 7 |
| `os` | Làm sao chạy nhiều việc cùng lúc? | `Queue<T>`, `Task` |
| `drivers` | Điều khiển từng linh kiện ra sao? | `Speaker::play_tone()` |
| `services` | Các app có gì chung? | Interface `IApp` |
| `net` | Dùng mạng thế nào? | `WifiScanner::scan()` |

Lợi ích của việc chia:

- **Dùng lại:** `board_test` và `clock` dùng chung một class `Button`, không phải chép code.
- **Dễ sửa:** đổi chân GPIO thì chỉ sửa `bsp`; đổi cách phát loa thì chỉ sửa `drivers`.
- **Firmware gọn:** `clock` không khai báo `net` nên không phải build phần WiFi.

## Ai dùng ai?

```
apps/board_test  → bsp, os, drivers, services, net
apps/clock       → bsp, os, drivers, services

drivers          → os   (Button gửi sự kiện vào Queue)
các component còn lại không phụ thuộc lẫn nhau
```

`drivers` **không** phụ thuộc `bsp`. App là nơi ghép hai bên: lấy số chân từ bsp rồi truyền vào driver.
Nhờ vậy driver dùng lại được trên mạch khác.

```cpp
drivers::SpeakerConfig scfg{};
scfg.bclk = pins::kSpkBclk;   // số chân lấy từ bsp
scfg.ws   = pins::kSpkLrc;
scfg.dout = pins::kSpkDin;
speaker_.emplace(scfg);       // class Speaker của drivers
```

## Từng component

### `bsp`: mô tả mạch

BSP là viết tắt của *Board Support Package*.

| File | Nội dung |
|---|---|
| `include/bsp/board_pins.hpp` | Toàn bộ số GPIO |
| `include/bsp/lcd_config.hpp` | Thông số màn hình (kích thước, offset, SPI mode, đảo màu, tốc độ SPI) |
| `include/bsp/board.hpp`, `board.cpp` | Đọc dung lượng flash, PSRAM và in thông tin chip |
| `Kconfig` | Thêm mục chọn chân LED RGB (48 hoặc 38) vào `idf.py menuconfig` |

**Sửa khi:** đấu lại dây, đổi màn hình hoặc đổi mạch.

### `os`: lớp bọc C++ cho FreeRTOS

FreeRTOS là hệ điều hành nhỏ chạy trên chip, có API kiểu C. Component này bọc lại để dùng an toàn hơn.
Nó chỉ có header, không có file `.cpp`.

| File | Nội dung |
|---|---|
| `include/os/queue.hpp` | `Queue<T>`: hàng đợi chuyển dữ liệu giữa các task, hoặc từ ngắt (ISR) sang task. Tự giải phóng khi bị huỷ |
| `include/os/task.hpp` | `Task`: chạy một hàm của object trong task riêng. Kèm hàm `delay_ms()` |

**Sửa khi:** cần thêm công cụ FreeRTOS khác, ví dụ mutex hoặc timer.

### `drivers`: điều khiển linh kiện

Mỗi linh kiện là một class, gồm một file `.hpp` (cách dùng) và một file `.cpp` (cách làm).

| Class | Linh kiện | Giao tiếp | Hàm chính |
|---|---|---|---|
| `StatusLed` | LED RGB WS2812 trên mạch | RMT | `set()`, `off()` |
| `Button` | Nút BOOT, A, B | GPIO + ngắt | `is_pressed()`, gửi `ButtonEvent` vào queue |
| `Display` | Màn ST7789 | SPI | `fill()`, `fill_rect()`, `set_backlight()` |
| `Speaker` | Ampli MAX98357A | I2S phát | `write()`, `play_tone()`, `play_silence()` |
| `Microphone` | Mic INMP441 | I2S thu | `read()`, `measure()` |

Mọi driver có chung cách dùng: tạo object để khởi tạo phần cứng, gọi `ok()` để kiểm tra,
object bị huỷ thì phần cứng được trả lại.

File `idf_component.yml` khai báo thư viện ngoài `espressif/led_strip`, được tự tải khi build lần đầu.

**Sửa khi:** thêm linh kiện mới hoặc thêm chức năng cho linh kiện đang có.

### `services`: phần dùng chung cho các app

Hiện chỉ có `include/services/app.hpp`, định nghĩa interface `IApp`. Mọi app phải có `name()`, `start()` và `stop()`.

Đây là chỗ dành cho các service sẽ làm sau như `Clock`, `AudioOut`, `AlarmManager`, `Ble`.

**Khác driver thế nào?** Driver chỉ biết một linh kiện ("phát mẫu âm thanh này"). Service xử lý việc ở mức cao hơn
("chuông báo thức được ưu tiên hơn nhạc") và dùng driver bên dưới.

### `net`: mạng

Cùng tầng với `services`, nhưng tách riêng vì WiFi rất nặng.

| File | Nội dung |
|---|---|
| `include/net/wifi_scanner.hpp`, `wifi_scanner.cpp` | `WifiScanner::scan()`: bật WiFi, quét các mạng xung quanh, rồi tắt. Chưa kết nối vào mạng nào |

**Sửa khi:** làm phần kết nối WiFi và lấy giờ qua mạng (mốc M3).

## Bên trong một component

```
drivers/
├── CMakeLists.txt                       khai báo file nguồn và component cần dùng
├── idf_component.yml                    thư viện ngoài (không bắt buộc)
├── speaker.cpp                          phần cài đặt
└── include/drivers/speaker.hpp          phần công khai, nơi khác được #include
```

Đường dẫn `include/drivers/` trông dài nhưng có chủ đích: khi viết `#include "drivers/speaker.hpp"`,
nhìn là biết file thuộc tầng nào, và không trùng tên với header của thư viện khác.

Trong `CMakeLists.txt`:

- `REQUIRES`: component xuất hiện trong header `.hpp`, nên nơi dùng cũng cần thấy nó.
- `PRIV_REQUIRES`: component chỉ dùng bên trong file `.cpp`.

## Code mới nên đặt ở đâu?

| Bạn muốn viết | Đặt ở |
|---|---|
| Số chân, thông số của mạch | `bsp` |
| Điều khiển một linh kiện mới | `drivers` |
| Chức năng nhiều app cùng dùng | `services` |
| Chức năng cần WiFi | `net` |
| Logic chỉ của một app | `apps/<tên app>/main/` |
