#pragma once

/*
 * os::Queue<T>: lop boc C++ cho queue (hang doi) cua FreeRTOS.
 *
 * Queue chuyen du lieu an toan tu task nay sang task khac, hoac tu ngat (ISR)
 * sang task. Phan tu nao vao truoc thi ra truoc.
 *
 * - Constructor tao queue, destructor xoa queue (RAII).
 * - Moi queue chi co mot chu so huu, nen khong duoc copy.
 * - T phai copy duoc theo tung byte, vi FreeRTOS chep du lieu theo byte.
 *
 * Vi du:
 *   os::Queue<int> queue{8};            -> chua toi da 8 phan tu
 *   queue.send(42);                     -> gui mot phan tu vao queue
 *   const auto item = queue.receive();  -> cho den khi co phan tu
 *   if (item) { ... }                  -> rong neu het thoi gian cho
 */

#include <optional>     /* std::optional: co gia tri, hoac rong khi het gio cho */
#include <type_traits>  /* std::is_trivially_copyable_v: kiem tra kieu T luc build */
#include <utility>      /* std::exchange(): dung khi move queue */

#include "freertos/FreeRTOS.h"  /* cac kieu co ban; phai dung truoc queue.h */
#include "freertos/queue.h"     /* xQueueCreate(), xQueueSend(), xQueueReceive() */

namespace os {

/* T la kieu cua moi phan tu, vi du Queue<int> thi T la int. */
template <typename T>
class Queue {
    /* Dung build neu T khong copy theo byte duoc (vi du std::string). */
    static_assert(std::is_trivially_copyable_v<T>,
                  "FreeRTOS queue copies raw bytes: T must be trivially copyable");

public:
    /*
     * Tao queue chua toi da length phan tu, moi phan tu rong sizeof(T) byte.
     * Co the that bai khi het RAM, nen hay goi valid() de kiem tra.
     * explicit: khong cho tu dong doi mot so thanh Queue.
     */
    explicit Queue(UBaseType_t length) : handle_(xQueueCreate(length, sizeof(T))) {}

    /* Tu dong chay khi object bi huy: xoa queue, tra lai RAM. */
    ~Queue() {
        /* nullptr: tao queue that bai, hoac queue da chuyen cho object khac */
        if (handle_ != nullptr) {
            vQueueDelete(handle_);
        }
    } /* ket thuc destructor */

    /* Cam copy: neu hai object giu chung mot queue, queue se bi xoa hai lan. */
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    /*
     * Move constructor: lay queue cua other, sau do other thanh rong.
     * Vi du: Queue<int> b = std::move(a);
     */
    Queue(Queue&& other) noexcept : handle_(std::exchange(other.handle_, nullptr)) {}

    /*
     * Move assignment: xoa queue dang giu, roi lay queue cua other.
     * Vi du: b = std::move(a);
     */
    Queue& operator=(Queue&& other) noexcept {
        /* Bo qua neu tu gan cho chinh minh */
        if (this != &other) {
            if (handle_ != nullptr) {
                vQueueDelete(handle_);
            }
            /* Lay handle cua other, dong thoi dat other.handle_ = nullptr */
            handle_ = std::exchange(other.handle_, nullptr);
        }
        return *this;  /* tra ve chinh object nay */
    } /* ket thuc move assignment */

    /*
     * Tra ve true neu queue da tao thanh cong.
     * [[nodiscard]]: canh bao neu goi ham ma bo qua ket qua.
     */
    [[nodiscard]] bool valid() const { return handle_ != nullptr; }

    /*
     * Gui mot phan tu tu task. KHONG goi ham nay trong ISR.
     * timeout: thoi gian cho (tick) khi queue day; 0 = khong cho.
     * Tra ve false neu queue van day khi het thoi gian cho.
     */
    bool send(const T& item, TickType_t timeout = 0) {
        return xQueueSend(handle_, &item, timeout) == pdTRUE;
    } /* ket thuc send */

    /*
     * Gui mot phan tu tu ISR. ISR khong duoc phep cho, nen khong co timeout.
     * woken: khoi tao bang pdFALSE; ham dat thanh pdTRUE neu vua danh thuc mot
     * task uu tien cao hon. Cuoi ISR phai goi portYIELD_FROM_ISR(woken).
     */
    bool send_from_isr(const T& item, BaseType_t& woken) {
        return xQueueSendFromISR(handle_, &item, &woken) == pdTRUE;
    } /* ket thuc send_from_isr */

    /*
     * Lay mot phan tu ra khoi queue. Chi goi tu task.
     * timeout: thoi gian cho (tick) khi queue rong; mac dinh la cho mai.
     * Tra ve std::nullopt neu het thoi gian ma khong co phan tu nao.
     */
    std::optional<T> receive(TickType_t timeout = portMAX_DELAY) {
        T item{};  /* noi FreeRTOS chep du lieu vao */
        if (xQueueReceive(handle_, &item, timeout) == pdTRUE) {
            return item;
        }
        return std::nullopt;
    } /* ket thuc receive */

private:
    /* "Tay cam" cua queue do FreeRTOS cap; nullptr = khong giu queue nao. */
    QueueHandle_t handle_ = nullptr;
}; /* ket thuc class Queue */

} /* ket thuc namespace os */
