# esp32_prj

Nền tảng nhiều app cho **ESP32-S3-DevKitC-1 N16R8**, viết bằng **ESP-IDF 5.5 + FreeRTOS + Modern C++**.
Một nền dùng chung (bsp / os / drivers / services), phía trên là nhiều app. Mỗi lần nạp một app.

```
┌────────────┐ ┌──────────┐ ┌──────────┐
│ board_test │ │  clock   │ │  radio…  │   apps/      logic riêng của từng app
└─────┬──────┘ └────┬─────┘ └────┬─────┘
──────┴─────────────┴────────────┴──────
  services / net   IApp · WifiScanner · (Clock, AudioOut, Settings, Ble… sẽ thêm)
────────────────────────────────────────
  drivers    StatusLed · Button · Display · Speaker · Microphone
────────────────────────────────────────
  os         Queue<T> · Task   (vỏ C++ cho FreeRTOS)
  bsp        sơ đồ chân, thông số màn, thông tin board
```

## Các app

| App | Dùng để |
|---|---|
| `apps/board_test` | **Chạy đầu tiên.** Kiểm tra lần lượt LED, màn, loa, mic, nút, WiFi; in bảng kết quả |
| `apps/clock` | App mẫu nhỏ: LED đổi màu khi bấm BOOT (mốc M1). Sẽ phát triển thành đồng hồ báo thức |

## Mở bằng Cursor

1. Cài ESP-IDF **v5.5.x** bằng EIM (Custom Installation, chip esp32s3, đường dẫn `C:\Espressif`).
2. Cài extension **ESP-IDF** và **clangd** trong Cursor.
3. **File → Open Workspace from File…** → chọn `esp32_prj.code-workspace`.
4. Khi extension hỏi thư mục project, chọn **app: board_test**.
5. Thanh trạng thái: chip `esp32s3`, cổng `COMx`, flash method `UART` → bấm **Build, Flash and Monitor** (biểu tượng ngọn lửa).

Hoặc gõ lệnh trong **ESP-IDF Terminal** (`F1` → `ESP-IDF: Open ESP-IDF Terminal`):

```bash
cd apps/board_test
idf.py set-target esp32s3      # chỉ cần lần đầu
idf.py -p COM5 build flash monitor   # đổi COM5 theo Device Manager; thoát monitor: Ctrl+]
```

Lần build đầu tự tải component `espressif/led_strip` (cần Internet) và biên dịch toàn bộ ESP-IDF (vài phút).

## board_test chạy thế nào

| # | Bài test | Bạn cần làm | Kết quả |
|---|---|---|---|
| 1 | Board info | — | PASS nếu flash 16 MB, PSRAM 8 MB |
| 2 | RGB LED | Nhìn LED: đỏ → xanh lá → xanh dương (2 lần) | CHECK (tự xác nhận) |
| 3 | Màn ST7789 | Nhìn màn: đỏ, xanh lá, xanh dương, trắng, bàn cờ, viền đỏ 4 cạnh | CHECK |
| 4 | Loa | Nghe 3 tiếng bíp cao dần | CHECK |
| 5 | Mic | Im lặng 1 giây, rồi vỗ tay / nói to 4 giây | PASS nếu tiếng to gấp 3 lần tiếng nền |
| 6 | Nút | Bấm lần lượt BOOT, A (GPIO39), B (GPIO40), mỗi nút có 10 giây | PASS nếu đủ 3 nút |
| 7 | WiFi | — | PASS nếu quét thấy ít nhất 1 mạng |

Cuối cùng log in bảng **SUMMARY**, màn hiện 7 sọc ngang (mỗi sọc một bài test):
**xanh lá = PASS, vàng = CHECK, đỏ = FAIL**.

Sau đó app vào **chế độ tự do**: nói vào mic → thanh âm lượng trên màn + LED xanh sáng theo; bấm nút bất kỳ → bíp + đổi màu thanh.

Bấm nút **RST** trên mạch để chạy lại từ đầu.

## Sơ đồ đấu dây

Xem `components/bsp/include/bsp/board_pins.hpp`.

| Linh kiện | Chân module → GPIO | Nguồn |
|---|---|---|
| Màn GMT130 (7 chân, **không có CS**) | SCK→12, SDA→11, RES→8, DC→9, BLK→14 | VCC→**3V3** |
| MAX98357A | BCLK→15, LRC→16, DIN→7, GAIN/SD để trống, cọc vít → loa | Vin→**5V** |
| INMP441 | SCK→5, WS→4, SD→6, L/R→GND | VDD→**3V3** |
| Module nút A, B | OUT→39, OUT→40 (tự nhận nút kích mức cao hay thấp) | VCC→3V3 |

Không dùng: GPIO35–37 (PSRAM), 19–20 (USB), 43–44 (UART log), 3/45/46 (strapping), GPIO10 (màn không có CS).

## Sự cố thường gặp

| Hiện tượng | Thử |
|---|---|
| Không thấy cổng COM | Cài driver CH343 hoặc CP210x tuỳ chip USB trên mạch |
| LED không sáng | `idf.py menuconfig` → `esp32_prj BSP` → GPIO LED = `38`, hoặc sửa `CONFIG_BSP_RGB_LED_GPIO` trong `sdkconfig.defaults` rồi xoá file `sdkconfig` |
| Màn đen | Kiểm tra VCC=3V3, BLK→14, dây SCK/SDA. Thử đổi `kSpiMode` trong `board_pins.hpp` từ 3 về 0 |
| Màn sai màu (đen thành trắng) | Đổi `kInvertColors` trong `board_pins.hpp` |
| Hình lệch / thiếu viền | Chỉnh `kOffsetX`, `kOffsetY` |
| Loa im | Vin phải 5V, kiểm tra BCLK/LRC/DIN, dây loa ở cọc vít |
| Mic toàn số 0 | Dây SD, L/R phải nối GND, VDD 3V3 |
| Nút A/B không nhận | Kiểm tra dây OUT. Bấm RST mà **không** đè nút để app đoán đúng kiểu nút |
| Mạch tự khởi động lại khi loa kêu | Nguồn yếu: dùng cục sạc 5V/2A, thêm tụ 1000 µF gần ampli |

## Lộ trình

| Mốc | Việc | Trạng thái |
|---|---|---|
| M0–M1 | Log chip, LED, nút qua ISR → queue → task | ✅ |
| Test | board_test: kiểm tra toàn bộ phần cứng | ✅ |
| M2 | LVGL trên màn ST7789, hiện chữ | ⬜ |
| M3 | WiFi + SNTP, service `Clock`, đồng hồ trên màn | ⬜ |
| M4 | Service `AudioOut` (phân xử loa), phát file âm thanh | ⬜ |
| M5 | `AlarmManager`: báo thức, tắt/báo lại bằng nút, lưu NVS | ⬜ |
| M6 | ESP-SR wake word với mic INMP441 | ⬜ |
| M7 | Service `Ble`: đặt báo thức từ app nRF Connect | ⬜ |
