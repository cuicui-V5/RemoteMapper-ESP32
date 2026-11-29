#include "web_server.h"
#include "web_ui.h"
#include "api_router.h"
#include "log/app_log.h"
#include "ota/ota_manager.h"
#include <WebServer.h>

#ifndef REMOTEMAPPER_OTA
#define REMOTEMAPPER_OTA 0
#endif

static WebServer s_server(80);

static void handle_root() {
    s_server.sendHeader("Connection", "close");
    s_server.send(200, "text/html; charset=utf-8", INDEX_HTML);
}

static void send_api_response(const ApiResponse& r) {
    if (r.filename.length() > 0) {
        s_server.sendHeader("Content-Disposition", String("attachment; filename=") + r.filename);
    }
    if (r.reboot_after) {
        s_server.sendHeader("Connection", "close");
    }
    s_server.send(r.status, r.content_type, r.body);
    if (r.reboot_after) {
        delay(400);
        ESP.restart();
    }
}

static void handle_api_dispatch(const char* method) {
    String uri = s_server.uri();
    String query = "";
    if (s_server.hasArg("mode")) {
        query += (query.length() ? "&" : "") + String("mode=") + s_server.arg("mode");
    }
    if (s_server.hasArg("mac")) {
        query += (query.length() ? "&" : "") + String("mac=") + s_server.arg("mac");
    }
    if (s_server.hasArg("port")) {
        query += (query.length() ? "&" : "") + String("port=") + s_server.arg("port");
    }
    if (query.length() > 0) {
        uri += "?" + query;
    }

    String body = "";
    if (s_server.hasArg("plain")) {
        body = s_server.arg("plain");
    } else if (s_server.hasArg("body")) {
        body = s_server.arg("body");
    }

    send_api_response(api_dispatch(method, uri, body));
}

static void handle_api_get()  { handle_api_dispatch("GET"); }
static void handle_api_post() { handle_api_dispatch("POST"); }

#if REMOTEMAPPER_OTA
static void handle_ota_upload() {
    HTTPUpload& upload = s_server.upload();
    switch (upload.status) {
        case UPLOAD_FILE_START:
            app_log("OTA", "Upload start: %s (%u bytes)", upload.filename.c_str(), upload.totalSize);
            if (!ota_manager_begin(upload.totalSize)) {
                app_log("OTA", "Upload rejected: %s", ota_manager_error_str());
            }
            break;
        case UPLOAD_FILE_WRITE:
            if (ota_manager_write(upload.buf, upload.currentSize) != upload.currentSize) {
                app_log("OTA", "Write error at +%u bytes: %s",
                        (unsigned int)ota_manager_get_status()->received,
                        ota_manager_error_str());
            }
            break;
        case UPLOAD_FILE_END:
            app_log("OTA", "Upload complete, verifying image...");
            ota_manager_end();
            break;
        case UPLOAD_FILE_ABORTED:
            app_log("OTA", "Upload aborted by client");
            ota_manager_abort();
            break;
        default:
            break;
    }
}

static void handle_ota_done() {
    const ota_status_t* st = ota_manager_get_status();
    if (st->last_success) {
        s_server.sendHeader("Connection", "close");
        s_server.send(200, "application/json", "{\"success\":true,\"message\":\"固件升级成功，设备重启中，请稍候约 20~40 秒...\"}");
        delay(300);
        ESP.restart();
    } else {
        s_server.sendHeader("Connection", "close");
        s_server.send(500, "application/json",
                      String("{\"success\":false,\"message\":\"固件升级失败: ") + ota_manager_error_str() + "\"}");
    }
}
#endif

static void handle_captive_portal() {
    String host = s_server.hostHeader();
    if (host != "192.168.4.1" && host != "remotemapper.local") {
        s_server.sendHeader("Location", "http://192.168.4.1/", true);
        s_server.send(302, "text/plain", "");
        return;
    }
    handle_root();
}

void web_server_init(void) {
    s_server.on("/", HTTP_GET, handle_root);

    const char* get_routes[] = {
        "/api/status", "/api/logs", "/api/wifi/scan", "/api/keymap",
        "/api/keymap/telemetry", "/api/ble/scan", "/api/ble/info",
        "/api/nvs", "/api/power", "/api/ha", "/api/led",
        "/api/ota/status", "/api/config/export"
    };
    for (const char* r : get_routes) {
        s_server.on(r, HTTP_GET, handle_api_get);
    }

    const char* post_routes[] = {
        "/api/logs/clear", "/api/wifi/config", "/api/wifi/ap",
        "/api/keymap/save", "/api/keymap/reset", "/api/wol/test",
        "/api/ha", "/api/led", "/api/ble/connect", "/api/ble/unpair",
        "/api/ble/reconnect", "/api/nvs/save", "/api/nvs/reset",
        "/api/power", "/api/system/restart", "/api/config/import"
    };
    for (const char* r : post_routes) {
        s_server.on(r, HTTP_POST, handle_api_post);
    }

#if REMOTEMAPPER_OTA
    s_server.on("/api/ota/upload", HTTP_POST, handle_ota_done, handle_ota_upload);
#else
    s_server.on("/api/ota/upload", HTTP_POST, []() {
        s_server.send(501, "application/json", "{\"supported\":false,\"message\":\"当前型号固件未启用在线升级\"}");
    });
#endif

    // Captive Portal probe redirects
    s_server.on("/generate_204", HTTP_GET, handle_captive_portal);
    s_server.on("/hotspot-detect.html", HTTP_GET, handle_captive_portal);
    s_server.on("/canonical.html", HTTP_GET, handle_captive_portal);
    s_server.on("/connecttest.txt", HTTP_GET, handle_captive_portal);
    s_server.onNotFound(handle_captive_portal);

    s_server.begin();
    app_log("WEB", "HTTP Web Server started on port 80");
}

void web_server_task(void) {
    s_server.handleClient();
}
