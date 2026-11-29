#pragma once
#include <Arduino.h>

struct ApiResponse {
    int    status       = 200;
    String content_type = "application/json";
    String body         = "{}";
    bool   reboot_after = false;
    String filename; // Optional Content-Disposition attachment filename
};

/**
 * Transport-agnostic REST API dispatcher shared between HTTP WebServer and USB CDC @API bridge.
 * @param method  HTTP method ("GET" or "POST")
 * @param uri     Request path with optional query string (e.g. "/api/config/export?mode=full")
 * @param body    Raw request body (JSON string for POST)
 */
ApiResponse api_dispatch(const String& method, const String& uri, const String& body);
