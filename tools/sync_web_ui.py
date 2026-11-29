#!/usr/bin/env python3
"""
Generate web-flasher/config.html from src/web/web_ui.h (Single Source of Truth)
by injecting the Web Serial @API JSON-RPC transport shim and USB connection bar.

Usage:
    python tools/sync_web_ui.py          # Generate/update web-flasher/config.html
    python tools/sync_web_ui.py --check  # Exit 1 if web-flasher/config.html is out of date
"""
import argparse
import os
import re
import sys

ROOT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WEB_UI_H = os.path.join(ROOT_DIR, "src", "web", "web_ui.h")
OUT_HTML = os.path.join(ROOT_DIR, "web-flasher", "config.html")

USB_BAR_CSS = """
        /* USB Wired Config Top Bar */
        .usb-bar {
            background: linear-gradient(135deg, rgba(6, 182, 212, 0.14), rgba(59, 130, 246, 0.12));
            border: 1px solid rgba(6, 182, 212, 0.45);
            border-radius: 14px;
            padding: 14px 18px;
            margin-bottom: 18px;
            display: flex;
            flex-wrap: wrap;
            align-items: center;
            justify-content: space-between;
            gap: 12px;
        }
        .usb-bar.connected {
            background: linear-gradient(135deg, rgba(16, 185, 129, 0.14), rgba(6, 182, 212, 0.1));
            border-color: rgba(16, 185, 129, 0.5);
        }
        .usb-bar-left { display: flex; flex-direction: column; gap: 4px; }
        .usb-bar-title { font-size: 15px; font-weight: 700; color: #f8fafc; display: flex; align-items: center; gap: 8px; }
        .usb-bar-desc { font-size: 12px; color: #94a3b8; }
        .usb-bar-actions { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; }
        .usb-btn {
            border: none;
            border-radius: 10px;
            padding: 9px 16px;
            font-size: 13px;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.2s;
            text-decoration: none;
            display: inline-flex;
            align-items: center;
            gap: 6px;
        }
        .usb-btn-primary { background: linear-gradient(135deg, #06b6d4, #3b82f6); color: #fff; box-shadow: 0 4px 12px rgba(6, 182, 212, 0.3); }
        .usb-btn-primary:hover { filter: brightness(1.1); transform: translateY(-1px); }
        .usb-btn-danger { background: rgba(239, 68, 68, 0.18); color: #fca5a5; border: 1px solid rgba(239, 68, 68, 0.4); }
        .usb-btn-danger:hover { background: rgba(239, 68, 68, 0.3); color: #fff; }
        .usb-btn-ghost { background: rgba(15, 23, 42, 0.7); color: #cbd5e1; border: 1px solid #334155; }
        .usb-btn-ghost:hover { border-color: #06b6d4; color: #fff; }
        .usb-status-pill {
            font-size: 12px;
            font-weight: 600;
            padding: 4px 10px;
            border-radius: 9999px;
            background: rgba(245, 158, 11, 0.16);
            color: #fbbf24;
            border: 1px solid rgba(245, 158, 11, 0.35);
        }
        .usb-status-pill.ok {
            background: rgba(16, 185, 129, 0.18);
            color: #34d399;
            border-color: rgba(16, 185, 129, 0.4);
        }
"""

USB_BAR_HTML = """
        <div id="usb-connect-bar" class="usb-bar">
            <div class="usb-bar-left">
                <div class="usb-bar-title">
                    <span>🔌 USB 有线直连配置模式</span>
                    <span id="usb-conn-pill" class="usb-status-pill">未连接设备</span>
                </div>
                <div id="usb-bar-desc" class="usb-bar-desc">
                    无需 Wi-Fi、无需浏览器局域网发现、<strong>无需按 BOOT/RST 按键</strong>：直接用 USB 数据线连接开发板与电脑，点击右侧按钮即可开始配置。
                </div>
            </div>
            <div class="usb-bar-actions">
                <button id="usb-btn-connect" class="usb-btn usb-btn-primary" onclick="window.__rmUsbConnect()">🔌 连接 USB 设备</button>
                <button id="usb-btn-disconnect" class="usb-btn usb-btn-danger" style="display:none;" onclick="window.__rmUsbDisconnect()">断开 USB</button>
                <a href="flash.html" class="usb-btn usb-btn-ghost">⚡ 网页刷机</a>
                <a href="index.html" class="usb-btn usb-btn-ghost">🏠 官网首页</a>
            </div>
        </div>
"""

USB_SHIM_SCRIPT = r"""
    <script>
    (function() {
        const origFetch = window.fetch.bind(window);
        const origSetInterval = window.setInterval.bind(window);

        let port = null;
        let reader = null;
        let writer = null;
        let readLoopPromise = null;
        let readLoopRunning = false;
        let connected = false;
        let nextReqId = 1;
        let queue = Promise.resolve();
        const pending = new Map();

        function updateUsbUi(isConn, text, errText) {
            const bar = document.getElementById('usb-connect-bar');
            const pill = document.getElementById('usb-conn-pill');
            const btnConn = document.getElementById('usb-btn-connect');
            const btnDisc = document.getElementById('usb-btn-disconnect');
            const desc = document.getElementById('usb-bar-desc');
            const topStatus = document.getElementById('top-status');
            if (!bar) return;

            if (isConn) {
                bar.classList.add('connected');
                pill.classList.add('ok');
                pill.textContent = text || 'USB 已连接';
                btnConn.style.display = 'none';
                btnDisc.style.display = 'inline-flex';
                if (desc) desc.innerHTML = '已通过 USB CDC 建立高速有线通道（即使 Wi-Fi 关闭也可完整配置、导出备份或设置家庭 Wi-Fi）。';
            } else {
                bar.classList.remove('connected');
                pill.classList.remove('ok');
                pill.textContent = text || '未连接设备';
                btnConn.style.display = 'inline-flex';
                btnDisc.style.display = 'none';
                if (topStatus) topStatus.textContent = errText || '请先点击上方「连接 USB 设备」...';
            }
        }

        async function readLoop(readable) {
            const textDecoder = new TextDecoder('utf-8');
            reader = readable.getReader();
            let buf = '';
            readLoopRunning = true;
            try {
                while (readLoopRunning) {
                    const { value, done } = await reader.read();
                    if (done) break;
                    if (!value || value.length === 0) continue;
                    console.debug('[USB-API] RX chunk bytes:', value.length);
                    buf += textDecoder.decode(value, { stream: true });
                    let idx;
                    while ((idx = buf.indexOf('\n')) >= 0) {
                        const line = buf.slice(0, idx).replace(/\r$/, '');
                        buf = buf.slice(idx + 1);
                        if (line.startsWith('@API ')) {
                            console.debug('[USB-API] RX @API:', line.slice(0, 120));
                            try {
                                const msg = JSON.parse(line.slice(5));
                                const entry = pending.get(msg.id);
                                if (entry) {
                                    pending.delete(msg.id);
                                    clearTimeout(entry.timer);
                                    entry.resolve(msg);
                                }
                            } catch (e) {
                                console.warn('[USB-API] Parse error:', e, line);
                            }
                        } else if (line.length > 0) {
                            console.debug('[USB-LOG]', line);
                        }
                    }
                }
            } catch (e) {
                console.warn('[USB-API] Read loop ended:', e);
            } finally {
                readLoopRunning = false;
                try { if (reader) reader.releaseLock(); } catch (_) {}
                reader = null;
                if (connected) {
                    handleUnexpectedDisconnect('USB 连接已断开（设备可能正在重启）');
                }
            }
        }

        function handleUnexpectedDisconnect(reason) {
            connected = false;
            for (const [id, entry] of pending.entries()) {
                clearTimeout(entry.timer);
                entry.reject(new Error(reason || 'USB disconnected'));
            }
            pending.clear();
            reader = null;
            writer = null;
            port = null;
            updateUsbUi(false, '已断开连接', reason);
        }

        function sendSerialApi(method, path, bodyStr) {
            if (!connected || !writer) {
                return Promise.reject(new Error('USB device not connected'));
            }
            const timeoutMs = (path.includes('/scan') || path.includes('/ble/connect') || path.includes('/ha')) ? 15000 : 4500;
            const run = () => new Promise(async (resolve, reject) => {
                if (!connected || !writer) {
                    reject(new Error('USB device not connected'));
                    return;
                }
                const id = nextReqId++;
                const payload = '@API ' + JSON.stringify({ id, method, path, body: bodyStr || '' }) + '\n';
                const timer = setTimeout(() => {
                    if (pending.has(id)) {
                        pending.delete(id);
                        reject(new Error('USB API timeout: ' + path));
                    }
                }, timeoutMs);
                pending.set(id, { resolve, reject, timer });
                try {
                    const enc = new TextEncoder();
                    console.debug('[USB-API] TX:', payload.trim());
                    await writer.write(enc.encode(payload));
                    console.debug('[USB-API] TX done:', id);
                } catch (e) {
                    clearTimeout(timer);
                    pending.delete(id);
                    reject(e);
                }
            });
            queue = queue.then(run, run);
            return queue;
        }

        window.__rmUsbConnect = async function() {
            if (!('serial' in navigator)) {
                alert('当前浏览器不支持 Web Serial！请使用桌面版 Chrome、Edge、Brave 或 Opera 浏览器。');
                return;
            }
            try {
                port = await navigator.serial.requestPort({
                    filters: [{ usbVendorId: 0x303A }]
                }).catch(async (err) => {
                    if (err && err.name === 'NotFoundError') throw err;
                    return await navigator.serial.requestPort();
                });

                await port.open({ baudRate: 115200, bufferSize: 16384 });
                console.log('[USB-API] Port opened:', port.getInfo ? port.getInfo() : {});
                try {
                    // Assert DTR before RTS so ESP32-S3 USBCDC doesn't enter auto-reboot state machine (CDC_LINE_1/2)
                    await port.setSignals({ dataTerminalReady: true, requestToSend: false });
                    await new Promise(r => setTimeout(r, 50));
                    await port.setSignals({ dataTerminalReady: true, requestToSend: true });
                    await new Promise(r => setTimeout(r, 50));
                    if (port.getSignals) {
                        console.log('[USB-API] Signals:', await port.getSignals());
                    }
                } catch (sigErr) {
                    console.warn('[USB-API] setSignals warning:', sigErr);
                }
                writer = port.writable.getWriter();
                connected = true;
                readLoopPromise = readLoop(port.readable);

                updateUsbUi(true, '正在握手验证...');
                console.log('[USB-API] Sending /api/status handshake...');
                const res = await sendSerialApi('GET', '/api/status', '');
                if (!res || res.status !== 200) {
                    throw new Error('设备未响应 @API 协议，请确认已刷入支持 USB 有线配置的最新固件');
                }
                const info = port.getInfo ? port.getInfo() : {};
                const vidPid = info.usbVendorId ? `0x${info.usbVendorId.toString(16).toUpperCase()}` : 'USB CDC';
                updateUsbUi(true, `已连接 (${vidPid})`);

                if (typeof loadKeymap === 'function') loadKeymap();
                if (typeof fetchStatus === 'function') fetchStatus();
                if (typeof refreshOtaStatus === 'function') refreshOtaStatus();
                if (typeof loadLedBrightness === 'function') loadLedBrightness();
                if (typeof showToast === 'function') showToast('USB 有线配置通道已就绪');
            } catch (err) {
                console.error('[USB-API] Connect failed:', err);
                if (err && err.name === 'NotFoundError') return;
                const rawMsg = (err && err.message) ? err.message : '连接失败';
                const msg = rawMsg.includes('Failed to open serial port')
                    ? '串口打开失败：请关闭占用该串口的其他程序（如串口监视器或刷机页）后重试。'
                    : rawMsg.includes('timeout')
                    ? 'USB 握手超时：请确认①开发板已刷入支持 USB 有线配置的最新固件（请先前往「网页刷机」升级）；②数据线插在开发板的【USB】口（非 COM/UART 口）。'
                    : rawMsg;
                alert(msg);
                await window.__rmUsbDisconnect();
            }
        };

        window.__rmUsbDisconnect = async function() {
            connected = false;
            readLoopRunning = false;
            try { if (reader) await reader.cancel(); } catch (_) {}
            try { if (readLoopPromise) await readLoopPromise; } catch (_) {}
            readLoopPromise = null;
            try { if (writer) { writer.releaseLock(); } } catch (_) {}
            try { if (port) await port.close(); } catch (e) { console.warn('[USB-API] port.close:', e); }
            reader = null;
            writer = null;
            port = null;
            for (const [, entry] of pending.entries()) {
                clearTimeout(entry.timer);
                entry.reject(new Error('Disconnected'));
            }
            pending.clear();
            updateUsbUi(false, '未连接设备');
        };

        window.setInterval = function(fn, ms, ...args) {
            if (typeof fn === 'function') {
                const name = fn.name || '';
                if (name === 'fetchKeyTelemetry' || name === 'fetchStatus' || name === 'refreshLogs') {
                    const effectiveMs = (name === 'fetchKeyTelemetry' && ms < 160) ? 160 : ms;
                    let busy = false;
                    return origSetInterval(async () => {
                        if (!connected || busy) return;
                        busy = true;
                        try { await fn(...args); } catch (_) {}
                        finally { busy = false; }
                    }, effectiveMs);
                }
            }
            return origSetInterval(fn, ms, ...args);
        };

        window.fetch = async function(input, init) {
            const url = (typeof input === 'string') ? input : (input && input.url ? input.url : '');
            if (url.startsWith('/api/')) {
                if (url.startsWith('/api/ota/upload')) {
                    return new Response(JSON.stringify({
                        success: false,
                        message: 'USB 有线模式下请点击顶部「⚡ 网页刷机」前往 flash.html 进行线刷'
                    }), { status: 400, headers: { 'Content-Type': 'application/json' } });
                }
                if (!connected) {
                    return new Response(JSON.stringify({ error: 'usb_not_connected' }), {
                        status: 503,
                        headers: { 'Content-Type': 'application/json' }
                    });
                }
                const method = (init && init.method) ? init.method.toUpperCase() : 'GET';
                let bodyStr = '';
                if (init && typeof init.body === 'string') {
                    bodyStr = init.body;
                } else if (init && init.body != null) {
                    bodyStr = String(init.body);
                }
                const rpc = await sendSerialApi(method, url, bodyStr);
                const bodyText = (typeof rpc.body === 'string') ? rpc.body : JSON.stringify(rpc.body);
                const headers = { 'Content-Type': 'application/json' };
                if (rpc.filename) {
                    headers['Content-Disposition'] = 'attachment; filename=' + rpc.filename;
                }
                return new Response(bodyText, { status: rpc.status || 200, headers });
            }
            return origFetch(input, init);
        };

        window.addEventListener('DOMContentLoaded', () => {
            if (!('serial' in navigator)) {
                updateUsbUi(false, '浏览器不支持 Web Serial', '请使用桌面版 Chrome / Edge / Brave / Opera 浏览器打开本页面');
            } else {
                updateUsbUi(false, '未连接设备');
            }
        });
    })();
    </script>
"""


def build_config_html() -> str:
    with open(WEB_UI_H, "r", encoding="utf-8") as f:
        content = f.read()

    m = re.search(r'R"rawliteral\((.*?)\)rawliteral"', content, re.DOTALL)
    if not m:
        raise RuntimeError("Could not locate INDEX_HTML rawliteral in src/web/web_ui.h")
    html = m.group(1).lstrip("\r\n").rstrip("\r\n")

    # 1. Inject USB bar CSS before </style>
    if "</style>" not in html:
        raise RuntimeError("Missing </style> in web_ui.h")
    html = html.replace("</style>", USB_BAR_CSS + "\n    </style>", 1)

    # 2. Inject USB connection bar right inside <div class="container">
    container_marker = '<div class="container">'
    if container_marker not in html:
        raise RuntimeError("Missing <div class=\"container\"> in web_ui.h")
    html = html.replace(container_marker, container_marker + "\n" + USB_BAR_HTML, 1)

    # 3. Update <title>
    html = html.replace(
        "<title>RemoteMapper - 小米蓝牙遥控器硬件桥接器</title>",
        "<title>RemoteMapper - USB 有线直连配置控制台</title>",
        1,
    )

    # 4. Inject USB fetch/serial shim right before the main inline <script>
    script_marker = "    <script>"
    if script_marker not in html:
        raise RuntimeError("Missing main <script> tag in web_ui.h")
    html = html.replace(script_marker, USB_SHIM_SCRIPT + "\n" + script_marker, 1)

    banner = "<!-- AUTO-GENERATED by tools/sync_web_ui.py from src/web/web_ui.h. DO NOT EDIT DIRECTLY. -->\n"
    return banner + html.replace("\r\n", "\n") + "\n"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true", help="Verify web-flasher/config.html is up to date")
    args = parser.parse_args()

    generated = build_config_html()
    if args.check:
        if not os.path.exists(OUT_HTML):
            print(f"[ERROR] {OUT_HTML} does not exist. Run python tools/sync_web_ui.py")
            sys.exit(1)
        with open(OUT_HTML, "r", encoding="utf-8") as f:
            current = f.read().replace("\r\n", "\n")
        if current != generated:
            print(f"[ERROR] {OUT_HTML} is out of sync with src/web/web_ui.h. Run python tools/sync_web_ui.py")
            sys.exit(1)
        print("[OK] web-flasher/config.html is in sync with src/web/web_ui.h")
        return

    with open(OUT_HTML, "w", encoding="utf-8", newline="\n") as f:
        f.write(generated)
    print(f"[OK] Generated {OUT_HTML} ({len(generated)} bytes)")


if __name__ == "__main__":
    main()
