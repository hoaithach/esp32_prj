#pragma once

/*
 * os::Task: lop boc C++ cho task cua FreeRTOS.
 *
 * Task la mot luong cong viec chay song song voi cac task khac. Class nay cho
 * phep chay mot ham thanh vien cua object trong mot task rieng.
 *
 * - Constructor chi luu thong so, goi start() thi task moi duoc tao.
 * - Destructor tu dong dung task (RAII).
 * - Moi task chi co mot chu so huu, nen khong duoc copy.
 *
 * Vi du:
 *   class Foo {
 *   public:
 *       void start() { task_.start<Foo, &Foo::run>(this); }
 *   private:
 *       void run();                        -> vong lap vo han cua task
 *       os::Task task_{"foo", 4096, 5};    -> ten, stack (byte), do uu tien
 *   };
 */

#include <cstdint>  /* uint32_t */

#include "freertos/FreeRTOS.h"  /* cac kieu co ban; phai dung truoc task.h */
#include "freertos/projdefs.h"  /* pdPASS, pdMS_TO_TICKS() */
#include "freertos/task.h"      /* xTaskCreate(), vTaskDelete(), vTaskDelay() */
#include "portmacro.h"          /* UBaseType_t */

namespace os {

class Task {
public:
    /*
     * Luu thong so, chua tao task.
     * name: ten task, hien trong log khi debug. Chuoi phai con ton tai den luc
     *       goi start(); dung chuoi co dinh nhu "foo" la an toan.
     * stack_bytes: kich thuoc stack, tinh bang byte (ESP-IDF), vi du 4096.
     * priority: do uu tien, so cang lon cang duoc chay truoc.
     */
    Task(const char* name, uint32_t stack_bytes, UBaseType_t priority)
        : name_(name), stack_bytes_(stack_bytes), priority_(priority) {}

    /* Tu dong chay khi object bi huy: dung task neu dang chay. */
    ~Task() { stop(); }

    /* Cam copy: neu hai object giu chung mot task, task se bi xoa hai lan. */
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;

    /*
     * Tao task va chay obj->Method() trong task do.
     * Obj: kieu cua object. Method: ham thanh vien, khong tham so, tra ve void.
     * obj phai con ton tai trong suot thoi gian task chay.
     * Tra ve false neu task da duoc start, hoac khong tao duoc (het RAM).
     */
    template<typename Obj, void (Obj::*Method)()>
    bool start(Obj* obj) {
        /* Da start roi thi khong tao them task nua */
        if (handle_ != nullptr) {
            return false;
        }
        /*
         * FreeRTOS viet bang C, chi nhan ham dang void f(void*), khong nhan ham
         * thanh vien. Lambda nay lam cau noi: doi arg ve Obj* roi goi Method.
         */
        auto entry = [](void* arg) {
            (static_cast<Obj*>(arg)->*Method)();
            vTaskDelete(nullptr);  /* nullptr = xoa chinh task nay; ham task khong duoc return */
        };
        /* obj duoc truyen vao arg; handle_ nhan "tay cam" cua task moi */
        return xTaskCreate(entry, name_, stack_bytes_, obj, priority_, &handle_) == pdPASS;
    } /* ket thuc start */

    /*
     * Xoa task tu ben ngoai. KHONG goi tu ben trong chinh task do.
     * Task bi dung ngay lap tuc, nen chi goi khi task khong giu tai nguyen do
     * dang (mutex, bo nho...).
     */
    void stop() {
        if (handle_ != nullptr) {
            vTaskDelete(handle_);
            handle_ = nullptr;  /* danh dau khong con giu task nao */
        }
    } /* ket thuc stop */

    /*
     * Tra ve true neu task da start va chua goi stop().
     * Luu y: van la true neu Method() tu return, vi handle_ chua duoc xoa.
     */
    [[nodiscard]] bool running() const { return handle_ != nullptr; }

private:
    const char* name_;               /* ten task */
    uint32_t stack_bytes_;           /* kich thuoc stack (byte) */
    UBaseType_t priority_;           /* do uu tien */
    TaskHandle_t handle_ = nullptr;  /* "tay cam" cua task; nullptr = chua co task */
}; /* ket thuc class Task */

/*
 * Tam dung task hien tai it nhat khoang ms mili giay, nhuong CPU cho task khac.
 * inline: cho phep dinh nghia ham trong file .hpp ma khong bi loi trung ten.
 */
inline void delay_ms(uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }

} /* ket thuc namespace os */
