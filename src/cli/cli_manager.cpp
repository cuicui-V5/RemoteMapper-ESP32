#include "cli_manager.h"
#include "version.h"
#include "wifi/wifi_manager.h"
#include "web/api_router.h"
#include "log/app_log.h"
#include "ble/ble_remote_client.h"
#include "audio/audio_pipeline.h"
#include "keymap/key_state_machine.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <ctype.h>
#include <USBCDC.h>
#include "tusb.h"

#if !ARDUINO_USB_CDC_ON_BOOT
extern USBCDC USBSerial;
#endif

extern key_mapper_engine_t g_key_engine;

enum CliPort {
    CLI_PORT_UART = 0,
    CLI_PORT_USB  = 1
};

static String s_uart_buffer = "";
static String s_usb_buffer  = "";

static void handle_command(const String& line, CliPort port);

static void write_chunked(Print& out, const String& data) {
    const size_t len = data.length();
    const char* ptr = data.c_str();
    size_t offset = 0;
    while (offset < len) {
        size_t chunk = len - offset;
        if (chunk > 256) chunk = 256;
        out.write((const uint8_t*)(ptr + offset), chunk);
        offset += chunk;
        if (offset < len) {
            delay(1);
        }
    }
    out.write((const uint8_t*)"\n", 1);
}

static void write_usb_cdc_raw(const String& data) {
    if (!tud_ready()) return;
    const size_t len = data.length();
    const char* ptr = data.c_str();
    size_t offset = 0;
    uint32_t start = millis();
    while (offset < len) {
        size_t avail = tud_cdc_n_write_available(0);
        if (avail == 0) {
            tud_cdc_n_write_flush(0);
            if (millis() - start > 500) break;
            delay(1);
            continue;
        }
        size_t chunk = len - offset;
        if (chunk > avail) chunk = avail;
        size_t written = tud_cdc_n_write(0, ptr + offset, chunk);
        offset += written;
        tud_cdc_n_write_flush(0);
        start = millis();
    }
    uint32_t nl_start = millis();
    while (tud_cdc_n_write_available(0) == 0 && (millis() - nl_start) < 100) {
        tud_cdc_n_write_flush(0);
        delay(1);
    }
    if (tud_cdc_n_write_available(0) > 0) {
        tud_cdc_n_write(0, "\n", 1);
        tud_cdc_n_write_flush(0);
    }
}

static void cli_write_line(const String& line, CliPort port = CLI_PORT_UART, bool both = true) {
    if (both || port == CLI_PORT_UART) {
        write_chunked(Serial, line);
    }
#if !ARDUINO_USB_CDC_ON_BOOT
    if ((!both && port == CLI_PORT_USB) || (both && USBSerial)) {
        write_usb_cdc_raw(line);
    }
#endif
}

static void handle_api_frame(const String& payload, CliPort port) {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, payload);
    if (err) {
        cli_write_line("@API {\"id\":0,\"status\":400,\"body\":{\"error\":\"invalid_api_frame\"}}", port, false);
        return;
    }

    int64_t id = doc["id"] | 0;
    String method = doc["method"] | "GET";
    String path   = doc["path"]   | "";
    String body   = "";
    if (doc["body"].is<const char*>()) {
        body = doc["body"].as<String>();
    } else if (!doc["body"].isNull()) {
        serializeJson(doc["body"], body);
    }

    if (!path.startsWith("/api/")) {
        cli_write_line(String("@API {\"id\":") + String((long)id) + ",\"status\":404,\"body\":{\"error\":\"not_found\"}}", port, false);
        return;
    }

    ApiResponse resp = api_dispatch(method, path, body);

    String frame;
    frame.reserve(resp.body.length() + 96);
    frame += "@API {\"id\":";
    frame += String((long)id);
    frame += ",\"status\":";
    frame += String(resp.status);
    if (resp.filename.length() > 0) {
        frame += ",\"filename\":\"";
        frame += resp.filename;
        frame += "\"";
    }
    frame += ",\"body\":";
    String trimmed = resp.body;
    trimmed.trim();
    if (trimmed.length() > 0 && (trimmed[0] == '{' || trimmed[0] == '[')) {
        frame += trimmed;
    } else {
        JsonDocument bodyDoc;
        bodyDoc.set(resp.body);
        String quoted;
        serializeJson(bodyDoc, quoted);
        frame += quoted;
    }
    frame += "}";

    cli_write_line(frame, port, false);

    if (resp.reboot_after) {
#if !ARDUINO_USB_CDC_ON_BOOT
        if (port == CLI_PORT_USB && USBSerial) USBSerial.flush();
#endif
        Serial.flush();
        delay(350);
        ESP.restart();
    }
}

static void cli_feed_char(char c, String& buf, CliPort port) {
    if (c == '\r' || c == '\n') {
        if (buf.length() > 0) {
            handle_command(buf, port);
            buf = "";
        }
    } else {
        size_t max_len = buf.startsWith("@API ") ? 32768 : 256;
        if (buf.length() < max_len) {
            buf += c;
        } else {
            buf = "";
            if (max_len > 256) {
                cli_write_line("@API {\"id\":0,\"status\":413,\"body\":{\"error\":\"payload_too_large\"}}", port, false);
            }
        }
    }
}

static void handle_wifi_command(const String& arg) {
    String a = arg;
    a.trim();
    String low = a;
    low.toLowerCase();

    if (low.startsWith("policy")) {
        String p = a.substring(6);
        p.trim();
        if (p.length() == 0) {
            JsonDocument doc;
            doc["policy"] = (int)wifi_manager_get_policy();
            doc["policy_str"] = wifi_manager_policy_str(wifi_manager_get_policy());
            doc["timeout_min"] = wifi_manager_get_timeout_min();
            doc["radio_state"] = (int)wifi_manager_get_radio_state();
            doc["radio_state_str"] = wifi_manager_state_str(wifi_manager_get_radio_state());
            String out;
            serializeJson(doc, out);
            cli_write_line(out);
            return;
        }
        wifi_policy_t pol;
        if (p.equalsIgnoreCase("always_on"))      pol = WIFI_POLICY_ALWAYS_ON;
        else if (p.equalsIgnoreCase("on_demand")) pol = WIFI_POLICY_ON_DEMAND;
        else if (p.equalsIgnoreCase("disabled"))  pol = WIFI_POLICY_DISABLED;
        else {
            cli_write_line("{\"error\":\"invalid_policy\",\"hint\":\"always_on|on_demand|disabled\"}");
            return;
        }

        bool changed = (wifi_manager_get_policy() != pol);
        wifi_manager_set_policy(pol);
        JsonDocument doc;
        doc["status"] = "ok";
        doc["policy_str"] = wifi_manager_policy_str(wifi_manager_get_policy());
        doc["rebooting"] = true;
        String out;
        serializeJson(doc, out);
        cli_write_line(out);
        if (changed) {
            cli_write_line(pol == WIFI_POLICY_DISABLED
                ? "Wi-Fi 将在重启后彻底关闭（USB CDC/UART 可用 'wifi on' 或 'wifi policy on_demand' 恢复）"
                : "Wi-Fi 策略将在重启后生效...");
        }
        return;
    }

    if (low.startsWith("timeout")) {
        String t = a.substring(7);
        t.trim();
        if (t.length() == 0) {
            uint32_t tm = wifi_manager_get_timeout_min();
            cli_write_line(tm == 0
                ? "{\"timeout_min\":0,\"never\":true}"
                : "{\"timeout_min\":" + String(tm) + ",\"never\":false}");
            return;
        }
        uint32_t minutes = 0;
        bool digits_only = true;
        for (size_t i = 0; i < t.length(); i++) {
            if (!isdigit((unsigned char)t[i])) { digits_only = false; break; }
        }
        if (t.equalsIgnoreCase("never")) {
            minutes = 0;
        } else if (digits_only) {
            minutes = t.toInt();
        } else {
            cli_write_line("{\"error\":\"invalid_timeout\",\"hint\":\"1|5|10|30|never\"}");
            return;
        }
        if (wifi_manager_set_timeout_min(minutes)) {
            cli_write_line("{\"status\":\"ok\",\"timeout_min\":" + String(wifi_manager_get_timeout_min()) + "}");
            cli_write_line(minutes == 0
                ? "Wi-Fi 空闲自动关闭超时已设为 永不过期"
                : "Wi-Fi 空闲自动关闭超时已设为 " + String(minutes) + " 分钟");
        } else {
            cli_write_line("{\"error\":\"invalid_timeout\",\"hint\":\"1|5|10|30|never\"}");
        }
        return;
    }

    bool want_on = arg.equalsIgnoreCase("on");
    bool want_off = arg.equalsIgnoreCase("off");
    if (want_on || want_off) {
        if (wifi_manager_get_enabled() == want_on) {
            cli_write_line(want_on
                ? "{\"status\":\"nochange\",\"wifi_enabled\":true}"
                : "{\"status\":\"nochange\",\"wifi_enabled\":false}");
            return;
        }
        wifi_manager_set_enabled(want_on);
        cli_write_line(want_on
            ? "{\"status\":\"ok\",\"wifi_enabled\":true,\"rebooting\":true}"
            : "{\"status\":\"ok\",\"wifi_enabled\":false,\"rebooting\":true}");
        cli_write_line(want_on
            ? "Wi-Fi 将在重启后开启（AP 热点 RemoteMapper-AP 恢复）..."
            : "Wi-Fi 将在重启后关闭（后台改用 USB CDC/UART 的 'wifi on' 恢复）...");
        delay(300);
        ESP.restart();
    } else {
        JsonDocument doc;
        doc["wifi_enabled"] = wifi_manager_get_enabled();
        doc["wifi_policy"] = (int)wifi_manager_get_policy();
        doc["wifi_policy_str"] = wifi_manager_policy_str(wifi_manager_get_policy());
        doc["wifi_timeout_min"] = wifi_manager_get_timeout_min();
        doc["wifi_radio_state"] = (int)wifi_manager_get_radio_state();
        doc["ap_running"] = wifi_manager_is_ap_running();
        doc["ap_ip"] = wifi_manager_get_ap_ip();
        doc["sta_connected"] = wifi_manager_is_sta_connected();
        doc["sta_ip"] = wifi_manager_get_sta_ip();
        String out;
        serializeJson(doc, out);
        cli_write_line(out);
    }
}

static void handle_log_command(const String& arg) {
    if (arg.equalsIgnoreCase("on")) {
        app_log_set_cdc_enabled(true);
        cli_write_line("{\"status\":\"ok\",\"cdc_log_enabled\":true}");
        cli_write_line("CDC 日志镜像已开启（注意：语音会话期间日志较密集）");
    } else if (arg.equalsIgnoreCase("off")) {
        app_log_set_cdc_enabled(false);
        cli_write_line("{\"status\":\"ok\",\"cdc_log_enabled\":false}");
        cli_write_line("CDC 日志镜像已关闭（UART 日志不受影响）");
    } else {
        JsonDocument doc;
        doc["cdc_log_enabled"] = app_log_get_cdc_enabled();
        String out;
        serializeJson(doc, out);
        cli_write_line(out);
    }
}

static void handle_command(const String& line, CliPort port) {
    if (line.startsWith("@API ")) {
        handle_api_frame(line.substring(5), port);
        return;
    }

    String cmd = line;
    cmd.trim();
    if (cmd.length() == 0) return;

    // Split into "head [tail]" so wifi on/off/status can share one dispatcher
    int sp = cmd.indexOf(' ');
    String head = (sp < 0) ? cmd : cmd.substring(0, sp);
    String tail = (sp < 0) ? String("") : cmd.substring(sp + 1);
    tail.trim();

    if (head.equalsIgnoreCase("wifi")) {
        handle_wifi_command(tail);
        return;
    }

    if (head.equalsIgnoreCase("log")) {
        handle_log_command(tail);
        return;
    }

    if (cmd.equalsIgnoreCase("status") || cmd.equalsIgnoreCase("info")) {
        JsonDocument doc;
        doc["firmware"] = FIRMWARE_NAME;
        doc["version"] = FIRMWARE_VERSION;
        doc["target"] = HARDWARE_TARGET;
        doc["uptime_sec"] = millis() / 1000;
        doc["ble_state"] = (int)ble_remote_get_state();
        doc["frames_decoded"] = g_audio_pipeline.total_frames_decoded;
        doc["samples_pushed"] = g_audio_pipeline.total_samples_pushed;
        doc["free_heap"] = ESP.getFreeHeap();
        doc["free_psram"] = ESP.getFreePsram();
        doc["wifi_enabled"] = wifi_manager_get_enabled();

        String out;
        serializeJson(doc, out);
        cli_write_line(out);
    }
    else if (cmd.equalsIgnoreCase("reconnect")) {
        cli_write_line("{\"status\":\"reconnecting\"}");
        ble_remote_trigger_reconnect();
    }
    else if (cmd.equalsIgnoreCase("reset_keys")) {
        key_engine_load_defaults(&g_key_engine);
        cli_write_line("{\"status\":\"keymap_reset_to_defaults\"}");
    }
    else if (cmd.equalsIgnoreCase("help")) {
        cli_write_line("Commands:");
        cli_write_line("  status        - Display system info & runtime statistics (JSON)");
        cli_write_line("  reconnect     - Trigger BLE remote re-scan");
        cli_write_line("  reset_keys    - Reset key bindings to factory defaults");
        cli_write_line("  wifi on|off   - Enable/disable the whole Wi-Fi radio (persisted, reboots)");
        cli_write_line("  wifi policy [always_on|on_demand|disabled] - Get/set Wi-Fi power policy");
        cli_write_line("  wifi timeout [1|5|10|30|never] - Get/set ON_DEMAND idle timeout (min)");
        cli_write_line("  wifi status   - Show Wi-Fi radio & connection status (JSON)");
        cli_write_line("  log on|off    - Mirror full logs to USB CDC (default: off)");
        cli_write_line("  log status    - Show CDC log mirror state (JSON)");
        cli_write_line("  help          - Show available commands");
    }
    else {
        cli_write_line("{\"error\":\"unknown_command\",\"hint\":\"type help\"}");
    }
}

extern "C" {

void cli_manager_init(void) {
    s_uart_buffer.reserve(256);
    s_usb_buffer.reserve(1024);
}

void cli_manager_task(void) {
    while (Serial.available() > 0) {
        char c = (char)Serial.read();
        cli_feed_char(c, s_uart_buffer, CLI_PORT_UART);
    }
#if !ARDUINO_USB_CDC_ON_BOOT
    while (USBSerial.available() > 0) {
        char c = (char)USBSerial.read();
        cli_feed_char(c, s_usb_buffer, CLI_PORT_USB);
    }
#endif
}

} // extern "C"
