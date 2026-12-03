#include "app_log.h"
#include <USBCDC.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !ARDUINO_USB_CDC_ON_BOOT
extern USBCDC USBSerial;
#endif

static bool s_cdc_log_enabled = false;

#define PSRAM_LOG_LINES    1000
#define FALLBACK_LOG_LINES 250
#define LOG_LINE_MAX_LEN   160

static char*  s_log_lines = nullptr;
static size_t s_log_capacity = 0;
static size_t s_log_head = 0;
static size_t s_log_count = 0;
static portMUX_TYPE s_log_mux = portMUX_INITIALIZER_UNLOCKED;

static inline char* log_slot(size_t idx) {
    return s_log_lines + (idx * LOG_LINE_MAX_LEN);
}

void app_log_init(void) {
    s_log_head = 0;
    s_log_count = 0;
    if (s_log_lines == nullptr) {
        if (psramFound()) {
            char* buf = (char*)ps_malloc(PSRAM_LOG_LINES * LOG_LINE_MAX_LEN);
            if (buf) {
                s_log_lines = buf;
                s_log_capacity = PSRAM_LOG_LINES;
            }
        }
        if (s_log_lines == nullptr) {
            char* buf = (char*)malloc(FALLBACK_LOG_LINES * LOG_LINE_MAX_LEN);
            if (buf) {
                s_log_lines = buf;
                s_log_capacity = FALLBACK_LOG_LINES;
            }
        }
    }
    if (s_log_lines != nullptr && s_log_capacity > 0) {
        memset(s_log_lines, 0, s_log_capacity * LOG_LINE_MAX_LEN);
    }
}

void app_log(const char* tag, const char* format, ...) {
    char msg_buf[128];
    va_list args;
    va_start(args, format);
    vsnprintf(msg_buf, sizeof(msg_buf), format, args);
    va_end(args);

    uint32_t now_ms = millis();
    uint32_t sec = now_ms / 1000;
    uint32_t ms = now_ms % 1000;

    char full_line[LOG_LINE_MAX_LEN];
    snprintf(full_line, sizeof(full_line), "[%04u.%03u] [%s] %s", (unsigned int)sec, (unsigned int)ms, tag, msg_buf);

    // 1. Output to Serial safely (if USB CDC is ready)
    if (Serial) {
        Serial.println(full_line);
    }
#if !ARDUINO_USB_CDC_ON_BOOT
    if (s_cdc_log_enabled && USBSerial) {
        USBSerial.println(full_line);
    }
#endif

    // 2. Store to circular buffer with spinlock protection
    taskENTER_CRITICAL(&s_log_mux);
    if (s_log_lines != nullptr && s_log_capacity > 0) {
        char* dst = log_slot(s_log_head);
        strncpy(dst, full_line, LOG_LINE_MAX_LEN - 1);
        dst[LOG_LINE_MAX_LEN - 1] = '\0';
        s_log_head = (s_log_head + 1) % s_log_capacity;
        if (s_log_count < s_log_capacity) {
            s_log_count++;
        }
    }
    taskEXIT_CRITICAL(&s_log_mux);
}

static void append_json_escaped(String& out, const char* s) {
    out += '"';
    for (const unsigned char* p = (const unsigned char*)s; *p; ++p) {
        unsigned char c = *p;
        if (c == '"' || c == '\\') {
            out += '\\';
            out += (char)c;
        } else if (c == '\n') {
            out += "\\n";
        } else if (c == '\r') {
            out += "\\r";
        } else if (c == '\t') {
            out += "\\t";
        } else if (c < 0x20) {
            char hex[7];
            snprintf(hex, sizeof(hex), "\\u%04x", (unsigned int)c);
            out += hex;
        } else {
            out += (char)c;
        }
    }
    out += '"';
}

String app_log_get_json(void) {
    if (s_log_lines == nullptr || s_log_capacity == 0) {
        return "{\"logs\":[]}";
    }

    size_t cap = s_log_capacity;
    char* snap = (char*)(psramFound() ? ps_malloc(cap * LOG_LINE_MAX_LEN) : malloc(cap * LOG_LINE_MAX_LEN));
    if (!snap) {
        return "{\"logs\":[]}";
    }

    size_t count = 0;
    taskENTER_CRITICAL(&s_log_mux);
    count = s_log_count;
    if (count > 0) {
        size_t start_idx = (count < cap) ? 0 : s_log_head;
        size_t first_part = cap - start_idx;
        if (first_part >= count) {
            memcpy(snap, log_slot(start_idx), count * LOG_LINE_MAX_LEN);
        } else {
            memcpy(snap, log_slot(start_idx), first_part * LOG_LINE_MAX_LEN);
            memcpy(snap + first_part * LOG_LINE_MAX_LEN, log_slot(0), (count - first_part) * LOG_LINE_MAX_LEN);
        }
    }
    taskEXIT_CRITICAL(&s_log_mux);

    String out;
    out.reserve(count * 84 + 32);
    out += "{\"logs\":[";
    for (size_t i = 0; i < count; i++) {
        if (i > 0) out += ',';
        const char* line = snap + (i * LOG_LINE_MAX_LEN);
        append_json_escaped(out, line);
    }
    out += "]}";

    free(snap);
    return out;
}

void app_log_clear(void) {
    taskENTER_CRITICAL(&s_log_mux);
    s_log_head = 0;
    s_log_count = 0;
    taskEXIT_CRITICAL(&s_log_mux);
}

void app_log_set_cdc_enabled(bool enabled) {
    s_cdc_log_enabled = enabled;
}

bool app_log_get_cdc_enabled(void) {
    return s_cdc_log_enabled;
}
