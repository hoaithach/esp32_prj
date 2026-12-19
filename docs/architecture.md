# Kiến trúc esp32_prj

Giải thích từng thư mục trong `components/`: xem [components.md](components.md).

## Quy tắc phân tầng

1. **Chỉ gọi xuống, không gọi lên.** apps → services → drivers → os / bsp → ESP-IDF.
2. **App không gọi API phần cứng của ESP-IDF** (`gpio_*`, `i2s_*`, `spi_*`...). Chỉ dùng driver hoặc service.
3. **Mọi số GPIO nằm trong `bsp/board_pins.hpp`.** Đổi board thì chỉ sửa bsp.
4. **Tài nguyên dùng chung có một chủ.** Ví dụ `AudioOut` sở hữu I2S + loa; app gửi yêu cầu phát kèm mức ưu tiên
   (chuông báo thức > nhạc), không tự mở I2S.
5. **RAII cho mọi tài nguyên**: constructor xin, destructor trả (queue, task, ISR, kênh RMT, bus SPI...).
   Class giữ tài nguyên thì cấm copy (`= delete`).
6. **ISR làm ít nhất có thể**: đọc nhanh, đẩy sự kiện vào queue, việc còn lại để task xử lý.
7. Mỗi component khai báo đúng `REQUIRES` / `PRIV_REQUIRES` mình cần, để app không dùng thì không bị kéo vào firmware.

## Namespace

| Component | Namespace | Header |
|---|---|---|
| bsp | `bsp` | `bsp/...` |
| os | `os` | `os/...` |
| drivers | `drivers` | `drivers/...` |
| services | `services` | `services/...` |
| net (tầng services, mạng) | `net` | `net/...` |
| apps/* | `apps` | (nội bộ app) |

## Thêm một app mới

```bash
cp -r apps/clock apps/radio
```

1. Đổi `project(clock)` trong `apps/radio/CMakeLists.txt` thành `project(radio)`.
2. Viết class `RadioApp : public services::IApp` trong `apps/radio/main/`.
3. Sửa `app_main.cpp` để tạo `RadioApp`.
4. Trong `apps/radio/main/CMakeLists.txt` chỉ `PRIV_REQUIRES` những component app cần.
5. App không dùng Bluetooth thì để mặc định (tắt) trong `sdkconfig.defaults` cho nhẹ.

Build: `cd apps/radio && idf.py build flash monitor`.

## Hướng phát triển: đổi app lúc chạy

Hai cách, làm sau khi các app đã chạy ổn:

- **Một firmware, nhiều app**: `AppManager` giữ danh sách `IApp*`, chuyển app bằng `stop()` app cũ rồi `start()` app mới.
- **Nhiều firmware trong 16 MB flash**: bảng phân vùng có `ota_0`, `ota_1`, `ota_2`...; mỗi phân vùng một app.
  Giữ nút khi khởi động để chọn, gọi `esp_ota_set_boot_partition()` rồi khởi động lại.

## Giới hạn phần cứng cần nhớ

- ESP32-S3 **chỉ có BLE**, không có Bluetooth Classic → không làm loa Bluetooth (A2DP) được.
  App nhạc Bluetooth cần thêm một mạch ESP32 đời cũ, nối UART với S3.
- ESP32-S3 **không có DAC** → phát âm thanh qua I2S + MAX98357.
