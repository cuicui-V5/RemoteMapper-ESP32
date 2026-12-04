#pragma once
#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>RemoteMapper - 小米蓝牙遥控器硬件桥接器</title>
    <style>
        :root {
            --bg-primary: #0b0f17;
            --bg-card: #151d2a;
            --bg-hover: #1e293b;
            --accent-cyan: #06b6d4;
            --accent-blue: #3b82f6;
            --accent-green: #10b981;
            --accent-orange: #f59e0b;
            --accent-red: #ef4444;
            --text-main: #f8fafc;
            --text-muted: #94a3b8;
            --border-color: #243247;
            --radius-card: 16px;
        }

        * { box-sizing: border-box; margin: 0; padding: 0; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; }
        body { background-color: var(--bg-primary); color: var(--text-main); line-height: 1.5; padding-bottom: 60px; }
        .container { max-width: 1200px; margin: 0 auto; padding: 20px; }

        header { display: flex; justify-content: space-between; align-items: center; padding: 16px 0; border-bottom: 1px solid var(--border-color); margin-bottom: 24px; }
        .logo { font-size: 24px; font-weight: 700; background: linear-gradient(135deg, var(--accent-cyan), var(--accent-blue)); -webkit-background-clip: text; -webkit-text-fill-color: transparent; }
        .badge { background: rgba(6, 182, 212, 0.15); color: var(--accent-cyan); padding: 4px 10px; border-radius: 9999px; font-size: 12px; font-weight: 600; border: 1px solid rgba(6, 182, 212, 0.3); }

        .tabs { display: flex; gap: 8px; margin-bottom: 20px; overflow-x: auto; padding-bottom: 4px; }
        .tab-btn { background: var(--bg-card); border: 1px solid var(--border-color); color: var(--text-muted); padding: 10px 18px; border-radius: 10px; cursor: pointer; font-size: 14px; font-weight: 600; transition: all 0.2s; white-space: nowrap; }
        .tab-btn:hover { background: var(--bg-hover); color: var(--text-main); }
        .tab-btn.active { background: linear-gradient(135deg, var(--accent-blue), var(--accent-cyan)); color: #fff; border-color: transparent; box-shadow: 0 4px 12px rgba(6, 182, 212, 0.3); }
        .tab-content { display: none; }
        .tab-content.active { display: block; }

        .card { background: var(--bg-card); border: 1px solid var(--border-color); border-radius: var(--radius-card); padding: 20px; margin-bottom: 20px; }
        .card-header { display: flex; justify-content: space-between; align-items: center; margin-bottom: 16px; font-size: 16px; font-weight: 600; }
        .grid-2 { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; }
        .grid-4 { display: grid; grid-template-columns: repeat(auto-fit, minmax(220px, 1fr)); gap: 16px; margin-bottom: 20px; }
        @media (max-width: 768px) {
            .grid-2 { grid-template-columns: 1fr; }
            .container { padding: 12px; }
            header { padding: 10px 0; margin-bottom: 16px; gap: 10px; flex-wrap: wrap; }
            .logo { font-size: 20px; }
            .card { padding: 14px; margin-bottom: 14px; border-radius: 12px; }
            .card-header { flex-wrap: wrap; gap: 8px; }
            .remote-tester-container { gap: 20px; }
            .event-box { min-width: 0; width: 100%; padding: 14px; }
            .log-terminal { height: 360px; font-size: 11px; }
            .layer-nav-container { grid-template-columns: repeat(2, 1fr); gap: 8px; }
            .modal-overlay { padding: 10px; }
            .modal { padding: 16px; max-height: 90vh; max-height: 90dvh; }
            #mode-selector-grid { grid-template-columns: repeat(2, 1fr) !important; }
            .key-recorder-box { padding: 14px 12px; margin-bottom: 12px; }
            .modal-actions { position: sticky; bottom: -16px; background: var(--bg-card); padding: 12px 0 6px 0; margin-top: 14px !important; z-index: 10; flex-wrap: wrap; gap: 8px; }
        }
        @media (max-width: 520px) {
            .adv-code-grid { grid-template-columns: 1fr !important; }
        }

        .stat-card { background: var(--bg-card); border: 1px solid var(--border-color); border-radius: 12px; padding: 14px 18px; }
        .stat-title { font-size: 12px; color: var(--text-muted); margin-bottom: 4px; }
        .stat-val { font-size: 18px; font-weight: 700; color: #fff; }

        /* Real Xiaomi Silver Metallic Remote Visualizer */
        .remote-tester-container { display: flex; gap: 36px; align-items: flex-start; justify-content: center; flex-wrap: wrap; padding: 10px 0; }
        
        .real-remote-body {
            width: 220px;
            background: linear-gradient(180deg, #d4d4d8 0%, #e4e4e7 40%, #d4d4d8 70%, #a1a1aa 100%);
            border: 2px solid #e4e4e7;
            border-radius: 36px;
            padding: 26px 18px 20px 18px;
            box-shadow: 0 20px 40px rgba(0,0,0,0.8), inset 0 2px 4px rgba(255,255,255,0.8);
            display: flex;
            flex-direction: column;
            align-items: center;
            position: relative;
        }

        .remote-top-row { display: flex; width: 100%; justify-content: space-between; margin-bottom: 20px; }
        .r-circle-btn {
            width: 44px; height: 44px;
            background: #27272a;
            border: 1px solid #3f3f46;
            border-radius: 50%;
            display: flex; align-items: center; justify-content: center;
            color: #d4d4d8; cursor: pointer;
            transition: all 0.12s; font-size: 16px; user-select: none;
            box-shadow: 0 4px 6px rgba(0,0,0,0.3);
        }
        .r-circle-btn:hover { background: #3f3f46; color: #fff; transform: translateY(-1px); }
        .r-circle-btn.pressed { background: #06b6d4 !important; color: #000 !important; transform: scale(0.92) !important; box-shadow: 0 0 20px #06b6d4 !important; }
        .r-circle-btn.power { background: #27272a; color: #f87171; }
        .r-circle-btn.voice { background: #27272a; color: #60a5fa; }

        /* D-Pad Section */
        .real-dpad-ring {
            width: 154px; height: 154px;
            border-radius: 50%;
            background: #27272a;
            border: 1px solid #3f3f46;
            position: relative;
            margin-bottom: 22px;
            display: flex; align-items: center; justify-content: center;
            box-shadow: 0 6px 12px rgba(0,0,0,0.35);
        }
        .dpad-part { position: absolute; background: transparent; border: none; color: #71717a; cursor: pointer; font-size: 14px; transition: all 0.12s; display: flex; align-items: center; justify-content: center; }
        .dpad-part:hover { color: #fff; }
        .dpad-part.pressed { color: #06b6d4 !important; transform: scale(0.9); text-shadow: 0 0 12px #06b6d4; }
        .d-up { top: 6px; width: 60px; height: 38px; }
        .d-down { bottom: 6px; width: 60px; height: 38px; }
        .d-left { left: 6px; width: 38px; height: 60px; }
        .d-right { right: 6px; width: 38px; height: 60px; }
        .d-center {
            width: 66px; height: 66px; border-radius: 50%;
            background: #18181b; border: 1px solid #3f3f46;
            z-index: 2; font-size: 13px; font-weight: bold; color: #d4d4d8;
        }
        .d-center.pressed { background: #06b6d4 !important; color: #000 !important; box-shadow: 0 0 20px #06b6d4 !important; }

        /* 2-Column Lower Controls */
        .remote-controls-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 14px; width: 100%; margin-bottom: 24px; align-items: center; }
        .ctrl-col-left { display: flex; flex-direction: column; gap: 14px; align-items: center; }
        .ctrl-col-right { display: flex; flex-direction: column; gap: 14px; align-items: center; }

        /* Integrated Volume Rocker */
        .vol-pill {
            width: 48px; height: 102px;
            background: #27272a;
            border: 1px solid #3f3f46;
            border-radius: 24px;
            display: flex; flex-direction: column;
            overflow: hidden;
            box-shadow: 0 4px 8px rgba(0,0,0,0.3);
        }
        .vol-half {
            flex: 1; border: none; background: transparent;
            color: #d4d4d8; cursor: pointer;
            font-size: 18px; font-weight: bold;
            display: flex; align-items: center; justify-content: center;
            transition: all 0.12s;
        }
        .vol-half:hover { background: #3f3f46; color: #fff; }
        .vol-half.pressed { background: #06b6d4 !important; color: #000 !important; }
        .vol-half:first-child { border-bottom: 1px solid #3f3f46; }

        .btn-tv-box { width: 48px; height: 48px; border-radius: 50%; font-size: 12px; font-weight: bold; }
        .remote-footer { margin-top: 10px; display: flex; flex-direction: column; align-items: center; color: #71717a; font-size: 11px; }
        .remote-footer .nfc-icon { width: 14px; height: 14px; border: 1px solid #71717a; border-radius: 2px; display: flex; align-items: center; justify-content: center; font-size: 9px; font-weight: bold; margin-bottom: 14px; }

        /* Key Event Monitor Panel */
        .event-box { flex: 1; min-width: 320px; background: #090d16; border: 1px solid var(--border-color); border-radius: 14px; padding: 20px; }
        .stat-badge { font-size: 26px; font-weight: 700; color: var(--accent-cyan); margin: 6px 0 14px 0; }
        .event-field { display: flex; justify-content: space-between; padding: 10px 0; border-bottom: 1px solid rgba(255,255,255,0.05); font-size: 14px; }
        .event-field span:first-child { color: var(--text-muted); }
        .event-field span:last-child { font-weight: 600; font-family: monospace; color: #fff; }

        /* Ultra-Simple Interactive Remap Modal */
        .modal-overlay { position: fixed; inset: 0; background: rgba(0,0,0,0.8); backdrop-filter: blur(6px); display: none; align-items: center; justify-content: center; z-index: 100; padding: 20px; overflow-y: auto; -webkit-overflow-scrolling: touch; }
        .modal { background: var(--bg-card); border: 1px solid var(--border-color); border-radius: var(--radius-card); max-width: 520px; width: 100%; max-height: 90vh; max-height: 90dvh; overflow-y: auto; -webkit-overflow-scrolling: touch; padding: 24px; box-shadow: 0 25px 50px rgba(0,0,0,0.6); }

        .key-recorder-box {
            border: 2px dashed var(--accent-blue);
            background: rgba(59, 130, 246, 0.08);
            border-radius: 12px;
            padding: 24px 16px;
            text-align: center;
            cursor: pointer;
            outline: none;
            transition: all 0.2s;
            margin-bottom: 18px;
        }
        .key-recorder-box:focus, .key-recorder-box.recording {
            border-color: var(--accent-cyan);
            background: rgba(6, 182, 212, 0.15);
            box-shadow: 0 0 20px rgba(6, 182, 212, 0.3);
        }
        .key-badge-display { font-size: 24px; font-weight: 800; color: #fff; margin-top: 8px; min-height: 36px; display: flex; align-items: center; justify-content: center; gap: 8px; flex-wrap: wrap; }
        .kbd-chip { background: #0f172a; border: 1px solid var(--accent-cyan); color: var(--accent-cyan); padding: 4px 12px; border-radius: 6px; font-size: 18px; box-shadow: 0 2px 6px rgba(0,0,0,0.5); }

        .mode-card {
            cursor: pointer;
            background: #0f172a;
            border: 2px solid var(--border-color);
            border-radius: 10px;
            padding: 10px 6px;
            text-align: center;
            transition: all 0.18s cubic-bezier(0.4, 0, 0.2, 1);
            user-select: none;
        }
        .mode-card:hover {
            border-color: #3b82f6;
            background: #1e293b;
            transform: translateY(-1px);
        }
        .mode-card.selected {
            border-color: var(--accent-cyan) !important;
            background: rgba(6, 182, 212, 0.18) !important;
            box-shadow: 0 0 14px rgba(6, 182, 212, 0.3) !important;
        }
        .mode-card.selected .mode-title {
            color: var(--accent-cyan) !important;
        }

        .trigger-tab-btn {
            flex: 1;
            background: transparent;
            border: none;
            color: var(--text-muted);
            padding: 8px 10px;
            border-radius: 8px;
            cursor: pointer;
            font-size: 13px;
            font-weight: 600;
            transition: all 0.15s;
        }
        .trigger-tab-btn:hover {
            color: #fff;
        }
        .trigger-tab-btn.active {
            background: var(--bg-card);
            color: var(--accent-cyan);
            box-shadow: 0 2px 8px rgba(0,0,0,0.5);
        }

        .switch-toggle {
            position: relative;
            display: inline-block;
            width: 44px;
            height: 24px;
        }
        .switch-toggle input { opacity: 0; width: 0; height: 0; }
        .switch-toggle .slider {
            position: absolute; cursor: pointer; inset: 0;
            background-color: #27272a; transition: .2s; border-radius: 24px; border: 1px solid #3f3f46;
        }
        .switch-toggle .slider:before {
            position: absolute; content: ""; height: 16px; width: 16px; left: 3px; bottom: 3px;
            background-color: #d4d4d8; transition: .2s; border-radius: 50%;
        }
        .switch-toggle input:checked + .slider {
            background-color: var(--accent-cyan); border-color: var(--accent-cyan);
        }
        .switch-toggle input:checked + .slider:before {
            transform: translateX(20px); background-color: #000;
        }

        .btn { background: linear-gradient(135deg, var(--accent-blue), var(--accent-cyan)); color: #fff; border: none; padding: 10px 18px; border-radius: 8px; font-size: 14px; font-weight: 600; cursor: pointer; transition: opacity 0.2s; }
        .btn:hover { opacity: 0.9; }
        .btn-outline { background: transparent; border: 1px solid var(--border-color); color: var(--text-main); }
        .btn-outline:hover { background: var(--bg-hover); }
        .btn-danger { background: var(--accent-red); }

        .log-terminal { background: #000; border: 1px solid #1f2937; border-radius: 8px; padding: 12px; font-family: "SFMono-Regular", Consolas, Menlo, monospace; font-size: 12px; height: 520px; overflow-y: auto; color: #34d399; line-height: 1.6; white-space: pre-wrap; word-break: break-all; user-select: text; }

        /* Layer Navigation & Configuration */
        .layer-nav-container { display: grid; grid-template-columns: repeat(auto-fit, minmax(180px, 1fr)); gap: 10px; margin-bottom: 16px; }
        .layer-tab-card {
            background: #0f172a;
            border: 2px solid var(--border-color);
            border-radius: 12px;
            padding: 10px 14px;
            cursor: pointer;
            transition: all 0.2s;
            user-select: none;
            position: relative;
            display: flex;
            flex-direction: column;
            gap: 4px;
        }
        .layer-tab-card:hover { border-color: #3b82f6; background: #151d2a; transform: translateY(-1px); }
        .layer-tab-card.active { border-color: var(--accent-cyan) !important; background: rgba(6, 182, 212, 0.12) !important; box-shadow: 0 4px 16px rgba(6, 182, 212, 0.25); }
        .layer-tab-card.hw-active { outline: 2px solid var(--accent-green); outline-offset: 1px; }
        .layer-tab-header { display: flex; justify-content: space-between; align-items: center; }
        .layer-tab-title { font-size: 14px; font-weight: 700; color: #fff; display: flex; align-items: center; gap: 6px; }
        .layer-color-dot { width: 10px; height: 10px; border-radius: 50%; display: inline-block; box-shadow: 0 0 6px currentColor; }
        .layer-live-badge { font-size: 10px; padding: 1px 6px; border-radius: 999px; background: rgba(16, 185, 129, 0.25); color: #34d399; border: 1px solid rgba(16, 185, 129, 0.5); font-weight: 700; display: none; }
        .layer-tab-card.hw-active .layer-live-badge { display: inline-block; }
        .layer-tab-desc { font-size: 11px; color: var(--text-muted); }

        .layer-config-box {
            background: #090d16;
            border: 1px solid var(--border-color);
            border-radius: 14px;
            padding: 16px 20px;
            margin-bottom: 20px;
            display: flex;
            flex-wrap: wrap;
            gap: 16px;
            align-items: center;
            justify-content: space-between;
        }
        .layer-config-item { display: flex; flex-direction: column; gap: 4px; }
        .layer-config-label { font-size: 11px; font-weight: 600; color: var(--text-muted); text-transform: uppercase; }
        .layer-color-swatch { width: 22px; height: 22px; border-radius: 50%; border: 2px solid transparent; cursor: pointer; transition: transform 0.15s; }
        .layer-color-swatch:hover { transform: scale(1.15); border-color: #fff; }

        /* Remote Button Layer Override Highlight */
        .layer-override-highlight {
            box-shadow: 0 0 12px rgba(168, 85, 247, 0.9), inset 0 0 6px rgba(168, 85, 247, 0.7) !important;
            border: 2px solid #c084fc !important;
        }

        /* Online Firmware Update Checker */
        .update-pill {
            display: inline-flex;
            align-items: center;
            gap: 6px;
            padding: 4px 12px;
            border-radius: 9999px;
            font-size: 12px;
            font-weight: 600;
            text-decoration: none;
            transition: all 0.2s ease;
            cursor: pointer;
            line-height: 1.4;
        }
        .update-pill-new {
            background: rgba(245, 158, 11, 0.15);
            color: #fbbf24;
            border: 1px solid rgba(245, 158, 11, 0.5);
            animation: pulse-update 2s infinite ease-in-out;
        }
        .update-pill-new:hover {
            background: rgba(245, 158, 11, 0.3);
            border-color: #f59e0b;
            color: #fff;
            transform: translateY(-1px);
            box-shadow: 0 4px 12px rgba(245, 158, 11, 0.35);
        }
        .update-pill-latest {
            background: rgba(16, 185, 129, 0.12);
            color: #34d399;
            border: 1px solid rgba(16, 185, 129, 0.3);
            cursor: default;
        }
        .update-pill-btn {
            background: rgba(255, 255, 255, 0.05);
            color: var(--text-muted);
            border: 1px solid var(--border-color);
        }
        .update-pill-btn:hover {
            background: rgba(255, 255, 255, 0.1);
            color: #fff;
            border-color: var(--accent-cyan);
        }
        @keyframes pulse-update {
            0% { box-shadow: 0 0 0 0 rgba(245, 158, 11, 0.5); }
            70% { box-shadow: 0 0 0 7px rgba(245, 158, 11, 0); }
            100% { box-shadow: 0 0 0 0 rgba(245, 158, 11, 0); }
        }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <div style="display: flex; align-items: center; gap: 12px; flex-wrap: wrap;">
                <div class="logo">RemoteMapper</div>
                <span class="badge">ESP32-S3 Hardware Bridge</span>
            </div>
            <div style="display: flex; align-items: center; gap: 14px; flex-wrap: wrap;">
                <div id="update-checker"></div>
                <div id="top-status" style="font-size: 13px; color: var(--text-muted);">正在连接硬件...</div>
            </div>
        </header>

        <!-- System Overview Cards -->
        <div class="grid-4">
            <div class="stat-card">
                <div class="stat-title">蓝牙遥控器连接状态</div>
                <div class="stat-val" id="stat-ble-state" style="color: var(--accent-green);">已连接</div>
                <div style="font-size: 12px; color: var(--text-muted); margin-top: 2px; display: flex; justify-content: space-between; align-items: center;">
                    <span id="stat-ble-name" style="white-space: nowrap; overflow: hidden; text-overflow: ellipsis; max-width: 130px;">小米蓝牙语音遥控器</span>
                    <span id="stat-ble-bat" style="font-weight: 600; color: var(--accent-green);">--</span>
                </div>
            </div>
            <div class="stat-card">
                <div class="stat-title">Wi-Fi 局域网 IP / 域名</div>
                <div class="stat-val" id="stat-sta-ip">--</div>
                <div style="font-size: 12px; color: var(--text-muted); margin-top: 2px; display: flex; justify-content: space-between; align-items: center; gap: 6px; flex-wrap: wrap;" id="stat-ap-status">
                    <span id="stat-ap-badge">热点: 192.168.4.1</span>
                    <span>
                        <a href="http://remotemapper/" target="_blank" style="color: var(--accent-cyan); text-decoration: none; font-size: 11px;">http://remotemapper</a>
                        <span style="color: var(--border-color); margin: 0 3px;">|</span>
                        <a href="http://remotemapper.local" target="_blank" style="color: var(--accent-cyan); text-decoration: none; font-size: 11px;">.local ↗</a>
                    </span>
                </div>
            </div>
            <div class="stat-card">
                <div class="stat-title">音频流水线状态</div>
                <div class="stat-val" id="stat-audio-frames">0 帧</div>
                <div style="font-size: 12px; color: var(--text-muted); margin-top: 2px;">16kHz 16-Bit Mono UAC 1.0</div>
            </div>
            <div class="stat-card">
                <div class="stat-title">系统内存 / 运行时间</div>
                <div class="stat-val" id="stat-uptime">0s</div>
                <div style="font-size: 12px; color: var(--text-muted); margin-top: 2px;" id="stat-mem">SRAM: 200KB | PSRAM: 8MB</div>
            </div>
        </div>

        <div class="tabs">
            <button class="tab-btn active" onclick="switchTab('tab-tester')">遥控器与改键测试</button>
            <button class="tab-btn" onclick="switchTab('tab-ble')">蓝牙配对管理</button>
            <button class="tab-btn" onclick="switchTab('tab-logs')">运行日志</button>
            <button class="tab-btn" onclick="switchTab('tab-config')">配置管理</button>
            <button class="tab-btn" onclick="switchTab('tab-wifi')">Wi-Fi 与系统配置</button>
        </div>

        <!-- TAB 1: Key Tester & Remapper Visualizer -->
        <div id="tab-tester" class="tab-content active">
            <div class="card">
                <div class="card-header">
                    <span>按键映射和层级设置</span>
                    <button class="btn btn-outline" style="font-size: 12px;" onclick="resetAllKeymaps()">恢复出厂默认层级</button>
                </div>
                
                <!-- 5 Layer Navigation Tabs -->
                <div class="layer-nav-container" id="layer-nav-container">
                    <!-- Injected by renderLayerTabs() -->
                </div>

                <!-- Layer Properties Card -->
                <div class="layer-config-box" id="layer-config-box">
                    <div class="layer-config-item" style="flex:1.2; min-width:160px;">
                        <span class="layer-config-label">层级别名</span>
                        <input type="text" id="layer-name-input" maxlength="20" placeholder="例如：层1" 
                            style="background:#0b0f17; border:1px solid var(--border-color); border-radius:8px; padding:8px 12px; color:#fff; font-size:13px; outline:none;"
                            onchange="onLayerNameChange(this.value)">
                    </div>

                    <div class="layer-config-item" style="flex:1.4; min-width:190px;">
                        <span class="layer-config-label">层级生命周期类型</span>
                        <select id="layer-type-select" 
                            style="background:#0b0f17; border:1px solid var(--border-color); border-radius:8px; padding:8px 12px; color:#fff; font-size:13px; outline:none;"
                            onchange="onLayerTypeChange(this.value)">
                            <option value="0">永久停留层</option>
                            <option value="1">一次性瞬态层</option>
                            <option value="2">超时自动返回层</option>
                        </select>
                    </div>

                    <div class="layer-config-item" id="layer-timeout-wrapper" style="display:none; flex:1; min-width:150px;">
                        <span class="layer-config-label">闲置回退超时（秒）</span>
                        <div style="display:flex; align-items:center; gap:8px;">
                            <input type="number" id="layer-timeout-input" min="3" max="300" value="15" 
                                style="width:70px; background:#0b0f17; border:1px solid var(--border-color); border-radius:8px; padding:8px 10px; color:#fff; font-size:13px; outline:none;"
                                onchange="onLayerTimeoutChange(this.value)">
                            <span style="font-size:12px; color:var(--text-muted);">秒后自动返回</span>
                        </div>
                    </div>

                    <div class="layer-config-item" style="min-width:180px;">
                        <span class="layer-config-label">板载指示灯颜色</span>
                        <div style="display:flex; align-items:center; gap:8px;">
                            <input type="color" id="layer-color-picker" value="#00ff00" 
                                style="width:36px; height:32px; border:none; border-radius:6px; cursor:pointer; background:transparent;"
                                onchange="onLayerColorChange(this.value)">
                            <div style="display:flex; gap:5px; align-items:center;">
                                <div class="layer-color-swatch" style="background:#00FF00;" title="绿色（默认层）" onclick="onLayerColorChange('#00FF00')"></div>
                                <div class="layer-color-swatch" style="background:#06B6D4;" title="青色（层1）" onclick="onLayerColorChange('#06B6D4')"></div>
                                <div class="layer-color-swatch" style="background:#A855F7;" title="紫色（层2）" onclick="onLayerColorChange('#A855F7')"></div>
                                <div class="layer-color-swatch" style="background:#EAB308;" title="黄色（层3）" onclick="onLayerColorChange('#EAB308')"></div>
                                <div class="layer-color-swatch" style="background:#FFFFFF;" title="白色（层4）" onclick="onLayerColorChange('#FFFFFF')"></div>
                                <div class="layer-color-swatch" style="background:#EF4444;" title="红色" onclick="onLayerColorChange('#EF4444')"></div>
                            </div>
                        </div>
                    </div>

                    <div style="display:flex; gap:8px; align-items:flex-end;">
                        <button class="btn btn-outline" id="btn-clear-layer" style="font-size:12px; display:none; color:#f87171; border-color:rgba(239,68,68,0.4);" onclick="clearLayerOverrides(currentEditingLayer)">
                            清空本层覆盖
                        </button>
                        <button class="btn" style="font-size:12px;" onclick="saveAllLayers()">保存层级配置</button>
                    </div>
                </div>

                <div id="layer-status-tip" style="margin-bottom:16px; padding:10px 14px; background:rgba(6,182,212,0.08); border:1px dashed rgba(6,182,212,0.3); border-radius:8px; font-size:12px; color:var(--text-muted); line-height:1.5;">
                    <b>默认层</b>：其他层未单独配置的按键会自动穿透继承默认层的映射。
                </div>
                
                <div class="remote-tester-container">
                    <!-- Real Xiaomi Silver Metallic Remote DOM -->
                    <div class="real-remote-body">
                        <!-- Top Row: Power & Voice -->
                        <div class="remote-top-row">
                            <div class="r-circle-btn power" id="btn-0x66" onclick="openRemapModal(0x66, '电源键')">⏻</div>
                            <div class="r-circle-btn voice" id="btn-0x04" onclick="openRemapModal(0x04, '语音键')"><svg width="14" height="14" viewBox="0 0 24 24" fill="currentColor" style="vertical-align:middle;"><path d="M12 14c1.66 0 3-1.34 3-3V5c0-1.66-1.34-3-3-3S9 3.34 9 5v6c0 1.66 1.34 3 3 3zm5.3-3c0 3-2.54 5.1-5.3 5.1S6.7 14 6.7 11H5c0 3.41 2.72 6.23 6 6.72V21h2v-3.28c3.28-.48 6-3.3 6-6.72h-1.7z"/></svg></div>
                        </div>

                        <!-- Middle: D-Pad -->
                        <div class="real-dpad-ring">
                            <button class="dpad-part d-up" id="btn-0x52" onclick="openRemapModal(0x52, '方向上')">●</button>
                            <button class="dpad-part d-down" id="btn-0x51" onclick="openRemapModal(0x51, '方向下')">●</button>
                            <button class="dpad-part d-left" id="btn-0x50" onclick="openRemapModal(0x50, '方向左')">●</button>
                            <button class="dpad-part d-right" id="btn-0x4F" onclick="openRemapModal(0x4F, '方向右')">●</button>
                            <button class="dpad-part d-center" id="btn-0x28" onclick="openRemapModal(0x28, '确定键')">OK</button>
                        </div>

                        <!-- Lower: 2 Columns Matching Real Remote -->
                        <div class="remote-controls-grid">
                            <!-- Left Column: Back, Home, Menu -->
                            <div class="ctrl-col-left">
                                <div class="r-circle-btn" id="btn-0xF1" onclick="openRemapModal(0xF1, '返回键')">&lt;</div>
                                <div class="r-circle-btn" id="btn-0x24" onclick="openRemapModal(0x24, '主页键')">⌂</div>
                                <div class="r-circle-btn" id="btn-0x5D" onclick="openRemapModal(0x5D, '菜单键')">≡</div>
                            </div>

                            <!-- Right Column: Vol Rocker (+/-) & TV -->
                            <div class="ctrl-col-right">
                                <div class="vol-pill">
                                    <button class="vol-half" id="btn-0x80" onclick="openRemapModal(0x80, '音量+')">+</button>
                                    <button class="vol-half" id="btn-0x81" onclick="openRemapModal(0x81, '音量-')">−</button>
                                </div>
                                <div class="r-circle-btn btn-tv-box" id="btn-0xC0" onclick="openRemapModal(0xC0, '电视键')">TV</div>
                            </div>
                        </div>

                        <!-- Bottom Branding -->
                        <div class="remote-footer">
                            <div class="nfc-icon">N</div>
                            <span style="font-weight: 700; letter-spacing: 1px; font-size: 13px;">xiaomi</span>
                        </div>
                    </div>

                    <!-- Live Key Event Telemetry -->
                    <div class="event-box">
                        <h3 style="margin-bottom: 12px; font-size: 15px; color: var(--accent-cyan);">实时按键状态</h3>
                        <div class="stat-badge" id="live-key-name">等待按键...</div>
                        
                        <div class="event-field">
                            <span>物理键码</span>
                            <span id="live-key-code">0x00</span>
                        </div>
                        <div class="event-field">
                            <span>按键状态</span>
                            <span id="live-key-state" style="color: var(--text-muted);">IDLE</span>
                        </div>
                        <div class="event-field">
                            <span>按下持续时间</span>
                            <span id="live-key-dur">0 ms</span>
                        </div>
                        <div class="event-field">
                            <span>触发动作</span>
                            <span id="live-act-type">ACTION_NONE</span>
                        </div>
                        <div class="event-field">
                            <span>注入键值</span>
                            <span id="live-act-val">None</span>
                        </div>
                        <div class="event-field">
                            <span>当前运行层级</span>
                            <span id="live-active-layer" style="color: var(--accent-cyan); font-weight: bold;">默认层</span>
                        </div>

                        <div style="margin-top: 20px; padding: 12px; background: rgba(6,182,212,0.1); border-radius: 8px; border: 1px dashed rgba(6,182,212,0.3); font-size: 13px;">
                            点击左侧按键进行按键映射调整
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <!-- TAB 2: BLE Device Radar & Pairing Management -->
        <div id="tab-ble" class="tab-content">
            <!-- Section 1: Current BLE Pairing & Connection Status -->
            <div class="card">
                <div class="card-header">
                    <div>
                        <span style="font-size: 16px;">蓝牙遥控器配对与绑定管理</span>
                        <div style="font-size: 12px; color: var(--text-muted); font-weight: normal; margin-top: 4px;">
                            管理当前 ESP32 记忆的唯一配对目标。如果更换了遥控器或需要重新配对，可在此清空配对信息。
                        </div>
                    </div>
                    <div style="display: flex; gap: 8px;">
                        <button class="btn btn-outline" style="font-size: 12px;" onclick="reconnectBle()">重新搜索连接</button>
                        <button class="btn btn-danger" style="font-size: 12px;" onclick="unpairBleDevice()">清空蓝牙配对信息</button>
                    </div>
                </div>
                <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(210px, 1fr)); gap: 14px; margin-top: 14px;">
                    <div style="background: #090d16; border: 1px solid var(--border-color); border-radius: 10px; padding: 14px;">
                        <div style="font-size: 12px; color: var(--text-muted); margin-bottom: 6px;">实时物理连接</div>
                        <div id="ble-detail-conn-state" style="font-size: 16px; font-weight: bold; color: var(--text-muted);">正在获取...</div>
                        <div id="ble-detail-conn-device" style="font-size: 13px; color: var(--text-muted); margin-top: 4px; font-family: monospace;">-</div>
                    </div>
                    <div style="background: #090d16; border: 1px solid var(--border-color); border-radius: 10px; padding: 14px;">
                        <div style="font-size: 12px; color: var(--text-muted); margin-bottom: 6px;">遥控器电池电量</div>
                        <div id="ble-detail-bat-pct" style="font-size: 16px; font-weight: bold; color: var(--text-muted);">正在获取...</div>
                        <div id="ble-detail-bat-tip" style="font-size: 13px; color: var(--text-muted); margin-top: 4px;">-</div>
                    </div>
                    <div style="background: #090d16; border: 1px solid var(--border-color); border-radius: 10px; padding: 14px;">
                        <div style="font-size: 12px; color: var(--text-muted); margin-bottom: 6px;">NVS 固化绑定目标 (专属独占)</div>
                        <div id="ble-detail-bound-info" style="font-size: 16px; font-weight: bold; color: var(--accent-cyan);">正在获取...</div>
                        <div id="ble-detail-bound-mac" style="font-size: 13px; color: var(--text-muted); margin-top: 4px; font-family: monospace;">-</div>
                    </div>
                </div>
            </div>

            <!-- Section 2: Nearby BLE Radar Scanner -->
            <div class="card">
                <div class="card-header">
                    <div>
                        <span style="font-size: 16px;">周围蓝牙设备扫描与手动绑定</span>
                        <div style="font-size: 12px; color: var(--text-muted); font-weight: normal; margin-top: 4px;">
                            点击扫描瞬时检索附近设备，点击“连接并绑定”即可立即锁定目标遥控器。
                        </div>
                    </div>
                    <button class="btn" id="btn-ble-scan" onclick="scanBleDevices()">扫描蓝牙设备</button>
                </div>
                <div id="ble-dev-list" style="margin-top: 14px;">点击上方按钮扫描附近的蓝牙遥控器...</div>
            </div>
        </div>

        <!-- TAB 3: Runtime Logs -->
        <div id="tab-logs" class="tab-content">
            <div class="card">
                <div class="card-header" style="flex-wrap: wrap; gap: 8px;">
                    <span>实时运行日志 <span id="log-count" style="font-size: 12px; color: var(--text-muted); font-weight: normal;">(0 条)</span></span>
                    <div style="display: flex; flex-wrap: wrap; gap: 8px;">
                        <button class="btn btn-outline" style="font-size: 12px;" onclick="copyLogs()">📋 一键复制日志</button>
                        <button class="btn btn-outline" id="btn-log-pause" style="font-size: 12px;" onclick="toggleLogPause()">⏸️ 暂停刷新</button>
                        <button class="btn btn-outline" style="font-size: 12px;" onclick="refreshLogs(true)">🔄 刷新</button>
                        <button class="btn btn-outline" style="font-size: 12px;" onclick="clearLogs()">🗑️ 清空</button>
                    </div>
                </div>
                <div class="log-terminal" id="log-terminal">正在加载运行日志...</div>
            </div>
        </div>

        <!-- TAB 4: Configuration Management -->
        <div id="tab-config" class="tab-content">
            <!-- Section 1 & 2: Keymap Backup & Import -->
            <div class="card">
                <div class="card-header">
                    <div>
                        <span style="font-size: 16px;">按键映射与层级配置备份</span>
                        <div style="font-size: 12px; color: var(--text-muted); font-weight: normal; margin-top: 4px;">
                            仅导入或导出 5 个层级的按键映射规则（Keymap），不包含 Wi-Fi、蓝牙配对及底层系统参数，安全无冲突。
                        </div>
                    </div>
                </div>
                <div class="grid-2">
                    <div style="background: #090d16; border: 1px solid var(--border-color); border-radius: 12px; padding: 18px; display: flex; flex-direction: column; justify-content: space-between;">
                        <div>
                            <b style="color: var(--text-main); font-size: 14px; display: block; margin-bottom: 8px;">导出配置</b>
                            <p style="font-size: 13px; color: var(--text-muted); line-height: 1.6;">
                                将当前 ESP32 的所有按键映射及层级设置导出为 <code>.json</code> 文件，用于本地备份或多设备间快速复制。
                            </p>
                        </div>
                        <div style="margin-top: 16px;">
                            <button class="btn" style="font-size: 13px; width: 100%;" onclick="exportKeymapConfig()">导出按键配置 (.json)</button>
                        </div>
                    </div>

                    <div style="background: #090d16; border: 1px solid var(--border-color); border-radius: 12px; padding: 18px; display: flex; flex-direction: column; justify-content: space-between;">
                        <div>
                            <b style="color: var(--text-main); font-size: 14px; display: block; margin-bottom: 8px;">导入配置</b>
                            <p style="font-size: 13px; color: var(--text-muted); line-height: 1.6;">
                                从本地 JSON 文件恢复按键层级配置。系统将校验数据完整性，仅覆盖按键映射，绝不影响 Wi-Fi 与蓝牙绑定状态。
                            </p>
                        </div>
                        <div style="margin-top: 16px;">
                            <input type="file" id="keymap-file-input" accept=".json" style="display:none;" onchange="importKeymapConfig(event)">
                            <button class="btn btn-outline" style="font-size: 13px; width: 100%;" onclick="document.getElementById('keymap-file-input').click()">导入按键配置 (.json)</button>
                        </div>
                    </div>
                </div>
            </div>

            <!-- Config Backup / Restore (full system, incl. WiFi) -->
            <div class="card">
                <div class="card-header">
                    <div>
                        <span style="font-size: 16px;">系统配置备份与恢复</span>
                        <div style="font-size: 12px; color: var(--text-muted); font-weight: normal; margin-top: 4px;">
                            完整备份/恢复 Wi-Fi、接入点、节能策略、超时与按键映射。<span style="color: #fbbf24;">恢复后设备会自动重启。</span>
                        </div>
                    </div>
                </div>
                <div class="grid-2">
                    <div style="background: #090d16; border: 1px solid var(--border-color); border-radius: 12px; padding: 18px; display: flex; flex-direction: column; justify-content: space-between;">
                        <div>
                            <b style="color: var(--text-main); font-size: 14px; display: block; margin-bottom: 8px;">安全备份（脱敏）</b>
                            <p style="font-size: 13px; color: var(--text-muted); line-height: 1.6;">
                                Wi-Fi 与 AP 密码以 <code>********</code> 打码显示，可放心留存或截图分享。<br>
                                <span style="color: #fbbf24;">注意：脱敏备份无法用于恢复密码，请配合“完整备份”使用。</span>
                            </p>
                        </div>
                        <div style="margin-top: 16px;">
                            <button class="btn btn-outline" style="font-size: 13px; width: 100%;" onclick="exportSystemConfig(false)">导出安全备份 (.json)</button>
                        </div>
                    </div>
                    <div style="background: #090d16; border: 1px solid var(--border-color); border-radius: 12px; padding: 18px; display: flex; flex-direction: column; justify-content: space-between;">
                        <div>
                            <b style="color: var(--text-main); font-size: 14px; display: block; margin-bottom: 8px;">完整备份</b>
                            <p style="font-size: 13px; color: var(--text-muted); line-height: 1.6;">
                                包含 Wi-Fi/AP 密码明文 + 全部策略与按键映射，可用于完整还原。<br>
                                <span style="color: #f87171;">请妥善保管，切勿随意分享或上传公共平台。</span>
                            </p>
                        </div>
                        <div style="margin-top: 16px;">
                            <button class="btn" style="font-size: 13px; width: 100%;" onclick="exportSystemConfig(true)">导出完整备份 (.json)</button>
                        </div>
                    </div>
                    <div style="background: #090d16; border: 1px solid rgba(52, 211, 153, 0.35); border-radius: 12px; padding: 18px; display: flex; flex-direction: column; justify-content: space-between; grid-column: 1 / -1;">
                        <div>
                            <b style="color: #34d399; font-size: 14px; display: block; margin-bottom: 8px;">恢复配置</b>
                            <p style="font-size: 13px; color: var(--text-muted); line-height: 1.6;">
                                从 <code>.json</code> 备份还原全部配置并自动重启。<br>
                                <span style="color: #fbbf24;">蓝牙配对无法通过文件备份/还原（与具体遥控器加密绑定），如有需要请重新配对。</span>
                            </p>
                        </div>
                        <div style="margin-top: 16px;">
                            <input type="file" id="sysconfig-file-input" accept=".json" style="display:none;" onchange="importSystemConfig(event)">
                            <button class="btn btn-outline" style="font-size: 13px; width: 100%; color: #34d399; border-color: rgba(52, 211, 153, 0.4);" onclick="document.getElementById('sysconfig-file-input').click()">从备份文件恢复配置</button>
                        </div>
                    </div>
                </div>
            </div>

            <!-- Section 3: Reset Operations -->
            <div class="card">
                <div class="card-header">
                    <div>
                        <span style="font-size: 16px;">配置重置与清空</span>
                        <div style="font-size: 12px; color: var(--text-muted); font-weight: normal; margin-top: 4px;">
                            提供按键层级单独重置与系统出厂完全重置两种方式，请仔细区分后执行。
                        </div>
                    </div>
                </div>
                <div class="grid-2">
                    <div style="background: #090d16; border: 1px solid rgba(245, 158, 11, 0.35); border-radius: 12px; padding: 18px; display: flex; flex-direction: column; justify-content: space-between;">
                        <div>
                            <b style="color: #fbbf24; font-size: 14px; display: block; margin-bottom: 8px;">清空按键映射与层级数据</b>
                            <p style="font-size: 13px; color: var(--text-muted); line-height: 1.6;">
                                将所有 5 个层级的自定义映射规则恢复为出厂默认。<br>
                                <span style="color: #34d399;">保留所有 Wi-Fi 密码、AP 设置以及已绑定的蓝牙遥控器连接。</span>
                            </p>
                        </div>
                        <div style="margin-top: 16px;">
                            <button class="btn btn-outline" style="font-size: 13px; width: 100%; color: #fbbf24; border-color: rgba(245, 158, 11, 0.4);" onclick="resetKeymapOnly()">清空按键映射（保留蓝牙与WiFi配置）</button>
                        </div>
                    </div>

                    <div style="background: #090d16; border: 1px solid rgba(239, 68, 68, 0.35); border-radius: 12px; padding: 18px; display: flex; flex-direction: column; justify-content: space-between;">
                        <div>
                            <b style="color: #f87171; font-size: 14px; display: block; margin-bottom: 8px;">清空全部 NVS 数据（出厂完全重置）</b>
                            <p style="font-size: 13px; color: var(--text-muted); line-height: 1.6;">
                                彻底擦除 Flash NVS 内部的全部持久化分区。<br>
                                <span style="color: #f87171;">所有网络、蓝牙遥控器配对与按键映射将全部丢失</span>，设备将立即自动重启。
                            </p>
                        </div>
                        <div style="margin-top: 16px;">
                            <button class="btn btn-danger" style="font-size: 13px; width: 100%;" onclick="resetNvsFactory()">清空全部 NVS 数据（出厂完全重置）</button>
                        </div>
                    </div>
                </div>
            </div>

            <!-- Section 4: Read-Only Debug Viewer -->
            <div class="card">
                <details id="nvs-debug-details" ontoggle="onNvsDebugToggle(this)">
                    <summary style="font-size: 15px; font-weight: 600; color: var(--text-main); user-select: none; display: flex; align-items: center; justify-content: space-between; outline: none; cursor: pointer;">
                        <div style="display: flex; align-items: center; gap: 8px;">
                            <span id="nvs-details-arrow" style="font-size: 12px; color: var(--text-muted); display: inline-block; width: 16px;">▶</span>
                            <span>只读调试查看（仅查看纯文本格式的 NVS 内部数据）</span>
                            <span class="badge" style="font-size: 11px; padding: 2px 8px;">纯只读</span>
                        </div>
                        <span style="font-size: 12px; color: var(--text-muted); font-weight: normal;">点击展开 / 折叠</span>
                    </summary>
                    <div style="margin-top: 16px; border-top: 1px solid var(--border-color); padding-top: 14px;">
                        <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 10px; flex-wrap: wrap; gap: 8px;">
                            <div style="font-size: 12px; color: var(--text-muted);">
                                当前 ESP32 Flash NVS 中读取到的内部键值快照（含底层驱动与系统数据）。该区域严格只读，不允许直接修改或回写。
                            </div>
                            <div style="display: flex; gap: 8px;">
                                <button class="btn btn-outline" style="font-size: 12px; padding: 6px 12px;" onclick="loadNvsReadOnly(true)">刷新只读数据</button>
                                <button class="btn btn-outline" style="font-size: 12px; padding: 6px 12px;" onclick="copyNvsReadOnly()">复制到剪贴板</button>
                            </div>
                        </div>
                        <pre id="nvs-readonly-viewer" class="log-terminal" style="height: 380px; white-space: pre-wrap; word-break: break-all; background: #070a10; color: #38bdf8; border: 1px solid var(--border-color); border-radius: 8px; padding: 14px; font-family: 'Fira Code', Consolas, monospace; font-size: 12px; line-height: 1.5;">点击上方展开即可加载 NVS 内部数据快照...</pre>
                    </div>
                </details>
            </div>
        </div>

        <!-- TAB 5: Wi-Fi & System -->
        <div id="tab-wifi" class="tab-content">
            <div class="grid-2">
                <div class="card">
                    <div class="card-header">
                        <span>Wi-Fi 网络配置</span>
                        <button class="btn btn-outline" style="font-size: 12px;" onclick="scanWifiNetworks()">搜索 Wi-Fi</button>
                    </div>

                    <div style="background: rgba(16,185,129,0.1); border: 1px solid rgba(16,185,129,0.3); border-radius: 8px; padding: 12px 14px; margin-bottom: 16px; font-size: 13px; line-height: 1.6; color: #d1fae5;">
                        <div style="font-weight: 700; color: #34d399; margin-bottom: 4px; display: flex; align-items: center; gap: 6px;">
                            <span>🍃 低功耗运行与域名访问机制</span>
                        </div>
                        <div>
                            • <strong>自动关 AP 降功耗</strong>：一旦设备成功连上家庭 Wi-Fi 并获取 IP，固件将<strong>立刻关闭 RemoteMapper-AP 热点</strong>以大幅减少射频发热与功耗。<br>
                            • <strong>后续访问后台（三种方式任选）</strong>：请将电脑/手机连接同一家庭 Wi-Fi，依次可尝试以下三种地址访问：<br>
                            1) 主机名直连：<a href="http://remotemapper/" target="_blank" style="color: #6ee7b7; font-weight: 700; text-decoration: underline; font-family: monospace;">http://remotemapper/</a><br>
                            2) mDNS 域名：<a href="http://remotemapper.local/" target="_blank" style="color: #6ee7b7; font-weight: 700; text-decoration: underline; font-family: monospace;">http://remotemapper.local/</a><br>
                            3) 路由器分配的<strong>局域网 IP</strong>（保存后下方会自动显示，或在路由器客户端列表中查找 <code>remotemapper</code>）<br>
                            • <strong>USB 有线兜底</strong>：若路由器开启代理/组播隔离或公司内网导致上述地址均打不开，可用 Chrome/Edge 打开 <a href="https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html" target="_blank" style="color: #93c5fd; text-decoration: underline;">USB 有线配置控制台</a>（或运行离线包 <code>USB有线配置.bat</code>）免网络直连管理。<br>
                            • <strong>防失联保障</strong>：若路由器断电或 Wi-Fi 密码失效，设备将在断开 15 秒后自动重新开启 AP 热点以便重新配网。
                        </div>
                    </div>

                    <div id="wifi-scan-list" style="margin-bottom: 16px; font-size: 13px; color: var(--text-muted);">
                        点击右上角“搜索 Wi-Fi”可扫描附近无线网络，点击即可自动填入 SSID。
                    </div>
                    <div class="form-group">
                        <label style="display:block; font-size:13px; color:var(--text-muted); margin-bottom:6px;">Wi-Fi 名称</label>
                        <input type="text" id="wifi-ssid" placeholder="输入或选择 Wi-Fi 名称" style="width:100%; background:#0b0f17; border:1px solid var(--border-color); border-radius:8px; padding:10px 14px; color:#fff; font-size:14px; outline:none;">
                    </div>
                    <div class="form-group" style="margin-top:14px;">
                        <label style="display:block; font-size:13px; color:var(--text-muted); margin-bottom:6px;">Wi-Fi 密码</label>
                        <input type="password" id="wifi-pass" placeholder="输入 Wi-Fi 密码" style="width:100%; background:#0b0f17; border:1px solid var(--border-color); border-radius:8px; padding:10px 14px; color:#fff; font-size:14px; outline:none;">
                    </div>
                    <button class="btn" style="width: 100%; margin-top:16px;" onclick="saveWifi()">保存并连接 Wi-Fi</button>
                    <div id="wifi-save-status" style="display:none; margin-top:12px; padding:12px; border-radius:8px; background:rgba(16,185,129,0.08); border:1px solid rgba(16,185,129,0.25); font-size:13px; line-height:1.6;"></div>
                </div>

                <div style="display: flex; flex-direction: column; gap: 20px;">
                    <div class="card">
                        <div class="card-header">
                            <span>AP 热点配置</span>
                            <div style="display: flex; gap: 6px; align-items: center;">
                                <span id="ap-state-badge" style="font-size: 12px; padding: 2px 8px; border-radius: 6px; background: rgba(16,185,129,0.15); color: #34d399; border: 1px solid rgba(16,185,129,0.3);">运行中</span>
                                <span id="ap-badge" style="font-size: 12px; padding: 2px 8px; border-radius: 6px; background: rgba(6,182,212,0.15); color: var(--accent-cyan); border: 1px solid rgba(6,182,212,0.3);">开放热点</span>
                            </div>
                        </div>
                        <div class="form-group">
                            <label style="display:block; font-size:13px; color:var(--text-muted); margin-bottom:6px;">热点名称</label>
                            <input type="text" value="RemoteMapper-AP" disabled style="width:100%; background:#070a10; border:1px solid var(--border-color); border-radius:8px; padding:10px 14px; color:var(--text-muted); font-size:14px; outline:none;">
                        </div>
                        <div class="form-group" style="margin-top:14px;">
                            <label style="display:block; font-size:13px; color:var(--text-muted); margin-bottom:6px;">热点密码</label>
                            <input type="password" id="ap-pass" placeholder="留空为开放热点，设置密码需至少8位" style="width:100%; background:#0b0f17; border:1px solid var(--border-color); border-radius:8px; padding:10px 14px; color:#fff; font-size:14px; outline:none;">
                        </div>
                        <div style="margin-top: 10px; font-size: 12px; color: var(--text-muted); line-height: 1.5;">
                            默认密码为空（开放热点）。设置密码需 8~63 位，保存后将自动启用 WPA2 加密保护。<br>
                            <span style="color: #34d399;">★ 提示：STA 连上路由器后热点将自动关闭以降低功耗；断网 15 秒后自动恢复广播。</span>
                        </div>
                        <button class="btn" style="width: 100%; margin-top:14px;" onclick="saveApConfig()">保存 AP 配置</button>
                    </div>

                    <div class="card">
                        <div class="card-header"><span>系统控制</span></div>
                        <div style="margin-bottom: 18px; padding: 12px 14px; background: #090d16; border: 1px solid var(--border-color); border-radius: 10px;">
                            <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 8px;">
                                <span style="font-size: 13px; font-weight: 600; color: var(--text-main);">板载 RGB 灯光亮度</span>
                                <span id="led-brightness-val" style="font-size: 13px; font-family: monospace; color: var(--accent-cyan); font-weight: 700;">100%</span>
                            </div>
                            <input type="range" id="led-brightness-slider" min="0" max="100" step="5" value="100"
                                style="width: 100%; accent-color: var(--accent-cyan); cursor: pointer;"
                                oninput="onLedBrightnessInput(this.value)" onchange="saveLedBrightness(this.value)">
                            <div style="font-size: 11px; color: var(--text-muted); margin-top: 6px;">设为 0% 可完全关闭板载指示灯，修改后自动保存至 NVS。</div>
                        </div>
                        <p style="font-size: 14px; color: var(--text-muted); margin-bottom: 20px;">
                            当前固件支持 UAC 1.0 USB 麦克风录音设备与标准 HID 键盘/多媒体复合注入。
                        </p>
                        <button class="btn btn-danger" style="width: 100%;" onclick="restartDevice()">重启设备</button>
                    </div>

                    <div class="card">
                        <div class="card-header">
                            <span>固件升级 (OTA)</span>
                            <span id="ota-mode-badge" style="font-size: 11px; padding: 2px 8px; border-radius: 6px; background: rgba(16,185,129,0.15); color: var(--accent-green); border: 1px solid rgba(16,185,129,0.3);">在线升级</span>
                        </div>
                        <div style="font-size: 12px; color: var(--text-muted); line-height: 1.6; margin-bottom: 10px;">
                            通过 Wi-Fi 在线升级固件，<b style="color: #34d399;">不会影响</b> Wi-Fi / AP / 蓝牙配对 / 按键映射等已有配置。<br>
                            <span style="font-size: 12px;">
                                当前版本 <span id="ota-cur-version" style="color: var(--accent-cyan); font-weight: 600;">--</span>
                                <span id="ota-run-label"></span>
                            </span>
                        </div>
                        <input type="file" id="ota-file-input" accept=".bin,.fw" style="display:none;" onchange="startOtaUpdate(event)">
                        <button class="btn" style="width: 100%;" id="ota-pick-btn" onclick="document.getElementById('ota-file-input').click()">选择固件文件 (.bin) 并升级</button>
                        <div id="ota-progress" style="display:none; margin-top: 14px;">
                            <div style="height: 10px; background: #0b0f17; border: 1px solid var(--border-color); border-radius: 6px; overflow: hidden;">
                                <div id="ota-progress-bar" style="height: 100%; width: 0%; background: linear-gradient(90deg, var(--accent-cyan), var(--accent-green)); transition: width .3s;"></div>
                            </div>
                            <div style="font-size: 12px; color: var(--text-muted); margin-top: 6px; display: flex; justify-content: space-between;">
                                <span id="ota-progress-text">准备上传...</span>
                                <span id="ota-progress-pct">0%</span>
                            </div>
                        </div>
                        <div style="font-size: 12px; color: var(--text-muted); margin-top: 10px; line-height: 1.6;">
                            ⚠️ 升级期间请勿断电、勿关闭本页面，保持与设备处于同一网络。写入完成后设备自动重启并恢复服务（约 20~40 秒）。升级失败不影响当前运行的固件。
                        </div>
                    </div>
                </div>
            </div>
        </div>
    </div>

    <!-- Ultra-Simple Interactive Remap Modal -->
    <div class="modal-overlay" id="remap-modal" onclick="if(event.target === this) closeRemapModal()">
        <div class="modal">
            <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 14px;">
                <h3 style="font-size: 18px;" id="modal-title">设置按键映射</h3>
                <span id="modal-vk-badge" style="font-size: 12px; color: var(--accent-cyan); font-family: monospace;">0x00</span>
            </div>

            <!-- Trigger Sub-Tabs (Click / Long Press / Double Click) -->
            <div id="trigger-tab-bar" style="display: flex; gap: 6px; margin-bottom: 14px; background: #070a10; padding: 4px; border-radius: 10px; border: 1px solid var(--border-color);">
                <button type="button" class="trigger-tab-btn active" id="tab-btn-click" onclick="switchTriggerTab('click')">单击</button>
                <button type="button" class="trigger-tab-btn" id="tab-btn-long" onclick="switchTriggerTab('long')">长按</button>
                <button type="button" class="trigger-tab-btn" id="tab-btn-double" onclick="switchTriggerTab('double')">双击</button>
            </div>

            <!-- Voice Mode Locked Card (Only for Voice Key 0x04) -->
            <div id="voice-mode-locked-card" style="display:none; background:#0e1626; border:1px solid #2563eb; border-radius:10px; padding:12px 16px; margin-bottom:14px;">
                <div style="display:flex; justify-content:space-between; align-items:center; flex-wrap:wrap; gap:8px;">
                    <div>
                        <div style="font-size:14px; font-weight:700; color:#93c5fd;">🎙️ 语音触发工作模式</div>
                        <div id="voice-submode-desc" style="font-size:12px; color:var(--text-muted); margin-top:2px;">按住时持续发送快捷键，松开时释放（适合微信语音输入、系统录音）</div>
                    </div>
                    <div style="display:flex; background:#070a10; border:1px solid #243247; border-radius:8px; padding:3px; gap:4px;">
                        <button type="button" id="voice-btn-hold" onclick="setVoiceTriggerMode(7)" style="padding:6px 14px; border-radius:6px; font-size:12px; font-weight:700; cursor:pointer; border:none; background:#3b82f6; color:#fff; transition:all 0.15s;">长按模式</button>
                        <button type="button" id="voice-btn-toggle" onclick="setVoiceTriggerMode(15)" style="padding:6px 14px; border-radius:6px; font-size:12px; font-weight:700; cursor:pointer; border:none; background:transparent; color:var(--text-muted); transition:all 0.15s;">切换模式</button>
                    </div>
                </div>
            </div>

            <!-- Long Press Enable / Timing Header -->
            <div id="long-press-header" style="display:none; background:#070a10; border:1px solid var(--border-color); border-radius:10px; padding:12px 14px; margin-bottom:14px;">
                <div style="display:flex; justify-content:space-between; align-items:center;">
                    <div>
                        <b style="font-size:13px; color:#fff;">启用长按功能</b>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">按住时间达到阈值后触发长按动作</div>
                    </div>
                    <label class="switch-toggle">
                        <input type="checkbox" id="toggle-enable-long" onchange="onToggleTriggerEnable('long')">
                        <span class="slider"></span>
                    </label>
                </div>
                <div id="long-press-timing-row" style="margin-top:10px; display:flex; align-items:center; gap:12px;">
                    <span style="font-size:12px; color:var(--text-muted); white-space:nowrap;">长按时间:</span>
                    <input type="range" id="slider-long-ms" min="200" max="2000" step="50" value="600" oninput="onTimingSliderChange('long', this.value)" style="flex:1;">
                    <span id="label-long-ms" style="font-size:12px; font-weight:bold; color:var(--accent-cyan); width:55px;">600ms</span>
                </div>
            </div>

            <!-- Double Click Enable / Timing Header -->
            <div id="double-click-header" style="display:none; background:#070a10; border:1px solid var(--border-color); border-radius:10px; padding:12px 14px; margin-bottom:14px;">
                <div style="display:flex; justify-content:space-between; align-items:center;">
                    <div>
                        <b style="font-size:13px; color:#fff;">启用双击功能</b>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">在判定时间窗口内快速按两次触发双击动作</div>
                    </div>
                    <label class="switch-toggle">
                        <input type="checkbox" id="toggle-enable-double" onchange="onToggleTriggerEnable('double')">
                        <span class="slider"></span>
                    </label>
                </div>
                <div id="double-click-timing-row" style="margin-top:10px; display:flex; align-items:center; gap:12px;">
                    <span style="font-size:12px; color:var(--text-muted); white-space:nowrap;">双击窗口:</span>
                    <input type="range" id="slider-double-ms" min="100" max="600" step="25" value="250" oninput="onTimingSliderChange('double', this.value)" style="flex:1;">
                    <span id="label-double-ms" style="font-size:12px; font-weight:bold; color:var(--accent-cyan); width:55px;">250ms</span>
                </div>
            </div>

            <!-- Mode Selector -->
            <div style="margin-bottom: 16px;">
                <label style="display:block; font-size:12px; color:var(--text-muted); margin-bottom:6px; font-weight:600;" id="action-mode-label">触发动作模式</label>
                
                <!-- Grid for Normal Keys (up to 5 modes) -->
                <div id="mode-selector-grid" style="display: grid; grid-template-columns: repeat(auto-fit, minmax(88px, 1fr)); gap: 8px;">
                    <div class="mode-card" id="mode-card-2" onclick="selectActionMode(2)">
                        <div class="mode-title" style="font-size:13px; font-weight:700; color:#fff;">键盘直通</div>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">按多久生效多久</div>
                    </div>
                    <div class="mode-card" id="mode-card-1" onclick="selectActionMode(1)">
                        <div class="mode-title" style="font-size:13px; font-weight:700; color:#fff;">单次点按</div>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">只触发一次快捷键</div>
                    </div>
                    <div class="mode-card" id="mode-card-5" onclick="selectActionMode(5)">
                        <div class="mode-title" style="font-size:13px; font-weight:700; color:#fff;">多媒体控制</div>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">音量加减/播放暂停</div>
                    </div>
                    <div class="mode-card" id="mode-card-18" onclick="selectActionMode(18)">
                        <div class="mode-title" style="font-size:13px; font-weight:700; color:#fff;">连击</div>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">按住/切换连续触发</div>
                    </div>
                    <div class="mode-card" id="mode-card-9" onclick="selectActionMode(9)">
                        <div class="mode-title" style="font-size:13px; font-weight:700; color:#fff;">切换按键层</div>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">切到其他功能层</div>
                    </div>
                    <div class="mode-card" id="mode-card-11" onclick="selectActionMode(11)">
                        <div class="mode-title" style="font-size:13px; font-weight:700; color:#fff;">高级扩展</div>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">局域网开机(WOL)等</div>
                    </div>
                    <div class="mode-card" id="mode-card-10" onclick="selectActionMode(10)">
                        <div class="mode-title" style="font-size:13px; font-weight:700; color:#fff;">穿透继承</div>
                        <div style="font-size:11px; color:var(--text-muted); margin-top:2px;">使用默认层配置</div>
                    </div>
                </div>
            </div>

            <!-- Layer Switch Target Selector Box (Mode 9) -->
            <div id="layer-switch-config-box" style="display:none; background: #090d16; border: 1px solid var(--border-color); border-radius: 12px; padding: 16px; margin-bottom: 18px;">
                <label style="display:block; font-size:12px; color:var(--text-muted); margin-bottom:8px; font-weight:600;">选择目标层级</label>
                <div id="layer-target-options" style="display:grid; grid-template-columns: repeat(auto-fit, minmax(90px, 1fr)); gap: 8px;">
                    <!-- Rendered dynamically -->
                </div>
                <div style="margin-top:12px; padding:10px 14px; background:rgba(6,182,212,0.1); border-radius:8px; border:1px dashed rgba(6,182,212,0.3); font-size:12px; color:var(--text-muted); line-height:1.5;">
                    若当前已在目标层，再次触发将自动返回默认层。
                </div>
            </div>

            <!-- Layer Transparent Mode Box (Mode 10) -->
            <div id="layer-trans-config-box" style="display:none; background: rgba(59,130,246,0.1); border: 1px dashed #3b82f6; border-radius: 12px; padding: 16px; margin-bottom: 18px; text-align: center;">
                <div style="font-size:14px; font-weight:700; color:#93c5fd;">穿透继承模式</div>
                <div style="font-size:12px; color:var(--text-muted); margin-top:4px;">
                    本层不单独覆盖此按键触发动作，按下时自动穿透继承默认层的对应配置。
                </div>
            </div>

            <!-- Advanced Extension Box (Mode 11) -->
            <div id="adv-action-config-box" style="display:none; background: #090d16; border: 1px solid var(--border-color); border-radius: 12px; padding: 16px; margin-bottom: 18px;">
                <label style="display:block; font-size:12px; color:var(--text-muted); margin-bottom:8px; font-weight:600;">高级扩展功能选择</label>
                
                <!-- Sub tabs for Advanced Features -->
                <div style="display: flex; gap: 8px; margin-bottom: 14px; flex-wrap: wrap;">
                    <button type="button" class="tab-btn active" id="adv-tab-wol" onclick="switchAdvSubTab('wol')" style="padding: 6px 14px; font-size: 12px; display: flex; align-items: center; gap: 6px;">
                        <span>🌐 局域网唤醒 (WOL)</span>
                    </button>
                    <button type="button" class="tab-btn" id="adv-tab-macro" onclick="switchAdvSubTab('macro')" style="padding: 6px 14px; font-size: 12px; display: flex; align-items: center; gap: 6px;">
                        <span>⌨️ 按键宏序列</span>
                    </button>
                    <button type="button" class="tab-btn" id="adv-tab-http" onclick="switchAdvSubTab('http')" style="padding: 6px 14px; font-size: 12px; display: flex; align-items: center; gap: 6px; opacity: 0.7;">
                        <span>🔗 HTTP Webhook</span>
                        <span style="font-size: 10px; background: rgba(245, 158, 11, 0.2); color: #f59e0b; padding: 1px 6px; border-radius: 4px; border: 1px solid rgba(245, 158, 11, 0.4);">即将推出</span>
                    </button>
                    <button type="button" class="tab-btn" id="adv-tab-mqtt" onclick="switchAdvSubTab('mqtt')" style="padding: 6px 14px; font-size: 12px; display: flex; align-items: center; gap: 6px;">
                        <span>🏠 连接到 Home Assistant</span>
                    </button>
                </div>

                <div id="adv-panel-ha" style="display:none; background:#151d2a; border-radius:8px; padding:16px;">
                    <div style="font-weight:700; margin-bottom:10px">连接到 Home Assistant</div>
                    <div style="font-size:12px;color:var(--text-muted);margin-bottom:10px">输入 HA 地址（如 http://homeassistant.local:8123）和长期访问令牌。设备需与 HA 在可互通的网络中。</div>
                    <input id="ha-url" placeholder="http://homeassistant.local:8123" style="width:100%;padding:9px;margin-bottom:8px;background:#090d16;color:#fff;border:1px solid #243247;border-radius:6px">
                    <input id="ha-token" type="password" placeholder="长期访问令牌" style="width:100%;padding:9px;margin-bottom:8px;background:#090d16;color:#fff;border:1px solid #243247;border-radius:6px">
                    <button type="button" class="tab-btn" onclick="saveHaConfig()">保存并测试连接</button><span id="ha-status" style="font-size:12px;margin-left:10px"></span>
                    <hr style="border-color:#243247;margin:14px 0">
                    <label style="display:block;font-size:12px;margin-bottom:8px">绑定实体（灯具 / 按钮）</label>
                    <div id="ha-entities" style="display:grid;gap:7px;margin-bottom:10px"></div>
                    <div style="display:flex;gap:8px">
                        <input id="ha-new-entity" placeholder="light.example 或 button.example" style="flex:1;min-width:0;padding:9px;background:#090d16;color:#fff;border:1px solid #243247;border-radius:8px;font-size:13px">
                        <button type="button" class="btn btn-outline" onclick="addHaEntity()" style="white-space:nowrap">＋ 添加</button>
                    </div>
                    <div id="ha-entity-hint" style="font-size:11px;color:var(--text-muted);margin-top:8px">灯具使用 light.toggle，button 实体使用 button.press。修改后请保存层级配置。</div>
                </div>

                <!-- AHK Macro Sequence Panel (Mode 12) -->
                <div id="adv-panel-macro" style="display:none; background:#151d2a; border-radius:8px; padding:16px;">
                    <div style="font-weight:700; margin-bottom:8px;">AHK 风格按键宏序列</div>
                    <div style="font-size:12px; color:var(--text-muted); margin-bottom:10px; line-height:1.5;">
                        支持 AutoHotkey 常用语法：<code>^</code>=Ctrl、<code>+</code>=Shift、<code>!</code>=Alt、<code>#</code>=Win；<code>{Enter}</code>/<code>{Tab}</code>/<code>{Esc}</code>/<code>{F1~F12}</code>；<code>{Ctrl down}a{Ctrl up}</code>；<code>{Sleep 100}</code> 延时；<code>{Enter 3}</code> 重复；普通英文文本将直接按序输入。
                    </div>
                    <div style="display:flex; flex-wrap:wrap; gap:6px; margin-bottom:10px;">
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('^c')">^c 复制</button>
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('^v')">^v 粘贴</button>
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('{Enter}')">{Enter}</button>
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('{Tab}')">{Tab}</button>
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('{Sleep 100}')">{Sleep 100}</button>
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('{Ctrl down}')">{Ctrl down}</button>
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('{Ctrl up}')">{Ctrl up}</button>
                        <button type="button" class="btn btn-outline" style="padding:4px 8px; font-size:11px;" onclick="insertMacroSnippet('#d')">#d 桌面</button>
                    </div>
                    <textarea id="macro-script-input" rows="4" oninput="onMacroScriptChange()" placeholder="例如: ^c{Sleep 100}!{Tab}{Sleep 150}^v{Enter}"
                        style="width:100%; padding:10px; background:#090d16; color:#e2e8f0; border:1px solid #243247; border-radius:8px; font-family:monospace; font-size:13px; resize:vertical;"></textarea>
                </div>

                <!-- WOL Configuration Panel -->
                <div id="adv-panel-wol" style="display: block;">
                    <div style="margin-bottom: 12px;">
                        <label style="display:block; font-size:12px; color:var(--text-muted); margin-bottom:4px;">目标计算机 MAC 地址</label>
                        <input type="text" id="adv-wol-mac" placeholder="例如: 34:97:F6:88:99:AA" style="width:100%; padding:9px 12px; background:#151d2a; border:1px solid #243247; color:#fff; border-radius:8px; font-size:13px; font-family:monospace; outline:none;" oninput="onWolMacChange()">
                        <div style="font-size: 11px; color: var(--text-muted); margin-top: 4px;">支持冒号分隔 (AA:BB:CC...)、减号分隔 (AA-BB-CC...) 或连续 12 位字符。</div>
                    </div>
                    <div style="display: flex; gap: 12px; align-items: flex-end;">
                        <div style="width: 120px;">
                            <label style="display:block; font-size:12px; color:var(--text-muted); margin-bottom:4px;">唤醒端口 (UDP)</label>
                            <input type="number" id="adv-wol-port" value="9" min="1" max="65535" style="width:100%; padding:9px 12px; background:#151d2a; border:1px solid #243247; color:#fff; border-radius:8px; font-size:13px; outline:none;">
                        </div>
                        <button type="button" class="tab-btn" onclick="testSendWol()" style="flex: 1; padding: 9px 16px; background: rgba(6, 182, 212, 0.15); border: 1px solid var(--accent-cyan); color: var(--accent-cyan); cursor: pointer; border-radius: 8px; font-weight: 600;">
                            ⚡ 发送测试唤醒包
                        </button>
                    </div>
                    <div style="margin-top:12px; padding:10px 14px; background:rgba(6,182,212,0.1); border-radius:8px; border:1px dashed rgba(6,182,212,0.3); font-size:12px; color:var(--text-muted); line-height:1.5;">
                        💡 提示：按下按键时，ESP32 将向目标计算机广播 Wake-on-LAN 唤醒魔术包（Magic Packet）。请确保被唤醒主机的主板 BIOS / 网卡驱动已开启 WOL 唤醒支持。
                    </div>
                </div>

                <!-- Placeholder Panels -->
                <div id="adv-panel-placeholder" style="display: none; text-align: center; padding: 24px 16px; background: #151d2a; border-radius: 8px; border: 1px dashed var(--border-color);">
                    <div id="adv-placeholder-icon" style="font-size: 28px; margin-bottom: 8px;">🚀</div>
                    <div id="adv-placeholder-title" style="font-size: 14px; font-weight: 700; color: var(--text-main); margin-bottom: 6px;">功能规划中</div>
                    <div id="adv-placeholder-desc" style="font-size: 12px; color: var(--text-muted); max-width: 420px; margin: 0 auto; line-height: 1.6;">
                        此高级扩展功能已在产品规划路线图中，将在后续固件版本中逐步推送更新！
                    </div>
                </div>
            </div>

            <!-- Repeat Config Box (Modes 18, 19) -->
            <div id="repeat-config-box" style="display:none; background:#090d16; border:1px solid var(--border-color); border-radius:12px; padding:14px 16px; margin-bottom:14px;">
                <div style="display:flex; justify-content:space-between; align-items:center; flex-wrap:wrap; gap:8px; margin-bottom:12px;">
                    <div>
                        <div style="font-size:13px; font-weight:700; color:#fff;">连击工作模式</div>
                        <div id="repeat-submode-desc" style="font-size:11px; color:var(--text-muted); margin-top:2px;">按住期间按设定间隔持续连发目标按键，松开立即停止</div>
                    </div>
                    <div style="display:flex; background:#070a10; border:1px solid #243247; border-radius:8px; padding:3px; gap:4px;">
                        <button type="button" id="repeat-btn-hold" onclick="setRepeatSubMode(18)" style="padding:6px 12px; border-radius:6px; font-size:12px; font-weight:700; cursor:pointer; border:none; background:#3b82f6; color:#fff; transition:all 0.15s;">按住连发</button>
                        <button type="button" id="repeat-btn-toggle" onclick="setRepeatSubMode(19)" style="padding:6px 12px; border-radius:6px; font-size:12px; font-weight:700; cursor:pointer; border:none; background:transparent; color:var(--text-muted); transition:all 0.15s;">切换连发</button>
                    </div>
                </div>
                <div style="display:flex; align-items:center; gap:12px;">
                    <span style="font-size:12px; color:var(--text-muted); white-space:nowrap;">连发间隔:</span>
                    <input type="range" id="slider-repeat-ms" min="20" max="2000" step="10" value="100" oninput="onRepeatIntervalChange(this.value)" style="flex:1;">
                    <span id="label-repeat-ms" style="font-size:12px; font-weight:bold; color:var(--accent-cyan); width:60px;">100ms</span>
                </div>
            </div>

            <!-- Keyboard Direct Capture Box -->
            <div class="key-recorder-box" id="key-recorder-box" tabindex="0" onclick="startKeyboardRecording()">
                <div style="font-size: 13px; color: var(--text-muted);" id="recorder-instruction">
                    在键盘上按下任意按键或快捷键（支持 Ctrl/Alt/Win/Shift 组合键）<br>
                    <span style="font-size: 11px; color: #64748b;">📱 手机端或需设单修饰键（如右 Alt），请直接使用下方快捷菜单</span>
                </div>
                <div class="key-badge-display" id="recorded-badge-display">
                    <span style="color: var(--text-muted); font-size: 14px; font-weight: normal;">点击此处开始按键录制</span>
                </div>
            </div>

            <!-- Advanced Manual Key Code & Quick Select Area (Always Expanded) -->
            <div id="adv-config-container" style="background: #090d16; border: 1px solid var(--border-color); border-radius: 12px; padding: 16px; margin-bottom: 18px;">
                <div style="font-size: 13px; font-weight: 600; color: var(--text-main); margin-bottom: 12px; display: flex; justify-content: space-between; align-items: center;">
                    <span>快捷选择与键码微调</span>
                </div>

                <!-- Quick Key Dropdown -->
                <div style="margin-bottom: 12px;">
                    <label style="display:block; font-size:12px; color:var(--accent-cyan); font-weight:600; margin-bottom:4px;">快速预设按键 / 单修饰键 / 组合键 / 多媒体（手机端与难捕获组合首选）</label>
                    <select id="quick-key-select" onchange="onQuickKeySelect(this.value)" style="width:100%; min-height:42px; padding:8px 10px; background:#151d2a; border:1px solid #243247; color:#fff; border-radius:8px; font-size:14px; outline:none;">
                        <option value="">-- 点击选择常用按键 / 单修饰键(如右Alt) / 组合键 --</option>
                        <optgroup label="【纯修饰键组合】（输入法切换 / 全局宏热键前缀）">
                            <option value="m:0x03:0x00">Ctrl + Shift（Windows 输入法 / 语言快速切换）</option>
                            <option value="m:0x09:0x00">Ctrl + Win（系统级辅助快捷键前缀）</option>
                            <option value="m:0x05:0x00">Ctrl + Alt（常用全局功能热键前缀）</option>
                            <option value="m:0x06:0x00">Alt + Shift（Windows 键盘语言布局切换）</option>
                            <option value="m:0x0A:0x00">Win + Shift（系统快捷扩展前缀）</option>
                            <option value="m:0x0C:0x00">Win + Alt（游戏 / 录屏功能前缀）</option>
                            <option value="m:0x07:0x00">Ctrl + Alt + Shift（三修饰键宏热键）</option>
                            <option value="m:0x0D:0x00">Ctrl + Alt + Win（三修饰键宏热键）</option>
                            <option value="m:0x0B:0x00">Ctrl + Shift + Win（三修饰键宏热键）</option>
                            <option value="m:0x0F:0x00">Ctrl + Alt + Shift + Win（Hyper Key 全修饰键）</option>
                        </optgroup>
                        <optgroup label="【单修饰键】（独立按键）">
                            <option value="m:0x08:0x00">左 Win 键 (开始菜单)</option>
                            <option value="m:0x80:0x00">右 Win 键 (RWin)</option>
                            <option value="m:0x04:0x00">左 Alt 键</option>
                            <option value="m:0x40:0x00">右 Alt 键 (RAlt / 微信按住说话)</option>
                            <option value="m:0x01:0x00">左 Ctrl 键</option>
                            <option value="m:0x10:0x00">右 Ctrl 键 (RCtrl)</option>
                            <option value="m:0x02:0x00">左 Shift 键</option>
                            <option value="m:0x20:0x00">右 Shift 键 (RShift)</option>
                        </optgroup>
                        <optgroup label="【Win 常用系统组合键】（网页无法直接录制）">
                            <option value="k:0x08:0x07">Win + D（显示 / 最小化桌面）</option>
                            <option value="k:0x08:0x08">Win + E（打开此电脑 / 文件资源管理器）</option>
                            <option value="k:0x08:0x0F">Win + L（立即锁屏）</option>
                            <option value="k:0x08:0x15">Win + R（打开“运行”窗口）</option>
                            <option value="k:0x08:0x2B">Win + Tab（任务视图 / 多桌面切换）</option>
                            <option value="k:0x08:0x0B">Win + H（微软语音听写输入法）</option>
                            <option value="k:0x08:0x19">Win + V（剪贴板历史记录面板）</option>
                            <option value="k:0x08:0x1B">Win + X（系统高级快捷菜单 / 终端）</option>
                            <option value="k:0x08:0x0C">Win + I（打开 Windows 设置）</option>
                            <option value="k:0x08:0x04">Win + A（操作中心 / 快速控制面板）</option>
                            <option value="k:0x08:0x13">Win + P（投影与多显示器输出设置）</option>
                            <option value="k:0x08:0x0A">Win + G（Xbox 游戏工具栏与屏幕录制）</option>
                            <option value="k:0x08:0x10">Win + M（最小化全部窗口）</option>
                            <option value="k:0x08:0x37">Win + . (句号)（表情符号与特殊符号面板）</option>
                            <option value="k:0x0A:0x16">Win + Shift + S（区域屏幕截图）</option>
                            <option value="k:0x0A:0x10">Win + Shift + M（还原最小化的全部窗口）</option>
                        </optgroup>
                        <optgroup label="【Win 窗口分屏与虚拟桌面】">
                            <option value="k:0x08:0x52">Win + 方向上（当前窗口最大化）</option>
                            <option value="k:0x08:0x51">Win + 方向下（当前窗口最小化 / 还原）</option>
                            <option value="k:0x08:0x50">Win + 方向左（当前窗口靠左半屏贴靠）</option>
                            <option value="k:0x08:0x4F">Win + 方向右（当前窗口靠右半屏贴靠）</option>
                            <option value="k:0x09:0x07">Ctrl + Win + D（新建虚拟桌面）</option>
                            <option value="k:0x09:0x3D">Ctrl + Win + F4（关闭当前虚拟桌面）</option>
                            <option value="k:0x09:0x50">Ctrl + Win + 方向左（切换到左侧虚拟桌面）</option>
                            <option value="k:0x09:0x4F">Ctrl + Win + 方向右（切换到右侧虚拟桌面）</option>
                        </optgroup>
                        <optgroup label="【经典快捷组合键】（Ctrl / Alt 组合）">
                            <option value="k:0x03:0x29">Ctrl + Shift + Esc（直接打开任务管理器）</option>
                            <option value="k:0x04:0x2B">Alt + Tab（快速切换活动窗口）</option>
                            <option value="k:0x04:0x3D">Alt + F4（关闭当前程序窗口）</option>
                            <option value="k:0x04:0x2C">Alt + Space（窗口控制菜单 / 搜索）</option>
                            <option value="k:0x04:0x28">Alt + Enter（属性 / 播放器全屏）</option>
                            <option value="k:0x04:0x36">Alt + ,（逗号，微信语音输入等热键）</option>
                            <option value="k:0x40:0x36">Right Alt + ,（逗号，微信语音出厂默认）</option>
                            <option value="k:0x01:0x06">Ctrl + C（复制）</option>
                            <option value="k:0x01:0x19">Ctrl + V（粘贴）</option>
                            <option value="k:0x01:0x1B">Ctrl + X（剪切）</option>
                            <option value="k:0x01:0x1D">Ctrl + Z（撤销）</option>
                            <option value="k:0x01:0x1C">Ctrl + Y（重做）</option>
                            <option value="k:0x01:0x04">Ctrl + A（全选）</option>
                            <option value="k:0x01:0x16">Ctrl + S（保存）</option>
                            <option value="k:0x01:0x09">Ctrl + F（查找）</option>
                            <option value="k:0x01:0x1A">Ctrl + W（关闭标签页 / 窗口）</option>
                            <option value="k:0x01:0x17">Ctrl + T（新建标签页）</option>
                            <option value="k:0x01:0x2B">Ctrl + Tab（切换到下一个标签页）</option>
                            <option value="k:0x03:0x2B">Ctrl + Shift + Tab（切换到上一个标签页）</option>
                            <option value="k:0x03:0x17">Ctrl + Shift + T（恢复已关闭的标签页）</option>
                            <option value="k:0x03:0x11">Ctrl + Shift + N（新建文件夹 / 无痕窗口）</option>
                            <option value="k:0x04:0x50">Alt + 方向左（浏览器后退 / 目录上一层）</option>
                            <option value="k:0x04:0x4F">Alt + 方向右（浏览器前进）</option>
                        </optgroup>
                        <optgroup label="常用控制键">
                            <option value="k:0x00:0x28">回车 (Enter)</option>
                            <option value="k:0x00:0x29">Esc</option>
                            <option value="k:0x00:0x2C">空格 (Space)</option>
                            <option value="k:0x00:0x2B">Tab</option>
                            <option value="k:0x00:0x2A">退格 (Backspace)</option>
                            <option value="k:0x00:0x4C">删除 (Delete)</option>
                            <option value="k:0x00:0x49">插入 (Insert)</option>
                            <option value="k:0x00:0x39">大写锁定 (CapsLock)</option>
                            <option value="k:0x00:0x46">屏幕截图 (PrtScn)</option>
                            <option value="k:0x00:0x47">滚动锁定 (ScrollLock)</option>
                            <option value="k:0x00:0x48">暂停 (Pause/Break)</option>
                        </optgroup>
                        <optgroup label="方向与翻页导航">
                            <option value="k:0x00:0x52">方向上 (Up)</option>
                            <option value="k:0x00:0x51">方向下 (Down)</option>
                            <option value="k:0x00:0x50">方向左 (Left)</option>
                            <option value="k:0x00:0x4F">方向右 (Right)</option>
                            <option value="k:0x00:0x4B">上一页 (PageUp)</option>
                            <option value="k:0x00:0x4E">下一页 (PageDown)</option>
                            <option value="k:0x00:0x4A">行首 (Home)</option>
                            <option value="k:0x00:0x4D">行尾 (End)</option>
                        </optgroup>
                        <optgroup label="功能键 F1 ~ F12">
                            <option value="k:0x00:0x3A">F1</option>
                            <option value="k:0x00:0x3B">F2</option>
                            <option value="k:0x00:0x3C">F3</option>
                            <option value="k:0x00:0x3D">F4</option>
                            <option value="k:0x00:0x3E">F5（刷新）</option>
                            <option value="k:0x00:0x3F">F6</option>
                            <option value="k:0x00:0x40">F7</option>
                            <option value="k:0x00:0x41">F8</option>
                            <option value="k:0x00:0x42">F9</option>
                            <option value="k:0x00:0x43">F10</option>
                            <option value="k:0x00:0x44">F11（全屏）</option>
                            <option value="k:0x00:0x45">F12（开发者工具）</option>
                        </optgroup>
                        <optgroup label="自定义脚本专用键 F13 ~ F24（无物理冲突宏热键）">
                            <option value="k:0x00:0x68">F13</option>
                            <option value="k:0x00:0x69">F14</option>
                            <option value="k:0x00:0x6A">F15</option>
                            <option value="k:0x00:0x6B">F16</option>
                            <option value="k:0x00:0x6C">F17</option>
                            <option value="k:0x00:0x6D">F18</option>
                            <option value="k:0x00:0x6E">F19</option>
                            <option value="k:0x00:0x6F">F20</option>
                            <option value="k:0x00:0x70">F21</option>
                            <option value="k:0x00:0x71">F22</option>
                            <option value="k:0x00:0x72">F23</option>
                            <option value="k:0x00:0x73">F24</option>
                        </optgroup>
                        <optgroup label="多媒体与系统控制" id="quick-optgroup-media">
                            <option value="c:0x00:0x00E9">音量增加 (Volume Up)</option>
                            <option value="c:0x00:0x00EA">音量减少 (Volume Down)</option>
                            <option value="c:0x00:0x00E2">静音 (Mute)</option>
                            <option value="c:0x00:0x00CD">播放 / 暂停 (Play/Pause)</option>
                            <option value="c:0x00:0x00B5">下一曲 (Next Track)</option>
                            <option value="c:0x00:0x00B6">上一曲 (Previous Track)</option>
                            <option value="c:0x00:0x00B7">停止播放 (Stop)</option>
                            <option value="c:0x00:0x0030">系统电源 (Power)</option>
                            <option value="c:0x00:0x0032">系统休眠 (Sleep)</option>
                            <option value="c:0x00:0x0224">网页后退 (Browser Back)</option>
                            <option value="c:0x00:0x0225">网页前进 (Browser Forward)</option>
                            <option value="c:0x00:0x0223">网页主页 (Browser Home)</option>
                            <option value="c:0x00:0x0192">打开计算器 (Calculator)</option>
                        </optgroup>
                    </select>
                </div>

                <!-- Numerical Inputs -->
                <div class="adv-code-grid" style="display: grid; grid-template-columns: 1fr 1fr; gap: 10px;">
                    <div>
                        <label style="display:block; font-size:12px; color:var(--text-muted); margin-bottom:4px;">修饰键（左侧: 0x01=Ctrl, 0x02=Shift, 0x04=Alt, 0x08=Win；右侧: 0x10=RCtrl, 0x20=RShift, 0x40=RAlt, 0x80=RWin）</label>
                        <input type="text" id="adv-mod" value="0x00" oninput="onAdvInputChanged()" placeholder="0x00" style="width:100%; padding:8px 10px; background:#151d2a; border:1px solid #243247; color:#fff; border-radius:8px; font-size:13px; outline:none; font-family:monospace;">
                    </div>
                    <div>
                        <label style="display:block; font-size:12px; color:var(--text-muted); margin-bottom:4px;">按键码（如 0x2C 或多媒体 0x00E9）</label>
                        <input type="text" id="adv-code" value="0x00" oninput="onAdvInputChanged()" placeholder="0x00" style="width:100%; padding:8px 10px; background:#151d2a; border:1px solid #243247; color:#fff; border-radius:8px; font-size:13px; outline:none; font-family:monospace;">
                    </div>
                </div>
            </div>

            <!-- Action Buttons -->
            <div class="modal-actions" style="display: flex; justify-content: space-between; align-items: center; margin-top: 20px; border-top: 1px solid var(--border-color); padding-top: 16px;">
                <button class="btn btn-outline" style="font-size: 13px; color: var(--accent-red); border-color: rgba(239,68,68,0.3);" onclick="clearCurrentKeyBinding()">清空映射</button>
                <div style="display: flex; gap: 10px;">
                    <button class="btn btn-outline" onclick="closeRemapModal()">取消</button>
                    <button class="btn" onclick="saveRemapConfig()">保存映射</button>
                </div>
            </div>
        </div>
    </div>

    <script>
        let currentKeymap = { active_layer: 0, layers: [] };
        let currentEditingLayer = 0;
        let activeHardwareLayer = 0;
        let selectedTargetLayer = 1;
        let editingKey = 0;
        let currentTriggerTab = 'click'; // 'click' | 'long' | 'double'
        let currentSelectedMode = 2;     // 1: Tap, 2: Hold, 4: Consumer, 7: Voice, 9: Switch Layer, 10: Transparent
        let editingBinding = null;
        let currentAdvSubTab = 'wol';
        let haEntitiesDraft = [];
        let clearHighlightTimer = null;

        const KEY_NAMES = {
            0x66: '电源键',
            0xFF: '电源键',
            0x04: '语音键',
            0x52: '方向上',
            0x51: '方向下',
            0x50: '方向左',
            0x4F: '方向右',
            0x28: '确定键',
            0xF1: '返回键',
            0x24: '主页键',
            0x4A: '主页键',
            0x5D: '菜单键',
            0x65: '菜单键',
            0x80: '音量+',
            0x81: '音量-',
            0xC0: '电视键',
            0x35: '电视键'
        };

        // DOM Key -> USB HID Keyboard Code Map
        const DOM_TO_HID = {
            'KeyA': 0x04, 'KeyB': 0x05, 'KeyC': 0x06, 'KeyD': 0x07, 'KeyE': 0x08,
            'KeyF': 0x09, 'KeyG': 0x0A, 'KeyH': 0x0B, 'KeyI': 0x0C, 'KeyJ': 0x0D,
            'KeyK': 0x0E, 'KeyL': 0x0F, 'KeyM': 0x10, 'KeyN': 0x11, 'KeyO': 0x12,
            'KeyP': 0x13, 'KeyQ': 0x14, 'KeyR': 0x15, 'KeyS': 0x16, 'KeyT': 0x17,
            'KeyU': 0x18, 'KeyV': 0x19, 'KeyW': 0x1A, 'KeyX': 0x1B, 'KeyY': 0x1C, 'KeyZ': 0x1D,
            'Digit1': 0x1E, 'Digit2': 0x1F, 'Digit3': 0x20, 'Digit4': 0x21, 'Digit5': 0x22,
            'Digit6': 0x23, 'Digit7': 0x24, 'Digit8': 0x25, 'Digit9': 0x26, 'Digit0': 0x27,
            'Enter': 0x28, 'Escape': 0x29, 'Backspace': 0x2A, 'Tab': 0x2B, 'Space': 0x2C,
            'Minus': 0x2D, 'Equal': 0x2E, 'BracketLeft': 0x2F, 'BracketRight': 0x30,
            'Backslash': 0x31, 'Semicolon': 0x33, 'Quote': 0x34, 'Backquote': 0x35,
            'Comma': 0x36, 'Period': 0x37, 'Slash': 0x38, 'CapsLock': 0x39,
            'F1': 0x3A, 'F2': 0x3B, 'F3': 0x3C, 'F4': 0x3D, 'F5': 0x3E, 'F6': 0x3F,
            'F7': 0x40, 'F8': 0x41, 'F9': 0x42, 'F10': 0x43, 'F11': 0x44, 'F12': 0x45,
            'F13': 0x68, 'F14': 0x69, 'F15': 0x6A, 'F16': 0x6B, 'F17': 0x6C, 'F18': 0x6D,
            'F19': 0x6E, 'F20': 0x6F, 'F21': 0x70, 'F22': 0x71, 'F23': 0x72, 'F24': 0x73,
            'PrintScreen': 0x46, 'ScrollLock': 0x47, 'Pause': 0x48, 'Insert': 0x49,
            'Home': 0x4A, 'PageUp': 0x4B, 'Delete': 0x4C, 'End': 0x4D, 'PageDown': 0x4E,
            'ArrowRight': 0x4F, 'ArrowLeft': 0x50, 'ArrowDown': 0x51, 'ArrowUp': 0x52
        };

        const FRIENDLY_KEY_NAMES = {
            0x28: 'Enter', 0x29: 'Esc', 0x2A: 'Backspace', 0x2B: 'Tab', 0x2C: 'Space',
            0x36: ',', 0x37: '.', 0x39: 'CapsLock',
            0x46: 'PrtScn', 0x47: 'ScrollLock', 0x48: 'Pause', 0x49: 'Insert',
            0x4A: 'Home', 0x4B: 'PageUp', 0x4C: 'Delete', 0x4D: 'End', 0x4E: 'PageDown',
            0x4F: 'Right', 0x50: 'Left', 0x51: 'Down', 0x52: 'Up'
        };

        function hexToHtmlColor(hexStr) {
            if (!hexStr) return '#00ff00';
            if (hexStr.startsWith('#')) return hexStr;
            if (hexStr.startsWith('0x') || hexStr.startsWith('0X')) {
                let h = hexStr.slice(2).padStart(6, '0');
                return '#' + h;
            }
            let num = parseInt(hexStr);
            if (!isNaN(num)) {
                return '#' + (num & 0xFFFFFF).toString(16).padStart(6, '0');
            }
            return '#00ff00';
        }

        function htmlColorToHex(htmlColor) {
            if (!htmlColor) return '0x00FF00';
            let clean = htmlColor.replace('#', '');
            return '0x' + clean.toUpperCase().padStart(6, '0');
        }

        function normalizeKeymapConfig() {
            if (!currentKeymap) currentKeymap = {};
            if (!currentKeymap.layers || !Array.isArray(currentKeymap.layers) || currentKeymap.layers.length === 0) {
                const legacyBindings = currentKeymap.bindings || [];
                currentKeymap.layers = [
                    { id: 0, name: '默认层', type: 0, timeout: 0, color: '0x00FF00', bindings: legacyBindings },
                    { id: 1, name: '层1', type: 2, timeout: 15, color: '0x06B6D4', bindings: [] },
                    { id: 2, name: '层2', type: 0, timeout: 0, color: '0xA855F7', bindings: [] },
                    { id: 3, name: '层3', type: 1, timeout: 0, color: '0xEAB308', bindings: [] },
                    { id: 4, name: '层4', type: 0, timeout: 0, color: '0xFFFFFF', bindings: [] }
                ];
            }
            while (currentKeymap.layers.length < 5) {
                const id = currentKeymap.layers.length;
                const defaultNames = ['默认层', '层1', '层2', '层3', '层4'];
                const defaultColors = ['0x00FF00', '0x06B6D4', '0xA855F7', '0xEAB308', '0xFFFFFF'];
                currentKeymap.layers.push({
                    id: id,
                    name: defaultNames[id] || (`层${id}`),
                    type: (id === 1 ? 2 : (id === 3 ? 1 : 0)),
                    timeout: (id === 1 ? 15 : 0),
                    color: defaultColors[id] || '0x00FF00',
                    bindings: []
                });
            }
            // Auto-upgrade legacy Consumer Tap (4) to Consumer Hold (5) for native pass-through
            currentKeymap.layers.forEach(l => {
                if (l.bindings && Array.isArray(l.bindings)) {
                    l.bindings.forEach(b => {
                        if (b.has_click && b.click_type === 4) b.click_type = 5;
                        if (b.has_long && b.long_type === 4) b.long_type = 5;
                        if (b.has_double && b.double_type === 4) b.double_type = 5;
                        if (b.click_mod === undefined) b.click_mod = 0;
                        if (b.click_key === undefined) b.click_key = 0;
                        if (b.click_cons === undefined) b.click_cons = 0;
                        if (b.long_mod === undefined) b.long_mod = 0;
                        if (b.long_key === undefined) b.long_key = 0;
                        if (b.long_cons === undefined) b.long_cons = 0;
                        if (b.double_mod === undefined) b.double_mod = 0;
                        if (b.double_key === undefined) b.double_key = 0;
                        if (b.double_cons === undefined) b.double_cons = 0;
                    });
                }
            });
        }

        function switchTab(id) {
            document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('active'));
            document.querySelectorAll('.tab-content').forEach(c => c.classList.remove('active'));
            if (event && event.target) event.target.classList.add('active');
            const targetEl = document.getElementById(id);
            if (targetEl) targetEl.classList.add('active');
            if (id === 'tab-ble') {
                refreshBleInfo();
            } else if (id === 'tab-logs') {
                refreshLogs();
            }
        }

        let updateCheckDone = false;
        let updateChecking = false;

        async function checkOnlineUpdate(currentVersion) {
            if (updateCheckDone || updateChecking || !currentVersion) return;
            const container = document.getElementById('update-checker');
            if (!container) return;
            
            updateChecking = true;
            try {
                const controller = new AbortController();
                const timeoutId = setTimeout(() => controller.abort(), 3500);
                
                const res = await fetch('https://cuicui-v5.github.io/RemoteMapper-ESP32/firmware/version.json?v=' + Date.now(), {
                    signal: controller.signal
                });
                clearTimeout(timeoutId);
                
                if (res.ok) {
                    updateCheckDone = true;
                    const remote = await res.json();
                    const remoteVer = (remote.version || '').trim();
                    const curVer = (currentVersion || '').trim();
                    
                    if (remoteVer && curVer && remoteVer.toLowerCase() !== curVer.toLowerCase()) {
                        const flashUrl = remote.flash_url || 'https://cuicui-v5.github.io/RemoteMapper-ESP32/flash.html';
                        const rawMsg = Array.isArray(remote.commit_message) ? remote.commit_message.join(' ').trim() : (remote.commit_message || '').trim();
                        const commitMsg = rawMsg.replace(/"/g, '&quot;').replace(/\n/g, ' ');
                        container.innerHTML = `
                            <a href="${flashUrl}" target="_blank" class="update-pill update-pill-new" title="最新发布版本: ${remoteVer}&#10;更新说明: ${commitMsg}&#10;点击在新标签页打开网页刷机平台一键升级">
                                <span>⚡ 发现新固件 (${remoteVer})</span>
                                <span style="text-decoration: underline; font-weight: 700;">一键刷机 ↗</span>
                            </a>
                        `;
                    } else {
                        container.innerHTML = `
                            <span class="update-pill update-pill-latest" title="当前固件已是最新构建版本 (${curVer})">
                                <span style="width: 6px; height: 6px; border-radius: 50%; background: #10b981; display: inline-block;"></span>
                                已是最新版
                            </span>
                        `;
                    }
                } else {
                    renderCheckUpdateManualBtn(container, currentVersion);
                }
            } catch (e) {
                renderCheckUpdateManualBtn(container, currentVersion);
            } finally {
                updateChecking = false;
            }
        }

        function renderCheckUpdateManualBtn(container, currentVersion) {
            if (!container) return;
            container.innerHTML = `
                <button class="update-pill update-pill-btn" onclick="updateCheckDone = false; checkOnlineUpdate('${currentVersion}');" title="点击检查是否有更新版本 (需电脑能够访问外网)">
                    🔍 检查更新
                </button>
            `;
        }

        async function fetchStatus() {
            try {
                const res = await fetch('/api/status');
                const d = await res.json();
                document.getElementById('top-status').innerHTML = `固件: ${d.version} | 运行: ${d.uptime_sec}s | IP: ${d.sta_ip}`;
                document.getElementById('stat-sta-ip').innerText = d.sta_ip;
                document.getElementById('stat-uptime').innerText = `${d.uptime_sec}s`;
                document.getElementById('stat-audio-frames').innerText = `${d.frames_decoded} 帧`;
                document.getElementById('stat-mem').innerText = `Heap: ${Math.round(d.free_heap/1024)}KB | PSRAM: ${Math.round(d.free_psram/1024/1024)}MB`;
                
                checkOnlineUpdate(d.version);

                await refreshBleInfo();

                const apBadgeEl = document.getElementById('stat-ap-badge');
                if (apBadgeEl && d.ap_ip) {
                    if (d.ap_running) {
                        apBadgeEl.innerText = `热点: ${d.ap_ip} (${d.ap_secured ? 'WPA2' : '开放'})`;
                        apBadgeEl.style.color = 'var(--text-muted)';
                    } else {
                        apBadgeEl.innerHTML = `<span style="color: #34d399;">🍃 热点已休眠(省电)</span>`;
                    }
                }

                const apStateBadge = document.getElementById('ap-state-badge');
                if (apStateBadge) {
                    if (d.ap_running) {
                        apStateBadge.innerText = '广播运行中';
                        apStateBadge.style.color = '#38bdf8';
                        apStateBadge.style.background = 'rgba(56,189,248,0.15)';
                        apStateBadge.style.borderColor = 'rgba(56,189,248,0.3)';
                    } else {
                        apStateBadge.innerText = '已自动休眠 (省电)';
                        apStateBadge.style.color = '#34d399';
                        apStateBadge.style.background = 'rgba(16,185,129,0.15)';
                        apStateBadge.style.borderColor = 'rgba(16,185,129,0.3)';
                    }
                }

                if (d.ap_pass !== undefined) {
                    const apInput = document.getElementById('ap-pass');
                    if (apInput && document.activeElement !== apInput) {
                        apInput.value = d.ap_pass;
                    }
                    const apBadge = document.getElementById('ap-badge');
                    if (apBadge) {
                        if (d.ap_secured) {
                            apBadge.innerText = 'WPA2 加密';
                            apBadge.style.color = '#34d399';
                            apBadge.style.borderColor = 'rgba(16,185,129,0.4)';
                            apBadge.style.background = 'rgba(16,185,129,0.15)';
                        } else {
                            apBadge.innerText = '开放热点';
                            apBadge.style.color = 'var(--accent-cyan)';
                            apBadge.style.borderColor = 'rgba(6,182,212,0.3)';
                            apBadge.style.background = 'rgba(6,182,212,0.15)';
                        }
                    }
                }
            } catch(e){}
        }

        async function fetchKeyTelemetry() {
            try {
                const res = await fetch('/api/keymap/telemetry');
                const t = await res.json();

                if (t.active_layer !== undefined && t.active_layer !== activeHardwareLayer) {
                    activeHardwareLayer = t.active_layer;
                    renderLayerTabs();
                }

                const curLayerObj = (currentKeymap && currentKeymap.layers) ? currentKeymap.layers[activeHardwareLayer] : null;
                const layerName = curLayerObj ? curLayerObj.name : (activeHardwareLayer === 0 ? '默认层' : `层${activeHardwareLayer}`);
                const layerColor = curLayerObj ? hexToHtmlColor(curLayerObj.color) : 'var(--accent-cyan)';
                const activeEl = document.getElementById('live-active-layer');
                if (activeEl) {
                    activeEl.innerText = layerName;
                    activeEl.style.color = layerColor;
                }

                if (t.source_vk && t.source_vk !== 0) {
                    const vk = t.source_vk;
                    const hexCode = '0x' + vk.toString(16).toUpperCase().padStart(2, '0');
                    const btnName = KEY_NAMES[vk] || `按键 ${hexCode}`;
                    
                    document.getElementById('live-key-code').innerText = hexCode;
                    document.getElementById('live-key-state').innerText = t.is_pressed ? '按下' : '松开';
                    document.getElementById('live-key-state').style.color = t.is_pressed ? 'var(--accent-cyan)' : 'var(--accent-green)';
                    document.getElementById('live-key-dur').innerText = `${t.duration_ms || 0} ms`;
                    document.getElementById('live-act-type').innerText = `TYPE_${t.action_type || 0}`;
                    document.getElementById('live-act-val').innerText = `Key: 0x${(t.key_code||0).toString(16)} Cons: 0x${(t.consumer_code||0).toString(16)}`;

                    let targetHex = hexCode;
                    if (vk === 0xFF) targetHex = '0x66';
                    if (vk === 0x4A) targetHex = '0x24';
                    if (vk === 0x65) targetHex = '0x5D';
                    if (vk === 0x35) targetHex = '0xC0';

                    const btnEl = document.getElementById(`btn-${targetHex}`);
                    if (btnEl) {
                        document.getElementById('live-key-name').innerText = btnName;
                        btnEl.classList.add('pressed');
                        
                        if (clearHighlightTimer) clearTimeout(clearHighlightTimer);
                        clearHighlightTimer = setTimeout(() => {
                            btnEl.classList.remove('pressed');
                        }, 250);
                    }
                }
            } catch(e){}
        }

        const FACTORY_KEYMAP = {
            0x66: { source_vk: 0x66, has_click: true, click_type: 1, click_mod: 4, click_key: 43, click_cons: 0, has_long: true, long_ms: 600, long_type: 4, long_mod: 0, long_key: 0, long_cons: 0x0032, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x04: { source_vk: 0x04, has_click: true, click_type: 7, click_mod: 64, click_key: 54, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x52: { source_vk: 0x52, has_click: true, click_type: 2, click_mod: 0, click_key: 82, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x51: { source_vk: 0x51, has_click: true, click_type: 2, click_mod: 0, click_key: 81, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x50: { source_vk: 0x50, has_click: true, click_type: 2, click_mod: 0, click_key: 80, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x4F: { source_vk: 0x4F, has_click: true, click_type: 2, click_mod: 0, click_key: 79, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x28: { source_vk: 0x28, has_click: true, click_type: 2, click_mod: 0, click_key: 40, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0xF1: { source_vk: 0xF1, has_click: true, click_type: 5, click_mod: 0, click_key: 0, click_cons: 0x0224, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x24: { source_vk: 0x24, has_click: true, click_type: 1, click_mod: 8, click_key: 7, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x5D: { source_vk: 0x5D, has_click: true, click_type: 1, click_mod: 0, click_key: 44, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x80: { source_vk: 0x80, has_click: true, click_type: 5, click_mod: 0, click_key: 0, click_cons: 0x00E9, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0x81: { source_vk: 0x81, has_click: true, click_type: 5, click_mod: 0, click_key: 0, click_cons: 0x00EA, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 },
            0xC0: { source_vk: 0xC0, has_click: true, click_type: 1, click_mod: 0, click_key: 65, click_cons: 0, has_long: false, long_ms: 600, long_type: 0, long_mod: 0, long_key: 0, long_cons: 0, has_double: false, double_ms: 250, double_type: 0, double_mod: 0, double_key: 0, double_cons: 0 }
        };

        function getActionSummaryText(type, mod, key, cons, target_layer, mac, entities, repeat_ms, macro_script) {
            if (type === 10) return '[继承默认层]';
            if (type === 11) return `[WOL唤醒: ${mac || '已配置'}]`;
            if (type === 12) return `[AHK宏: ${macro_script ? (macro_script.length > 24 ? macro_script.slice(0, 24) + '…' : macro_script) : '未配置'}]`;
            if (type === 12) {
                const script = (document.getElementById('macro-script-input') ? document.getElementById('macro-script-input').value : '').trim();
                display.innerHTML = `<span class="kbd-chip" style="border-color:var(--accent-cyan); color:var(--accent-cyan);">⌨️ AHK 宏: ${script ? escapeHaHtml(script.length > 32 ? script.slice(0, 32) + '…' : script) : '未配置'}</span>`;
                syncQuickKeySelect(0, 0, 0);
                return;
            }

            if (type === 17) {
                const list = Array.isArray(entities) ? entities : (entities ? String(entities).split(';').map(x => x.trim()).filter(Boolean) : []);
                return `[HA: ${list.length ? list.join(', ') : '未配置实体'}]`;
            }
            if (type === 9) {
                const tgt = target_layer || 0;
                let tgtName = tgt === 0 ? '默认层' : `层${tgt}`;
                if (currentKeymap && currentKeymap.layers && currentKeymap.layers[tgt]) {
                    tgtName = currentKeymap.layers[tgt].name || tgtName;
                }
                return `[切入: ${tgtName}]`;
            }
            if (type === 0 || (!key && !cons && !mod)) {
                if (type === 7) return '[语音长按]';
                if (type === 15) return '[语音切换]';
                return '未映射';
            }

            let parts = [];
            if (mod & 0x01) parts.push('Ctrl');
            if (mod & 0x10) parts.push('RCtrl');
            if (mod & 0x08) parts.push('Win');
            if (mod & 0x80) parts.push('RWin');
            if (mod & 0x04) parts.push('Alt');
            if (mod & 0x40) parts.push('RAlt');
            if (mod & 0x02) parts.push('Shift');
            if (mod & 0x20) parts.push('RShift');

            if (cons > 0) {
                const consMap = {
                    0x00E9: '音量+', 233: '音量+', 545: '音量+',
                    0x00EA: '音量-', 234: '音量-', 546: '音量-',
                    0x00E2: '静音',  226: '静音', 547: '静音',
                    0x00CD: '播放/暂停', 205: '播放/暂停', 516: '播放/暂停',
                    0x00B5: '下一曲', 181: '下一曲', 537: '下一曲',
                    0x00B6: '上一曲', 182: '上一曲', 538: '上一曲',
                    0x00B7: '停止',  183: '停止',
                    0x0032: '休眠',  50: '休眠', 530: '休眠',
                    0x0030: '电源',  48: '电源',
                    0x0224: '返回',  548: '返回', 558: '返回',
                    0x0223: '主页',  547: '主页', 557: '主页',
                    0x0225: '前进',  549: '前进',
                    0x0192: '计算器', 402: '计算器'
                };
                parts.push(consMap[cons] || `多媒体 0x${cons.toString(16).toUpperCase()}`);
            } else if (key > 0) {
                let name = FRIENDLY_KEY_NAMES[key];
                if (!name) {
                    for (let k in DOM_TO_HID) {
                        if (DOM_TO_HID[k] === key) {
                            name = k.replace('Key', '').replace('Digit', '').replace('Arrow', '');
                            break;
                        }
                    }
                }
                if (!name) name = `Key(0x${key.toString(16).toUpperCase()})`;
                parts.push(name);
            }
            const hotkeyStr = parts.join('+');
            if (type === 7) {
                return hotkeyStr ? `[语音长按: ${hotkeyStr}]` : '[语音长按]';
            }
            if (type === 15) {
                return hotkeyStr ? `[语音切换: ${hotkeyStr}]` : '[语音切换]';
            }
            if (type === 18) {
                return `[按住连发 ${repeat_ms || 100}ms: ${hotkeyStr || '未配置'}]`;
            }
            if (type === 19) {
                return `[切换连发 ${repeat_ms || 100}ms: ${hotkeyStr || '未配置'}]`;
            }
            return hotkeyStr;
        }

        function renderLayerTabs() {
            normalizeKeymapConfig();
            const container = document.getElementById('layer-nav-container');
            if (!container) return;

            const typeNames = ['永久层', '一次性层', '超时返回'];

            let html = '';
            currentKeymap.layers.forEach((l, idx) => {
                const isActive = (idx === currentEditingLayer);
                const isHwActive = (idx === activeHardwareLayer);
                const htmlColor = hexToHtmlColor(l.color);
                const typeText = (idx === 0) ? '默认层' : (l.type === 2 ? `${l.timeout || 15}s 超时` : (typeNames[l.type] || ''));
                const overrideCount = (idx === 0) ? l.bindings.length : (l.bindings ? l.bindings.filter(b => (b.has_click && b.click_type !== 10) || (b.has_long && b.long_type !== 10) || (b.has_double && b.double_type !== 10)).length : 0);
                const countBadge = (idx === 0) ? `${overrideCount} 基础键` : (overrideCount > 0 ? `${overrideCount} 键覆盖` : `全穿透`);

                html += `
                <div class="layer-tab-card ${isActive ? 'active' : ''} ${isHwActive ? 'hw-active' : ''}" onclick="switchEditingLayer(${idx})">
                    <div class="layer-tab-header">
                        <span class="layer-tab-title">
                            <span class="layer-color-dot" style="background-color:${htmlColor}; color:${htmlColor};"></span>
                            <span>${idx === 0 ? '默认层' : '层 ' + idx}</span>
                        </span>
                        <span class="layer-live-badge">运行中</span>
                    </div>
                    <div style="font-size:13px; font-weight:700; color:#fff; white-space:nowrap; overflow:hidden; text-overflow:ellipsis;">
                        ${l.name || (idx === 0 ? '默认层' : '层' + idx)}
                    </div>
                    <div style="display:flex; justify-content:space-between; align-items:center; margin-top:2px;">
                        <span class="layer-tab-desc">${typeText}</span>
                        <span style="font-size:10px; color:${overrideCount > 0 ? 'var(--accent-cyan)' : 'var(--text-muted)'}; font-weight:600;">${countBadge}</span>
                    </div>
                </div>`;
            });
            container.innerHTML = html;
        }

        function renderLayerCard() {
            normalizeKeymapConfig();
            const layer = currentKeymap.layers[currentEditingLayer];
            if (!layer) return;

            const nameInput = document.getElementById('layer-name-input');
            const typeSelect = document.getElementById('layer-type-select');
            const timeoutWrapper = document.getElementById('layer-timeout-wrapper');
            const timeoutInput = document.getElementById('layer-timeout-input');
            const colorPicker = document.getElementById('layer-color-picker');
            const clearBtn = document.getElementById('btn-clear-layer');
            const tipEl = document.getElementById('layer-status-tip');

            if (nameInput) {
                nameInput.value = layer.name || (currentEditingLayer === 0 ? '默认层' : `层${currentEditingLayer}`);
            }
            if (typeSelect) {
                typeSelect.value = layer.type || 0;
                typeSelect.disabled = (currentEditingLayer === 0);
            }
            if (timeoutWrapper && timeoutInput) {
                timeoutInput.value = layer.timeout || 15;
                timeoutWrapper.style.display = (currentEditingLayer !== 0 && layer.type === 2) ? 'flex' : 'none';
            }
            if (colorPicker) {
                colorPicker.value = hexToHtmlColor(layer.color);
            }
            if (clearBtn) {
                clearBtn.style.display = (currentEditingLayer === 0) ? 'none' : 'inline-block';
            }
            if (tipEl) {
                if (currentEditingLayer === 0) {
                    tipEl.innerHTML = '<b>默认层</b>：其他层未单独配置的按键会自动穿透继承默认层的映射。';
                } else {
                    tipEl.innerHTML = `<b>当前编辑：${layer.name || ('层' + currentEditingLayer)}</b>。高亮按键为本层独立覆盖，其余按键自动穿透继承默认层。`;
                }
            }
        }

        function switchEditingLayer(idx) {
            if (idx < 0 || idx >= 5) return;
            currentEditingLayer = idx;
            renderLayerTabs();
            renderLayerCard();
            updateRemoteVisualTooltips();
        }

        function onLayerNameChange(val) {
            normalizeKeymapConfig();
            const layer = currentKeymap.layers[currentEditingLayer];
            if (!layer) return;
            layer.name = val.trim() || (currentEditingLayer === 0 ? '默认层' : `层${currentEditingLayer}`);
            renderLayerTabs();
        }

        function onLayerTypeChange(val) {
            normalizeKeymapConfig();
            const layer = currentKeymap.layers[currentEditingLayer];
            if (!layer) return;
            layer.type = parseInt(val);
            const timeoutWrapper = document.getElementById('layer-timeout-wrapper');
            if (timeoutWrapper) {
                timeoutWrapper.style.display = (layer.type === 2 && currentEditingLayer !== 0) ? 'flex' : 'none';
            }
            renderLayerTabs();
        }

        function onLayerTimeoutChange(val) {
            normalizeKeymapConfig();
            const layer = currentKeymap.layers[currentEditingLayer];
            if (!layer) return;
            let sec = parseInt(val) || 15;
            if (sec < 3) sec = 3;
            if (sec > 300) sec = 300;
            layer.timeout = sec;
            const input = document.getElementById('layer-timeout-input');
            if (input) input.value = sec;
            renderLayerTabs();
        }

        function onLayerColorChange(hexColor) {
            normalizeKeymapConfig();
            const layer = currentKeymap.layers[currentEditingLayer];
            if (!layer) return;
            layer.color = htmlColorToHex(hexColor);
            const picker = document.getElementById('layer-color-picker');
            if (picker) picker.value = hexColor;
            renderLayerTabs();
        }

        async function saveAllLayers() {
            const ok = await saveKeymapToServer();
            if (ok) {
                showToast('层级配置已成功保存写入 Flash');
                renderLayerTabs();
                renderLayerCard();
                updateRemoteVisualTooltips();
            }
        }

        async function clearLayerOverrides(layerIdx) {
            if (layerIdx === 0) return;
            normalizeKeymapConfig();
            const layer = currentKeymap.layers[layerIdx];
            if (!layer) return;
            if (!confirm(`确定要清空【${layer.name}】的所有按键覆盖吗？\n清空后该层所有按键将穿透继承默认层。`)) return;
            layer.bindings = [];
            const ok = await saveKeymapToServer();
            if (ok) {
                showToast(`【${layer.name}】已恢复穿透继承默认层`);
                renderLayerTabs();
                renderLayerCard();
                updateRemoteVisualTooltips();
            }
        }

        async function saveKeymapToServer() {
            try {
                const res = await fetch('/api/keymap/save', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify(currentKeymap)
                });
                if (res.ok) {
                    return true;
                } else {
                    showToast('保存到硬件失败', true);
                    return false;
                }
            } catch(e) {
                showToast('保存请求出错: ' + e.message, true);
                return false;
            }
        }

        function updateRemoteVisualTooltips() {
            normalizeKeymapConfig();
            const vkList = [0x66, 0x04, 0x52, 0x51, 0x50, 0x4F, 0x28, 0xF1, 0x24, 0x5D, 0x80, 0x81, 0xC0];
            const curLayer = currentKeymap.layers[currentEditingLayer] || currentKeymap.layers[0];
            const layer0 = currentKeymap.layers[0];

            vkList.forEach(vk => {
                const hex = '0x' + vk.toString(16).toUpperCase().padStart(2, '0');
                const el = document.getElementById(`btn-${hex}`);
                if (!el) return;

                const b0 = (layer0.bindings && layer0.bindings.find(x => x.source_vk === vk)) || FACTORY_KEYMAP[vk];
                let bCur = (curLayer.bindings && curLayer.bindings.find(x => x.source_vk === vk)) || null;

                const isOverride = (currentEditingLayer > 0 && bCur && (
                    (bCur.has_click && bCur.click_type !== 10) ||
                    (bCur.has_long && bCur.long_type !== 10) ||
                    (bCur.has_double && bCur.double_type !== 10)
                ));

                if (isOverride) {
                    el.classList.add('layer-override-highlight');
                } else {
                    el.classList.remove('layer-override-highlight');
                }

                const effClickType = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_type : (b0 ? b0.click_type : 0);
                const effClickMod = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_mod : (b0 ? b0.click_mod : 0);
                const effClickKey = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_key : (b0 ? b0.click_key : 0);
                const effClickCons = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_cons : (b0 ? b0.click_cons : 0);
                const effClickLayer = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_layer : (b0 ? b0.click_layer : 0);
                const effClickMac = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_mac : (b0 ? b0.click_mac : '');
                const effClickEntities = (bCur && bCur.has_click && bCur.click_type !== 10) ? (bCur.click_entities || bCur.click_entity) : (b0 ? (b0.click_entities || b0.click_entity) : []);
                const effClickRepeatMs = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_repeat_ms : (b0 ? b0.click_repeat_ms : 100);
                const effClickMacro = (bCur && bCur.has_click && bCur.click_type !== 10) ? bCur.click_macro : (b0 ? b0.click_macro : '');

                let desc = `【${KEY_NAMES[vk] || hex}】`;
                if (currentEditingLayer > 0) {
                    desc += isOverride ? ` (本层覆盖)` : ` (继承默认层)`;
                }

                desc += `\n单击: ${getActionSummaryText(effClickType, effClickMod, effClickKey, effClickCons, effClickLayer, effClickMac, effClickEntities, effClickRepeatMs, effClickMacro)}`;

                const hasLong = (bCur && bCur.has_long && bCur.long_type !== 10) ? true : (b0 ? b0.has_long : false);
                if (hasLong) {
                    const lType = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_type : b0.long_type;
                    const lMod = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_mod : b0.long_mod;
                    const lKey = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_key : b0.long_key;
                    const lCons = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_cons : b0.long_cons;
                    const lLayer = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_layer : b0.long_layer;
                    const lMs = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_ms : b0.long_ms;
                    const lMac = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_mac : b0.long_mac;
                    const lEntities = (bCur && bCur.has_long && bCur.long_type !== 10) ? (bCur.long_entities || bCur.long_entity) : (b0.long_entities || b0.long_entity);
                    const lRepeatMs = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_repeat_ms : b0.long_repeat_ms;
                    const lMacro = (bCur && bCur.has_long && bCur.long_type !== 10) ? bCur.long_macro : b0.long_macro;
                    desc += `\n长按(${lMs || 600}ms): ${getActionSummaryText(lType, lMod, lKey, lCons, lLayer, lMac, lEntities, lRepeatMs, lMacro)}`;
                }

                const hasDouble = (bCur && bCur.has_double && bCur.double_type !== 10) ? true : (b0 ? b0.has_double : false);
                if (hasDouble) {
                    const dType = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_type : b0.double_type;
                    const dMod = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_mod : b0.double_mod;
                    const dKey = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_key : b0.double_key;
                    const dCons = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_cons : b0.double_cons;
                    const dLayer = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_layer : b0.double_layer;
                    const dMs = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_ms : b0.double_ms;
                    const dMac = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_mac : b0.double_mac;
                    const dEntities = (bCur && bCur.has_double && bCur.double_type !== 10) ? (bCur.double_entities || bCur.double_entity) : (b0.double_entities || b0.double_entity);
                    const dRepeatMs = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_repeat_ms : b0.double_repeat_ms;
                    const dMacro = (bCur && bCur.has_double && bCur.double_type !== 10) ? bCur.double_macro : b0.double_macro;
                    desc += `\n双击(${dMs || 250}ms): ${getActionSummaryText(dType, dMod, dKey, dCons, dLayer, dMac, dEntities, dRepeatMs, dMacro)}`;
                }

                el.title = desc;
            });
        }

        async function loadKeymap() {
            try {
                const res = await fetch('/api/keymap');
                currentKeymap = await res.json();
                normalizeKeymapConfig();
                renderLayerTabs();
                renderLayerCard();
                updateRemoteVisualTooltips();
            } catch(e){}
        }

        function parseHexOrDec(val) {
            if (typeof val === 'number') return val;
            if (!val) return 0;
            val = String(val).trim();
            if (val.startsWith('0x') || val.startsWith('0X')) {
                return parseInt(val, 16) || 0;
            }
            if (/^[0-9a-fA-F]+$/.test(val) && /[a-fA-F]/.test(val)) {
                return parseInt(val, 16) || 0;
            }
            return parseInt(val, 10) || 0;
        }

        function renderTargetLayerButtons() {
            const container = document.getElementById('layer-target-options');
            if (!container) return;
            normalizeKeymapConfig();
            let html = '';
            currentKeymap.layers.forEach((l, idx) => {
                const isSel = (idx === selectedTargetLayer);
                html += `
                <button type="button" class="target-layer-btn" data-layer="${idx}" 
                    style="padding:8px 6px; border-radius:10px; cursor:pointer; font-weight:700; font-size:12px; transition:all 0.15s; background:${isSel ? 'rgba(6,182,212,0.2)' : '#151d2a'}; border:2px solid ${isSel ? 'var(--accent-cyan)' : 'var(--border-color)'}; color:${isSel ? 'var(--accent-cyan)' : '#fff'}; display:flex; flex-direction:column; align-items:center; gap:2px;"
                    onclick="selectTargetLayer(${idx})">
                    <span>${idx === 0 ? '默认层' : '层 ' + idx}</span>
                    <span style="font-size:10px; color:var(--text-muted); font-weight:normal; max-width:70px; white-space:nowrap; overflow:hidden; text-overflow:ellipsis;">${l.name || ''}</span>
                </button>`;
            });
            container.innerHTML = html;
        }

        function selectTargetLayer(layerIdx) {
            selectedTargetLayer = layerIdx;
            renderTargetLayerButtons();
            renderTriggerView(9, 0, 0, 0);
        }

        function saveActiveTabToBinding() {
            if (!editingBinding) return;
            const mod = parseHexOrDec(document.getElementById('adv-mod').value);
            const code = parseHexOrDec(document.getElementById('adv-code').value);
            const mode = (currentSelectedMode === 17 || (currentSelectedMode === 11 && currentAdvSubTab === 'mqtt')) ? 17 :
                         (currentSelectedMode === 12 || (currentSelectedMode === 11 && currentAdvSubTab === 'macro')) ? 12 : currentSelectedMode;

            const longToggle = document.getElementById('toggle-enable-long');
            if (longToggle) editingBinding.has_long = longToggle.checked;
            const longSlider = document.getElementById('slider-long-ms');
            if (longSlider) editingBinding.long_ms = parseInt(longSlider.value) || 600;

            const doubleToggle = document.getElementById('toggle-enable-double');
            if (doubleToggle) editingBinding.has_double = doubleToggle.checked;
            const doubleSlider = document.getElementById('slider-double-ms');
            if (doubleSlider) editingBinding.double_ms = parseInt(doubleSlider.value) || 250;

            const wolMac = (document.getElementById('adv-wol-mac') ? document.getElementById('adv-wol-mac').value : '').trim();
            const haEntities = haEntitiesDraft.slice();
            const repeatMs = parseInt(document.getElementById('slider-repeat-ms') ? document.getElementById('slider-repeat-ms').value : '100', 10) || 100;
            const macroScript = (document.getElementById('macro-script-input') ? document.getElementById('macro-script-input').value : '');

            if (currentTriggerTab === 'click') {
                editingBinding.click_type = mode;
                if (mode === 9) {
                    editingBinding.click_layer = selectedTargetLayer;
                    editingBinding.click_key = 0; editingBinding.click_mod = 0; editingBinding.click_cons = 0;
                    editingBinding.has_click = true;
                } else if (mode === 10) {
                    editingBinding.click_key = 0; editingBinding.click_mod = 0; editingBinding.click_cons = 0;
                    editingBinding.has_click = true;
                } else if (mode === 11) {
                    editingBinding.click_mac = wolMac;
                    editingBinding.click_key = 0; editingBinding.click_mod = 0; editingBinding.click_cons = 0;
                    editingBinding.has_click = (wolMac.length >= 12);
                } else if (mode === 12) {
                    editingBinding.click_type = 12; editingBinding.click_macro = macroScript;
                    editingBinding.click_key = 0; editingBinding.click_mod = 0; editingBinding.click_cons = 0;
                    editingBinding.has_click = macroScript.trim().length > 0;
                } else if (mode === 17) {
                    editingBinding.click_type = 17; editingBinding.click_entities = haEntities; editingBinding.click_entity = haEntities[0] || ''; editingBinding.has_click = haEntities.length > 0;
                } else if (mode === 18 || mode === 19) {
                    editingBinding.click_repeat_ms = repeatMs;
                    if (code >= 500) {
                        editingBinding.click_cons = code; editingBinding.click_key = 0; editingBinding.click_mod = 0;
                    } else {
                        editingBinding.click_key = code; editingBinding.click_mod = mod; editingBinding.click_cons = 0;
                    }
                    editingBinding.has_click = (code > 0 || mod > 0);
                } else if (mode === 4 || mode === 5) {
                    editingBinding.click_type = 5;
                    editingBinding.click_cons = code;
                    editingBinding.click_key = 0; editingBinding.click_mod = 0;
                    editingBinding.has_click = (code > 0);
                } else {
                    editingBinding.click_key = code;
                    editingBinding.click_mod = mod;
                    editingBinding.click_cons = 0;
                    editingBinding.has_click = (mode !== 0 && (code > 0 || mod > 0));
                }
            } else if (currentTriggerTab === 'long') {
                editingBinding.long_type = (mode === 4 || mode === 5) ? 5 : mode;
                if (mode === 9) {
                    editingBinding.long_layer = selectedTargetLayer;
                    editingBinding.long_key = 0; editingBinding.long_mod = 0; editingBinding.long_cons = 0;
                } else if (mode === 10) {
                    editingBinding.long_key = 0; editingBinding.long_mod = 0; editingBinding.long_cons = 0;
                } else if (mode === 11) {
                    editingBinding.long_mac = wolMac;
                    editingBinding.long_key = 0; editingBinding.long_mod = 0; editingBinding.long_cons = 0;
                } else if (mode === 12) {
                    editingBinding.long_type = 12; editingBinding.long_macro = macroScript;
                    editingBinding.long_key = 0; editingBinding.long_mod = 0; editingBinding.long_cons = 0;
                } else if (mode === 17) {
                    editingBinding.long_type = 17; editingBinding.long_entities = haEntities; editingBinding.long_entity = haEntities[0] || '';
                } else if (mode === 18 || mode === 19) {
                    editingBinding.long_repeat_ms = repeatMs;
                    if (code >= 500) {
                        editingBinding.long_cons = code; editingBinding.long_key = 0; editingBinding.long_mod = 0;
                    } else {
                        editingBinding.long_key = code; editingBinding.long_mod = mod; editingBinding.long_cons = 0;
                    }
                } else if (mode === 4 || mode === 5) {
                    editingBinding.long_cons = code;
                    editingBinding.long_key = 0; editingBinding.long_mod = 0;
                } else {
                    editingBinding.long_key = code;
                    editingBinding.long_mod = mod;
                    editingBinding.long_cons = 0;
                }
            } else if (currentTriggerTab === 'double') {
                editingBinding.double_type = (mode === 4 || mode === 5) ? 5 : mode;
                if (mode === 9) {
                    editingBinding.double_layer = selectedTargetLayer;
                    editingBinding.double_key = 0; editingBinding.double_mod = 0; editingBinding.double_cons = 0;
                } else if (mode === 10) {
                    editingBinding.double_key = 0; editingBinding.double_mod = 0; editingBinding.double_cons = 0;
                } else if (mode === 11) {
                    editingBinding.double_mac = wolMac;
                    editingBinding.double_key = 0; editingBinding.double_mod = 0; editingBinding.double_cons = 0;
                } else if (mode === 12) {
                    editingBinding.double_type = 12; editingBinding.double_macro = macroScript;
                    editingBinding.double_key = 0; editingBinding.double_mod = 0; editingBinding.double_cons = 0;
                } else if (mode === 17) {
                    editingBinding.double_type = 17; editingBinding.double_entities = haEntities; editingBinding.double_entity = haEntities[0] || '';
                } else if (mode === 18 || mode === 19) {
                    editingBinding.double_repeat_ms = repeatMs;
                    if (code >= 500) {
                        editingBinding.double_cons = code; editingBinding.double_key = 0; editingBinding.double_mod = 0;
                    } else {
                        editingBinding.double_key = code; editingBinding.double_mod = mod; editingBinding.double_cons = 0;
                    }
                } else if (mode === 4 || mode === 5) {
                    editingBinding.double_cons = code;
                    editingBinding.double_key = 0; editingBinding.double_mod = 0;
                } else {
                    editingBinding.double_key = code;
                    editingBinding.double_mod = mod;
                    editingBinding.double_cons = 0;
                }
            }
        }

        function loadTriggerDataToUI(tab) {
            document.querySelectorAll('.trigger-tab-btn').forEach(b => b.classList.remove('active'));
            const activeBtn = document.getElementById(`tab-btn-${tab}`);
            if (activeBtn) activeBtn.classList.add('active');

            const longHeader = document.getElementById('long-press-header');
            const doubleHeader = document.getElementById('double-click-header');
            const actionLabel = document.getElementById('action-mode-label');

            let mode = 2, mod = 0, key = 0, cons = 0, target_layer = 1, mac = '', repeat_ms = 100, macro_script = '';

            if (tab === 'click') {
                longHeader.style.display = 'none';
                doubleHeader.style.display = 'none';
                actionLabel.innerText = '单击触发动作模式';
                mode = editingBinding.click_type !== undefined ? editingBinding.click_type : 2;
                mod = editingBinding.click_mod || 0;
                key = editingBinding.click_key || 0;
                cons = editingBinding.click_cons || 0;
                target_layer = editingBinding.click_layer !== undefined ? editingBinding.click_layer : (currentEditingLayer === 1 ? 0 : 1);
                mac = editingBinding.click_mac || '';
                repeat_ms = editingBinding.click_repeat_ms || 100;
                macro_script = editingBinding.click_macro || '';
            } else if (tab === 'long') {
                longHeader.style.display = 'block';
                doubleHeader.style.display = 'none';
                actionLabel.innerText = '长按触发动作模式';
                document.getElementById('toggle-enable-long').checked = !!editingBinding.has_long;
                document.getElementById('slider-long-ms').value = editingBinding.long_ms || 600;
                document.getElementById('label-long-ms').innerText = `${editingBinding.long_ms || 600}ms`;
                mode = editingBinding.long_type !== undefined ? editingBinding.long_type : 1;
                mod = editingBinding.long_mod || 0;
                key = editingBinding.long_key || 0;
                cons = editingBinding.long_cons || 0;
                target_layer = editingBinding.long_layer !== undefined ? editingBinding.long_layer : (currentEditingLayer === 1 ? 0 : 1);
                mac = editingBinding.long_mac || '';
                repeat_ms = editingBinding.long_repeat_ms || 100;
                macro_script = editingBinding.long_macro || '';
            } else if (tab === 'double') {
                longHeader.style.display = 'none';
                doubleHeader.style.display = 'block';
                actionLabel.innerText = '双击触发动作模式';
                document.getElementById('toggle-enable-double').checked = !!editingBinding.has_double;
                document.getElementById('slider-double-ms').value = editingBinding.double_ms || 250;
                document.getElementById('label-double-ms').innerText = `${editingBinding.double_ms || 250}ms`;
                mode = editingBinding.double_type !== undefined ? editingBinding.double_type : 1;
                mod = editingBinding.double_mod || 0;
                key = editingBinding.double_key || 0;
                cons = editingBinding.double_cons || 0;
                target_layer = editingBinding.double_layer !== undefined ? editingBinding.double_layer : (currentEditingLayer === 1 ? 0 : 1);
                mac = editingBinding.double_mac || '';
                repeat_ms = editingBinding.double_repeat_ms || 100;
                macro_script = editingBinding.double_macro || '';
            }

            const macInput = document.getElementById('adv-wol-mac');
            if (macInput) macInput.value = mac;
            const macroInput = document.getElementById('macro-script-input');
            if (macroInput) macroInput.value = macro_script;
            const repeatSlider = document.getElementById('slider-repeat-ms');
            if (repeatSlider) repeatSlider.value = repeat_ms;
            const repeatLabel = document.getElementById('label-repeat-ms');
            if (repeatLabel) repeatLabel.innerText = `${repeat_ms}ms`;

            selectedTargetLayer = target_layer;
            selectActionMode(mode, true);
            renderTriggerView(mode, mod, key, cons);
            renderTargetLayerButtons();
            if (mode === 1 || mode === 2 || mode === 7) {
                startKeyboardRecording();
            }
        }

        function switchTriggerTab(tab) {
            saveActiveTabToBinding();
            currentTriggerTab = tab;
            loadTriggerDataToUI(tab);
        }

        function selectActionMode(mode, skipRender = false) {
            if (mode === 17) { currentAdvSubTab = 'mqtt'; mode = 11; }
            else if (mode === 12) { currentAdvSubTab = 'macro'; mode = 11; }
            else if (mode === 11) { currentAdvSubTab = 'wol'; }
            if (mode === 4 || mode === 5) mode = 5;
            currentSelectedMode = mode;
            const inst = document.getElementById('recorder-instruction');
            const quickSelect = document.getElementById('quick-key-select');
            const recorderBox = document.getElementById('key-recorder-box');
            const repeatBox = document.getElementById('repeat-config-box');
            const advContainer = document.getElementById('adv-config-container');
            const layerBox = document.getElementById('layer-switch-config-box');
            const transBox = document.getElementById('layer-trans-config-box');
            const advActionBox = document.getElementById('adv-action-config-box');

            document.querySelectorAll('.mode-card').forEach(c => c.classList.remove('selected'));
            const cardId = (mode === 5) ? 'mode-card-5' : ((mode === 18 || mode === 19) ? 'mode-card-18' : `mode-card-${mode}`);
            const card = document.getElementById(cardId) || document.getElementById(`mode-card-${mode}`);
            if (card) card.classList.add('selected');

            if (mode === 9) {
                if (repeatBox) repeatBox.style.display = 'none';
                if (recorderBox) recorderBox.style.display = 'none';
                if (advContainer) advContainer.style.display = 'none';
                if (layerBox) layerBox.style.display = 'block';
                if (transBox) transBox.style.display = 'none';
                if (advActionBox) advActionBox.style.display = 'none';
                renderTargetLayerButtons();
            } else if (mode === 10) {
                if (repeatBox) repeatBox.style.display = 'none';
                if (recorderBox) recorderBox.style.display = 'none';
                if (advContainer) advContainer.style.display = 'none';
                if (layerBox) layerBox.style.display = 'none';
                if (transBox) transBox.style.display = 'block';
                if (advActionBox) advActionBox.style.display = 'none';
            } else if (mode === 11) {
                if (repeatBox) repeatBox.style.display = 'none';
                if (recorderBox) recorderBox.style.display = 'none';
                if (advContainer) advContainer.style.display = 'none';
                if (layerBox) layerBox.style.display = 'none';
                if (transBox) transBox.style.display = 'none';
                if (advActionBox) advActionBox.style.display = 'block';
                switchAdvSubTab(currentAdvSubTab === 'mqtt' ? 'mqtt' : (currentAdvSubTab === 'macro' ? 'macro' : 'wol'));
                if (!skipRender) renderTriggerView(currentSelectedMode, 0, 0, 0);
            } else {
                if (recorderBox) recorderBox.style.display = 'block';
                if (advContainer) advContainer.style.display = 'block';
                if (layerBox) layerBox.style.display = 'none';
                if (transBox) transBox.style.display = 'none';
                if (advActionBox) advActionBox.style.display = 'none';
                if (repeatBox) repeatBox.style.display = (mode === 18 || mode === 19) ? 'block' : 'none';

                let curMod = parseHexOrDec(document.getElementById('adv-mod').value) || 0;
                let curCode = parseHexOrDec(document.getElementById('adv-code').value) || 0;

                if (mode === 18 || mode === 19) {
                    setRepeatSubMode(mode, true);
                    if (inst) inst.innerHTML = (mode === 19) ?
                        '<b>连击（切换连发）</b>：按一下开始按设定间隔持续连发，再按一下停止。' :
                        '<b>连击（按住连发）</b>：按住遥控器按键期间按设定间隔持续连发，松开立即停止。';
                    if (!skipRender) renderTriggerView(mode, curMod, curCode, 0);
                    startKeyboardRecording();
                } else if (mode === 5 || mode === 4) {
                    if (inst) inst.innerHTML = '<b>多媒体控制</b>：控制电脑音量、播放暂停等（音量加减支持按住连续调节）';
                    let curCons = curCode >= 500 ? curCode : 545;
                    if (!skipRender) {
                        renderTriggerView(5, 0, 0, curCons);
                        if (quickSelect) quickSelect.value = `c:0:${curCons}`;
                    }
                } else if (mode === 1) {
                    if (inst) inst.innerHTML = '<b>单次点按模式</b>：无论按住多久都只触发一次（适合 Ctrl+C、Win+D 等组合快捷键）';
                    let curKey = (curCode > 0 && curCode < 500) ? curCode : ((curMod > 0) ? 0 : 0x28);
                    if (!skipRender) renderTriggerView(1, curMod, curKey, 0);
                    startKeyboardRecording();
                } else if (mode === 2) {
                    if (inst) inst.innerHTML = '<b>键盘直通模式</b>：像普通键盘一样按住多久生效多久（适合方向键、字母键、长按连续输入）';
                    let curKey = (curCode > 0 && curCode < 500) ? curCode : ((curMod > 0) ? 0 : 0x2C);
                    if (!skipRender) renderTriggerView(2, curMod, curKey, 0);
                    startKeyboardRecording();
                } else if (mode === 7 || mode === 15) {
                    if (inst) inst.innerHTML = (mode === 15) ?
                        '<b>语音按键快捷键（切换模式）</b>：按住遥控器语音键时模拟单击一次该按键唤醒录音，松开时再模拟单击一次结束录音并上屏（适配网易叭哥说/TypeLess）。' :
                        '<b>语音按键快捷键（长按模式）</b>：按住遥控器语音键时持续按住该快捷键，松开时释放（如微信输入法 Alt+, 或 Win+H）。';
                    let curKey = (curCode > 0 && curCode < 500) ? curCode : ((curMod > 0) ? 0 : 54);
                    if (!skipRender) renderTriggerView(mode, (curMod || curKey ? curMod : 64), curKey, 0);
                    startKeyboardRecording();
                }
            }
        }

        function setVoiceTriggerMode(type, skipRender = false) {
            currentSelectedMode = (type === 15) ? 15 : 7;
            const btnHold = document.getElementById('voice-btn-hold');
            const btnToggle = document.getElementById('voice-btn-toggle');
            const desc = document.getElementById('voice-submode-desc');
            const inst = document.getElementById('recorder-instruction');
            if (currentSelectedMode === 15) {
                if (btnHold) {
                    btnHold.style.background = 'transparent';
                    btnHold.style.color = 'var(--text-muted)';
                }
                if (btnToggle) {
                    btnToggle.style.background = '#10b981';
                    btnToggle.style.color = '#fff';
                }
                if (desc) desc.innerText = '按下时单击一次快捷键启动录音，松开时再单击一次完成上屏（适配网易叭哥说、TypeLess、Whisper）';
                if (inst) inst.innerHTML = '<b>语音按键快捷键（切换模式）</b>：按住遥控器语音键时模拟单击一次该按键唤醒录音，松开时再模拟单击一次结束录音并上屏（适配网易叭哥说/TypeLess）。';
            } else {
                if (btnHold) {
                    btnHold.style.background = '#3b82f6';
                    btnHold.style.color = '#fff';
                }
                if (btnToggle) {
                    btnToggle.style.background = 'transparent';
                    btnToggle.style.color = 'var(--text-muted)';
                }
                if (desc) desc.innerText = '按住时持续发送快捷键，松开时释放（适合微信语音输入、系统录音）';
                if (inst) inst.innerHTML = '<b>语音按键快捷键（长按模式）</b>：按住遥控器语音键时持续按住该快捷键，松开时释放（如微信输入法 Alt+, 或 Win+H）。';
            }
            if (editingBinding) {
                editingBinding.click_type = currentSelectedMode;
            }
            if (!skipRender) {
                const mod = parseHexOrDec(document.getElementById('adv-mod').value) || 0;
                const code = parseHexOrDec(document.getElementById('adv-code').value) || 0;
                renderTriggerView(currentSelectedMode, mod, code, 0);
            }
        }

        function setRepeatSubMode(type, skipRender = false) {
            currentSelectedMode = (type === 19) ? 19 : 18;
            const btnHold = document.getElementById('repeat-btn-hold');
            const btnToggle = document.getElementById('repeat-btn-toggle');
            const desc = document.getElementById('repeat-submode-desc');
            const inst = document.getElementById('recorder-instruction');
            if (currentSelectedMode === 19) {
                if (btnHold) { btnHold.style.background = 'transparent'; btnHold.style.color = 'var(--text-muted)'; }
                if (btnToggle) { btnToggle.style.background = '#10b981'; btnToggle.style.color = '#fff'; }
                if (desc) desc.innerText = '按一下开始持续连发，再按一下停止连发';
                if (inst) inst.innerHTML = '<b>连击（切换连发）</b>：按一下开始按设定间隔持续连发，再按一下停止。';
            } else {
                if (btnHold) { btnHold.style.background = '#3b82f6'; btnHold.style.color = '#fff'; }
                if (btnToggle) { btnToggle.style.background = 'transparent'; btnToggle.style.color = 'var(--text-muted)'; }
                if (desc) desc.innerText = '按住期间按设定间隔持续连发目标按键，松开立即停止';
                if (inst) inst.innerHTML = '<b>连击（按住连发）</b>：按住遥控器按键期间按设定间隔持续连发，松开立即停止。';
            }
            if (!skipRender) {
                const mod = parseHexOrDec(document.getElementById('adv-mod').value) || 0;
                const code = parseHexOrDec(document.getElementById('adv-code').value) || 0;
                renderTriggerView(currentSelectedMode, mod, code, 0);
            }
        }

        function onRepeatIntervalChange(val) {
            const label = document.getElementById('label-repeat-ms');
            if (label) label.innerText = `${val}ms`;
            saveActiveTabToBinding();
        }

        function insertMacroSnippet(snippet) {
            const ta = document.getElementById('macro-script-input');
            if (!ta) return;
            const start = ta.selectionStart || 0;
            const end = ta.selectionEnd || 0;
            const val = ta.value || '';
            ta.value = val.slice(0, start) + snippet + val.slice(end);
            ta.selectionStart = ta.selectionEnd = start + snippet.length;
            ta.focus();
            onMacroScriptChange();
        }

        function onMacroScriptChange() {
            saveActiveTabToBinding();
            renderTriggerView(12, 0, 0, 0);
        }

        function switchAdvSubTab(sub) {
            currentAdvSubTab = sub;
            if (currentSelectedMode === 11 || currentSelectedMode === 12 || currentSelectedMode === 17) {
                currentSelectedMode = (sub === 'mqtt') ? 17 : ((sub === 'macro') ? 12 : 11);
            }
            ['wol', 'macro', 'http', 'mqtt'].forEach(t => {
                const btn = document.getElementById(`adv-tab-${t}`);
                if (btn) {
                    if (t === sub) {
                        btn.classList.add('active');
                        btn.style.opacity = '1';
                    } else {
                        btn.classList.remove('active');
                        if (t !== 'wol' && t !== 'mqtt' && t !== 'macro') btn.style.opacity = '0.7';
                    }
                }
            });

            const wolPanel = document.getElementById('adv-panel-wol');
            const macroPanel = document.getElementById('adv-panel-macro');
            const haPanel = document.getElementById('adv-panel-ha');
            const phPanel = document.getElementById('adv-panel-placeholder');
            const phIcon = document.getElementById('adv-placeholder-icon');
            const phTitle = document.getElementById('adv-placeholder-title');
            const phDesc = document.getElementById('adv-placeholder-desc');

            if (sub === 'wol') {
                if (wolPanel) wolPanel.style.display = 'block';
                if (macroPanel) macroPanel.style.display = 'none';
                if (haPanel) haPanel.style.display = 'none';
                if (phPanel) phPanel.style.display = 'none';
            } else if (sub === 'macro') {
                if (wolPanel) wolPanel.style.display = 'none';
                if (macroPanel) macroPanel.style.display = 'block';
                if (haPanel) haPanel.style.display = 'none';
                if (phPanel) phPanel.style.display = 'none';
            } else if (sub === 'mqtt') {
                if (wolPanel) wolPanel.style.display = 'none';
                if (macroPanel) macroPanel.style.display = 'none';
                if (phPanel) phPanel.style.display = 'none';
                if (haPanel) haPanel.style.display = 'block';
                loadHaConfig();
            } else {
                if (wolPanel) wolPanel.style.display = 'none';
                if (macroPanel) macroPanel.style.display = 'none';
                if (haPanel) haPanel.style.display = 'none';
                if (phPanel) {
                    phPanel.style.display = 'block';
                    if (sub === 'http') {
                        phIcon.innerText = '🔗';
                        phTitle.innerText = 'HTTP Webhook 网络请求';
                        phDesc.innerText = '支持按键触发向局域网/互联网 REST API 发送 GET/POST 请求，后续固件推出。';
                    }
                }
            }
        }

        async function loadHaConfig() {
            let stored=[];
            if (editingBinding) {
                stored=currentTriggerTab==='click'?(editingBinding.click_entities||editingBinding.click_entity||[]):currentTriggerTab==='long'?(editingBinding.long_entities||editingBinding.long_entity||[]):(editingBinding.double_entities||editingBinding.double_entity||[]);
            }
            haEntitiesDraft=(Array.isArray(stored)?stored:String(stored).split(';')).map(x=>String(x).trim()).filter(Boolean);
            renderHaEntities();
            try {
                const c = await (await fetch('/api/ha')).json();
                document.getElementById('ha-url').value = c.url || '';
                const tok = document.getElementById('ha-token');
                if (tok) tok.placeholder = c.configured ? '已保存长期令牌（留空则保持不变）' : '长期访问令牌';
            } catch(e) {}
        }
        function renderHaEntities() {
            const host=document.getElementById('ha-entities'); if(!host) return;
            host.innerHTML=haEntitiesDraft.map((entity,index)=>`<div style="display:flex;align-items:center;gap:8px;padding:8px 10px;background:#090d16;border:1px solid var(--border-color);border-radius:8px"><span style="flex:1;min-width:0;overflow-wrap:anywhere;font-family:monospace;font-size:12px;color:var(--text-main)">${escapeHaHtml(entity)}</span><button type="button" class="btn btn-outline" onclick="removeHaEntity(${index})" aria-label="移除实体" style="padding:4px 9px;color:#f87171">移除</button></div>`).join('');
        }
        function escapeHaHtml(value) { return String(value).replace(/[&<>"']/g, ch => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[ch])); }
        function addHaEntity() {
            const input=document.getElementById('ha-new-entity'), hint=document.getElementById('ha-entity-hint');
            const entity=(input.value||'').trim();
            if(!/^((light|button)\.[A-Za-z0-9_]+)$/.test(entity)) { hint.innerText='请输入有效的 light.* 或 button.* 实体 ID'; hint.style.color='#f87171'; return; }
            if(haEntitiesDraft.includes(entity)) { hint.innerText='该实体已在绑定列表中'; hint.style.color='#f59e0b'; return; }
            haEntitiesDraft.push(entity); input.value=''; hint.innerText='已添加。修改后请保存层级配置。'; hint.style.color='var(--text-muted)'; renderHaEntities(); saveActiveTabToBinding(); renderTriggerView(17, 0, 0, 0);
        }
        function removeHaEntity(index) {
            haEntitiesDraft.splice(index,1); renderHaEntities(); saveActiveTabToBinding(); renderTriggerView(17, 0, 0, 0);
        }
        async function saveHaConfig() {
            const s=document.getElementById('ha-status'); s.innerText='连接中…';
            try { const r=await fetch('/api/ha',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({url:document.getElementById('ha-url').value,token:document.getElementById('ha-token').value})}); const d=await r.json(); s.innerText=d.message||'连接失败'; s.style.color=r.ok?'#34d399':'#f87171'; if(r.ok) document.getElementById('ha-token').value=''; }
            catch(e){s.innerText='请求失败：'+e.message;s.style.color='#f87171';}
        }

        function onWolMacChange() {
            const mac = (document.getElementById('adv-wol-mac') ? document.getElementById('adv-wol-mac').value : '').trim();
            if (editingBinding) {
                if (currentTriggerTab === 'click') {
                    editingBinding.click_mac = mac;
                    editingBinding.has_click = (mac.length >= 12);
                } else if (currentTriggerTab === 'long') {
                    editingBinding.long_mac = mac;
                } else if (currentTriggerTab === 'double') {
                    editingBinding.double_mac = mac;
                }
            }
            renderTriggerView(11, 0, 0, 0);
        }

        async function testSendWol() {
            const macInput = document.getElementById('adv-wol-mac');
            const mac = macInput ? macInput.value.trim() : '';
            const portInput = document.getElementById('adv-wol-port');
            const port = portInput ? (parseInt(portInput.value) || 9) : 9;

            if (!mac) {
                showToast('请先输入目标计算机 MAC 地址', true);
                if (macInput) macInput.focus();
                return;
            }

            showToast('正在发送 WOL 唤醒魔术包...');
            try {
                const res = await fetch('/api/wol/test', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ mac: mac, port: port })
                });
                const data = await res.json();
                if (res.ok && data.status === 'ok') {
                    showToast(data.message || 'WOL 唤醒包已成功广播发送！');
                } else {
                    showToast(data.message || 'WOL 发送失败，请检查 MAC 地址格式', true);
                }
            } catch (e) {
                showToast('发送请求失败: ' + e.message, true);
            }
        }

        function syncQuickKeySelect(mod, key, cons) {
            const sel = document.getElementById('quick-key-select');
            if (!sel) return;
            sel.value = '';
            for (let i = 0; i < sel.options.length; i++) {
                const val = sel.options[i].value;
                if (!val) continue;
                const p = val.split(':');
                const pMod = parseHexOrDec(p[1]);
                const pCode = parseHexOrDec(p[2]);
                if (p[0] === 'c' && cons > 0 && pCode === cons) {
                    sel.selectedIndex = i;
                    return;
                } else if (p[0] === 'm' && (!key || key === 0) && (!cons || cons === 0) && mod > 0 && pMod === mod) {
                    sel.selectedIndex = i;
                    return;
                } else if (p[0] === 'k' && key > 0 && (!cons || cons === 0) && pMod === (mod || 0) && pCode === key) {
                    sel.selectedIndex = i;
                    return;
                }
            }
        }

        function renderTriggerView(type, mod, key, cons) {
            const isVoice = (editingKey === 0x04 || editingKey === 0x3E);
            if (isVoice && currentEditingLayer === 0) {
                if (type !== 15) type = 7;
                cons = 0;
            } else if (type === 18 || type === 19) {
                if (cons > 0) { key = 0; mod = 0; }
            } else if (type === 4 || type === 5 || cons > 0) {
                type = 5;
                key = 0;
                mod = 0;
            } else if (type === 9 || type === 10 || type === 11 || type === 12 || type === 17) {
                key = 0;
                mod = 0;
                cons = 0;
            }

            currentSelectedMode = type;
            document.querySelectorAll('.mode-card').forEach(c => c.classList.remove('selected'));
            const cardId = (type === 4 || type === 5) ? 'mode-card-5' : ((type === 12 || type === 17) ? 'mode-card-11' : ((type === 18 || type === 19) ? 'mode-card-18' : `mode-card-${type}`));
            const card = document.getElementById(cardId) || document.getElementById(`mode-card-${type}`);
            if (card) card.classList.add('selected');

            if (document.activeElement !== document.getElementById('adv-mod')) {
                document.getElementById('adv-mod').value = '0x' + (mod || 0).toString(16).toUpperCase().padStart(2, '0');
            }
            if (document.activeElement !== document.getElementById('adv-code')) {
                const codeVal = (key || cons || 0);
                document.getElementById('adv-code').value = '0x' + codeVal.toString(16).toUpperCase().padStart(codeVal > 255 ? 4 : 2, '0');
            }

            const display = document.getElementById('recorded-badge-display');
            if (!display) return;

            if (type === 9) {
                const tgt = selectedTargetLayer || 0;
                let tgtName = tgt === 0 ? '默认层' : `层${tgt}`;
                if (currentKeymap && currentKeymap.layers && currentKeymap.layers[tgt]) {
                    tgtName = currentKeymap.layers[tgt].name || tgtName;
                }
                display.innerHTML = `<span class="kbd-chip" style="border-color:var(--accent-cyan); color:var(--accent-cyan);">切入 ${tgtName}</span>`;
                syncQuickKeySelect(0, 0, 0);
                return;
            }

            if (type === 10) {
                display.innerHTML = `<span class="kbd-chip" style="border-color:#93c5fd; color:#93c5fd;">继承默认层</span>`;
                syncQuickKeySelect(0, 0, 0);
                return;
            }

            if (type === 11) {
                let mac = '';
                const macInput = document.getElementById('adv-wol-mac');
                if (macInput && macInput.value) mac = macInput.value.trim();
                if (!mac && editingBinding) {
                    if (currentTriggerTab === 'click') mac = editingBinding.click_mac || '';
                    else if (currentTriggerTab === 'long') mac = editingBinding.long_mac || '';
                    else if (currentTriggerTab === 'double') mac = editingBinding.double_mac || '';
                }
                display.innerHTML = `<span class="kbd-chip" style="border-color:var(--accent-orange); color:var(--accent-orange);">🌐 WOL 唤醒: ${mac || '未配置MAC'}</span>`;
                syncQuickKeySelect(0, 0, 0);
                return;
            }

            if (type === 12) {
                const script = (document.getElementById('macro-script-input') ? document.getElementById('macro-script-input').value : '').trim();
                display.innerHTML = `<span class="kbd-chip" style="border-color:var(--accent-cyan); color:var(--accent-cyan);">⌨️ AHK 宏: ${script ? escapeHaHtml(script.length > 32 ? script.slice(0, 32) + '…' : script) : '未配置'}</span>`;
                syncQuickKeySelect(0, 0, 0);
                return;
            }

            if (type === 17) {
                let list = haEntitiesDraft.slice();
                if (!list.length && editingBinding) {
                    const stored = currentTriggerTab === 'click' ? (editingBinding.click_entities || editingBinding.click_entity || []) :
                                   currentTriggerTab === 'long' ? (editingBinding.long_entities || editingBinding.long_entity || []) :
                                   (editingBinding.double_entities || editingBinding.double_entity || []);
                    list = (Array.isArray(stored) ? stored : String(stored).split(';')).map(x => String(x).trim()).filter(Boolean);
                }
                display.innerHTML = `<span class="kbd-chip" style="border-color:var(--accent-cyan); color:var(--accent-cyan);">🏠 Home Assistant: ${list.length ? escapeHaHtml(list.join(', ')) : '未配置实体'}</span>`;
                syncQuickKeySelect(0, 0, 0);
                return;
            }

            if (type === 0 || (!key && !cons && !mod)) {
                display.innerHTML = '<span style="color: var(--text-muted); font-size: 14px; font-weight: normal;">未设置（敲击键盘录制，或在下方选择）</span>';
                syncQuickKeySelect(0, 0, 0);
                return;
            }

            let chips = [];
            if (mod & 0x01) chips.push('Ctrl');
            if (mod & 0x10) chips.push('RCtrl');
            if (mod & 0x08) chips.push('Win');
            if (mod & 0x80) chips.push('RWin');
            if (mod & 0x04) chips.push('Alt');
            if (mod & 0x40) chips.push('RAlt');
            if (mod & 0x02) chips.push('Shift');
            if (mod & 0x20) chips.push('RShift');

            if (cons > 0) {
                const consMap = {
                    0x00E9: '音量+', 233: '音量+', 545: '音量+',
                    0x00EA: '音量-', 234: '音量-', 546: '音量-',
                    0x00E2: '静音',  226: '静音', 547: '静音',
                    0x00CD: '播放/暂停', 205: '播放/暂停', 516: '播放/暂停',
                    0x00B5: '下一曲', 181: '下一曲', 537: '下一曲',
                    0x00B6: '上一曲', 182: '上一曲', 538: '上一曲',
                    0x00B7: '停止',  183: '停止',
                    0x0032: '休眠',  50: '休眠', 530: '休眠',
                    0x0030: '电源',  48: '电源',
                    0x0224: '返回',  548: '返回', 558: '返回',
                    0x0223: '主页',  547: '主页', 557: '主页',
                    0x0225: '前进',  549: '前进',
                    0x0192: '计算器', 402: '计算器'
                };
                chips.push(consMap[cons] || `多媒体 0x${cons.toString(16).toUpperCase()}`);
            } else if (key > 0) {
                let keyName = FRIENDLY_KEY_NAMES[key];
                if (!keyName) {
                    for (let k in DOM_TO_HID) {
                        if (DOM_TO_HID[k] === key) {
                            keyName = k.replace('Key', '').replace('Digit', '').replace('Arrow', '');
                            break;
                        }
                    }
                }
                if (!keyName) keyName = `Key(0x${key.toString(16).toUpperCase()})`;
                chips.push(keyName);
            }

            display.innerHTML = chips.map(c => `<span class="kbd-chip">${c}</span>`).join(' + ');
            syncQuickKeySelect(mod, key, cons);
        }

        function onToggleTriggerEnable(trigger) {
            if (!editingBinding) return;
            if (trigger === 'long') {
                editingBinding.has_long = document.getElementById('toggle-enable-long').checked;
                showToast(editingBinding.has_long ? '已启用长按动作' : '已关闭长按动作');
            } else if (trigger === 'double') {
                editingBinding.has_double = document.getElementById('toggle-enable-double').checked;
                showToast(editingBinding.has_double ? '已启用双击动作' : '已关闭双击动作');
            }
        }

        function onTimingSliderChange(trigger, val) {
            if (!editingBinding) return;
            if (trigger === 'long') {
                editingBinding.long_ms = parseInt(val);
                document.getElementById('label-long-ms').innerText = `${val}ms`;
            } else if (trigger === 'double') {
                editingBinding.double_ms = parseInt(val);
                document.getElementById('label-double-ms').innerText = `${val}ms`;
            }
        }

        async function openRemapModal(keyVk, keyName) {
            editingKey = keyVk;
            normalizeKeymapConfig();
            const curLayer = currentKeymap.layers[currentEditingLayer];
            const isVoice = (keyVk === 0x04 || keyVk === 0x3E);

            let searchVk = keyVk;
            if (keyVk === 0xFF) searchVk = 0x66;
            if (keyVk === 0x4A) searchVk = 0x24;
            if (keyVk === 0x65) searchVk = 0x5D;
            if (keyVk === 0x35) searchVk = 0xC0;
            if (keyVk === 0x3E) searchVk = 0x04;

            const found = curLayer.bindings && curLayer.bindings.find(x => x.source_vk === searchVk);
            if (found) {
                editingBinding = JSON.parse(JSON.stringify(found));
            } else if (currentEditingLayer === 0 && FACTORY_KEYMAP[searchVk]) {
                editingBinding = JSON.parse(JSON.stringify(FACTORY_KEYMAP[searchVk]));
            } else if (currentEditingLayer > 0) {
                // Default to transparent on Layer 1~4
                editingBinding = {
                    source_vk: searchVk,
                    has_click: true, click_type: 10, click_mod: 0, click_key: 0, click_cons: 0, click_layer: 0,
                    has_long: false, long_ms: 600, long_type: 10, long_mod: 0, long_key: 0, long_cons: 0, long_layer: 0,
                    has_double: false, double_ms: 250, double_type: 10, double_mod: 0, double_key: 0, double_cons: 0, double_layer: 0
                };
            } else {
                editingBinding = {
                    source_vk: searchVk,
                    has_click: true, click_type: 2, click_mod: 0, click_key: 0, click_cons: 0, click_layer: 0,
                    has_long: false, long_ms: 600, long_type: 1, long_mod: 0, long_key: 0, long_cons: 0, long_layer: 0,
                    has_double: false, double_ms: 250, double_type: 1, double_mod: 0, double_key: 0, double_cons: 0, double_layer: 0
                };
            }

            // Show / hide transparent mode card based on whether this is Layer 0
            const transCard = document.getElementById('mode-card-10');
            if (transCard) {
                transCard.style.display = (currentEditingLayer === 0) ? 'none' : 'block';
            }

            // Sync switches and sliders before tab loads
            const longToggle = document.getElementById('toggle-enable-long');
            if (longToggle) longToggle.checked = !!editingBinding.has_long;
            const longSlider = document.getElementById('slider-long-ms');
            if (longSlider) longSlider.value = editingBinding.long_ms || 600;
            const longLabel = document.getElementById('label-long-ms');
            if (longLabel) longLabel.innerText = `${editingBinding.long_ms || 600}ms`;

            const doubleToggle = document.getElementById('toggle-enable-double');
            if (doubleToggle) doubleToggle.checked = !!editingBinding.has_double;
            const doubleSlider = document.getElementById('slider-double-ms');
            if (doubleSlider) doubleSlider.value = editingBinding.double_ms || 250;
            const doubleLabel = document.getElementById('label-double-ms');
            if (doubleLabel) doubleLabel.innerText = `${editingBinding.double_ms || 250}ms`;

            const layerPrefix = currentEditingLayer === 0 ? '' : `【${curLayer.name || ('层' + currentEditingLayer)}】`;
            document.getElementById('modal-title').innerText = (isVoice && currentEditingLayer === 0) ? '设置语音键快捷键' : `${layerPrefix}设置 ${keyName} 映射`;
            document.getElementById('modal-vk-badge').innerText = '0x' + searchVk.toString(16).toUpperCase().padStart(2, '0');
            document.getElementById('quick-optgroup-media').style.display = (isVoice && currentEditingLayer === 0) ? 'none' : 'block';

            if (isVoice && currentEditingLayer === 0) {
                document.getElementById('trigger-tab-bar').style.display = 'none';
                document.getElementById('mode-selector-grid').style.display = 'none';
                document.getElementById('voice-mode-locked-card').style.display = 'block';
                document.getElementById('long-press-header').style.display = 'none';
                document.getElementById('double-click-header').style.display = 'none';
                document.getElementById('repeat-config-box').style.display = 'none';
                currentTriggerTab = 'click';
                const vMode = (editingBinding.click_type === 15) ? 15 : 7;
                setVoiceTriggerMode(vMode, true);
                let vMod = (editingBinding.click_mod !== undefined) ? editingBinding.click_mod : 0;
                let vKey = (editingBinding.click_key !== undefined) ? editingBinding.click_key : 0;
                if (editingBinding.click_mod === undefined && editingBinding.click_key === undefined) {
                    vMod = 64;
                    vKey = 54;
                }
                renderTriggerView(vMode, vMod, vKey, 0);
            } else {
                document.getElementById('trigger-tab-bar').style.display = 'flex';
                document.getElementById('mode-selector-grid').style.display = 'grid';
                document.getElementById('voice-mode-locked-card').style.display = 'none';
                currentTriggerTab = 'click';
                loadTriggerDataToUI('click');
            }

            document.getElementById('remap-modal').style.display = 'flex';
        }

        function closeRemapModal() {
            document.getElementById('remap-modal').style.display = 'none';
        }

        function onQuickKeySelect(val) {
            if (!val) return;
            const parts = val.split(':');
            const prefix = parts[0];
            const mod = parseHexOrDec(parts[1]);
            const code = parseHexOrDec(parts[2]);
            const isVoice = (editingKey === 0x04 || editingKey === 0x3E);

            if (prefix === 'c') {
                if (isVoice && currentEditingLayer === 0) {
                    showToast('语音键专用于语音录音与呼出快捷键，不可设为多媒体键', true);
                    document.getElementById('quick-key-select').value = '';
                    return;
                }
                if (currentSelectedMode === 18 || currentSelectedMode === 19) {
                    renderTriggerView(currentSelectedMode, 0, 0, code);
                } else {
                    selectActionMode(5);
                    renderTriggerView(5, 0, 0, code);
                }
            } else if (prefix === 'm') {
                if (currentSelectedMode === 4 || currentSelectedMode === 5 || currentSelectedMode === 9 || currentSelectedMode === 10 || currentSelectedMode === 11 || currentSelectedMode === 12 || currentSelectedMode === 17) selectActionMode(2);
                renderTriggerView(currentSelectedMode, mod, 0, 0);
            } else if (prefix === 'k') {
                if (currentSelectedMode === 4 || currentSelectedMode === 5 || currentSelectedMode === 9 || currentSelectedMode === 10 || currentSelectedMode === 11 || currentSelectedMode === 12 || currentSelectedMode === 17) selectActionMode(2);
                renderTriggerView(currentSelectedMode, mod, code, 0);
            }
        }

        function onAdvInputChanged() {
            const mod = parseHexOrDec(document.getElementById('adv-mod').value);
            const code = parseHexOrDec(document.getElementById('adv-code').value);
            const isVoice = (editingKey === 0x04 || editingKey === 0x3E);

            if (isVoice && currentEditingLayer === 0) {
                renderTriggerView(currentSelectedMode, mod, code, 0);
            } else if (currentSelectedMode === 18 || currentSelectedMode === 19) {
                if (code >= 500) renderTriggerView(currentSelectedMode, 0, 0, code);
                else renderTriggerView(currentSelectedMode, mod, code, 0);
            } else if (currentSelectedMode === 4 || currentSelectedMode === 5 || code >= 500) {
                renderTriggerView(5, 0, 0, code);
            } else if (currentSelectedMode === 9 || currentSelectedMode === 10 || currentSelectedMode === 11 || currentSelectedMode === 12 || currentSelectedMode === 17) {
                renderTriggerView(currentSelectedMode, 0, 0, 0);
            } else {
                renderTriggerView(currentSelectedMode, mod, code, 0);
            }
        }

        function startKeyboardRecording() {
            const box = document.getElementById('key-recorder-box');
            if (box) {
                box.focus();
                box.classList.add('recording');
            }
        }

        // Global Keyboard Event Capturer for Ultra-Intuitive Remapping
        window.addEventListener('keydown', function(e) {
            const modal = document.getElementById('remap-modal');
            if (modal.style.display !== 'flex') return;

            // If user is in layer switch, transparent, or advanced extension mode, ignore keypresses
            if (currentSelectedMode === 9 || currentSelectedMode === 10 || currentSelectedMode === 11 || currentSelectedMode === 12 || currentSelectedMode === 17) return;

            // If user is typing in advanced numeric inputs or macro textarea, let it through
            if (e.target.tagName === 'INPUT' || e.target.tagName === 'SELECT' || e.target.tagName === 'TEXTAREA') return;

            e.preventDefault();
            e.stopPropagation();

            // Ignore standalone modifier presses (wait for actual key)
            if (['Control', 'Alt', 'Shift', 'Meta'].includes(e.key)) return;

            let mod = 0;
            if (e.ctrlKey) mod |= 0x01; // LCTRL
            if (e.shiftKey) mod |= 0x02; // LSHIFT
            if (e.altKey) mod |= 0x04; // LALT
            if (e.metaKey) mod |= 0x08; // LGUI (Win)

            const hidCode = DOM_TO_HID[e.code] || 0;
            const isVoice = (editingKey === 0x04 || editingKey === 0x3E);

            if (hidCode > 0) {
                if (!(isVoice && currentEditingLayer === 0) && currentSelectedMode === 4) {
                    selectActionMode(2); // Auto switch from media to hold on keyboard input
                }
                renderTriggerView(currentSelectedMode, mod, hidCode, 0);
            }
        });

        function clearCurrentKeyBinding() {
            if (currentTriggerTab === 'click') {
                if (currentEditingLayer > 0) {
                    // Set to transparent
                    selectActionMode(10);
                    renderTriggerView(10, 0, 0, 0);
                    if (editingBinding) {
                        editingBinding.click_type = 10;
                        editingBinding.has_click = true;
                    }
                    showToast('已将单击设置为继承默认层');
                } else {
                    renderTriggerView(0, 0, 0, 0);
                    if (editingBinding) editingBinding.has_click = false;
                    showToast('已清空单击动作配置');
                }
            } else if (currentTriggerTab === 'long') {
                document.getElementById('toggle-enable-long').checked = false;
                if (editingBinding) editingBinding.has_long = false;
                renderTriggerView(0, 0, 0, 0);
                showToast('已关闭长按动作配置');
            } else if (currentTriggerTab === 'double') {
                document.getElementById('toggle-enable-double').checked = false;
                if (editingBinding) editingBinding.has_double = false;
                renderTriggerView(0, 0, 0, 0);
                showToast('已关闭双击动作配置');
            }
            document.getElementById('quick-key-select').value = '';
        }

        async function saveRemapConfig() {
            saveActiveTabToBinding();
            normalizeKeymapConfig();
            const curLayer = currentKeymap.layers[currentEditingLayer];
            if (!curLayer.bindings) curLayer.bindings = [];

            const isVoice = (editingKey === 0x04 || editingKey === 0x3E);
            if (isVoice && currentEditingLayer === 0) {
                editingBinding.source_vk = 0x04;
                editingBinding.has_click = true;
                editingBinding.click_type = (currentSelectedMode === 15) ? 15 : 7;
                editingBinding.has_long = false;
                editingBinding.has_double = false;
            }

            // Sparse storage cleanup: if on Layer 1~4 and binding is completely transparent or disabled, remove it
            let isAllTransparent = false;
            if (currentEditingLayer > 0) {
                isAllTransparent = 
                    (!editingBinding.has_click || editingBinding.click_type === 10 || editingBinding.click_type === 0) &&
                    (!editingBinding.has_long || editingBinding.long_type === 10 || editingBinding.long_type === 0) &&
                    (!editingBinding.has_double || editingBinding.double_type === 10 || editingBinding.double_type === 0);
            }

            const idx = curLayer.bindings.findIndex(x => x.source_vk === editingBinding.source_vk);
            if (isAllTransparent) {
                if (idx >= 0) curLayer.bindings.splice(idx, 1);
            } else {
                if (idx >= 0) {
                    curLayer.bindings[idx] = editingBinding;
                } else {
                    curLayer.bindings.push(editingBinding);
                }
            }

            const ok = await saveKeymapToServer();
            if (ok) {
                closeRemapModal();
                showToast(`按键映射已保存至【${curLayer.name || (currentEditingLayer === 0 ? '默认层' : '层' + currentEditingLayer)}】`);
                renderLayerTabs();
                updateRemoteVisualTooltips();
            }
        }

        async function resetAllKeymaps() {
            if (!confirm('确定要将所有层级的按键映射与属性恢复为默认值吗？')) return;
            await fetch('/api/keymap/reset', { method: 'POST' });
            await loadKeymap();
            showToast('已恢复出厂默认层级映射');
        }

        async function refreshBleInfo() {
            try {
                const res = await fetch('/api/ble/info');
                const d = await res.json();
                
                // Update top/side status
                const statBleState = document.getElementById('stat-ble-state');
                const statBleName = document.getElementById('stat-ble-name');
                const statBleBat = document.getElementById('stat-ble-bat');
                if (statBleState && statBleName) {
                    if (d.connected) {
                        statBleState.innerText = '已连接';
                        statBleState.style.color = 'var(--accent-green)';
                        statBleName.innerText = d.name || '小米蓝牙语音遥控器';
                        if (statBleBat) {
                            if (d.battery_pct !== undefined && d.battery_pct >= 0) {
                                const isLow = (d.battery_pct <= 15);
                                statBleBat.innerHTML = `${isLow ? '🪫' : '🔋'} ${d.battery_pct}%`;
                                statBleBat.style.color = isLow ? '#f87171' : 'var(--accent-green)';
                                statBleBat.title = isLow ? '低电量警示 (板载LED白闪提醒)' : '电量正常';
                            } else {
                                statBleBat.innerText = '🔋 --';
                                statBleBat.style.color = 'var(--text-muted)';
                            }
                        }
                    } else {
                        statBleState.innerText = '扫描重连中...';
                        statBleState.style.color = 'var(--accent-orange)';
                        statBleName.innerText = (d.bound_mac && d.bound_mac.length > 0) ? `已绑定: ${d.bound_mac}` : '未绑定遥控器';
                        if (statBleBat) statBleBat.innerText = '';
                    }
                }

                // Update Bluetooth Tab details
                const connStateEl = document.getElementById('ble-detail-conn-state');
                const connDevEl = document.getElementById('ble-detail-conn-device');
                const batPctEl = document.getElementById('ble-detail-bat-pct');
                const batTipEl = document.getElementById('ble-detail-bat-tip');
                const boundInfoEl = document.getElementById('ble-detail-bound-info');
                const boundMacEl = document.getElementById('ble-detail-bound-mac');
                if (connStateEl) {
                    if (d.connected) {
                        connStateEl.innerText = '已建立物理连接 (在线)';
                        connStateEl.style.color = 'var(--accent-green)';
                        connDevEl.innerText = `${d.name || '小米蓝牙语音遥控器'} (${d.mac})`;
                    } else {
                        connStateEl.innerText = '未连接 (等待遥控器唤醒广播)';
                        connStateEl.style.color = 'var(--accent-orange)';
                        connDevEl.innerText = '无活动物理连接';
                    }
                }
                if (batPctEl && batTipEl) {
                    if (d.connected) {
                        if (d.battery_pct !== undefined && d.battery_pct >= 0) {
                            const isLow = (d.battery_pct <= 15);
                            batPctEl.innerHTML = `${isLow ? '🪫' : '🔋'} ${d.battery_pct}%`;
                            batPctEl.style.color = isLow ? '#f87171' : 'var(--accent-green)';
                            batTipEl.innerText = isLow ? '低电量警告：请及时更换 7 号电池 (板载LED正闪烁白光提示)' : '电池状态良好，供电充足';
                            batTipEl.style.color = isLow ? '#fca5a5' : 'var(--text-muted)';
                        } else {
                            batPctEl.innerText = '读取中...';
                            batPctEl.style.color = 'var(--text-muted)';
                            batTipEl.innerText = '等待遥控器响应电量服务特征 (0x2A19)';
                            batTipEl.style.color = 'var(--text-muted)';
                        }
                    } else {
                        batPctEl.innerText = '未连接';
                        batPctEl.style.color = 'var(--text-muted)';
                        batTipEl.innerText = '设备离线时无法读取电量';
                        batTipEl.style.color = 'var(--text-muted)';
                    }
                }
                if (boundInfoEl) {
                    if (d.bound_mac && d.bound_mac.length > 0) {
                        boundInfoEl.innerText = d.bound_name || '已绑定遥控器';
                        boundInfoEl.style.color = 'var(--accent-cyan)';
                        boundMacEl.innerText = `MAC: ${d.bound_mac} (已固化，仅响应此遥控器)`;
                    } else {
                        boundInfoEl.innerText = '未绑定任何遥控器';
                        boundInfoEl.style.color = 'var(--text-muted)';
                        boundMacEl.innerText = '自由配对模式：按下遥控器组合键将自动配对并绑定';
                    }
                }
            } catch (e) {}
        }

        async function unpairBleDevice() {
            if (!confirm('确定要清空已保存的蓝牙遥控器配对信息吗？\n\n清空后将解除与当前遥控器的专属绑定，ESP32 将恢复为自由配对模式，允许重新配对任意小米遥控器。')) return;
            try {
                const res = await fetch('/api/ble/unpair', { method: 'POST' });
                const d = await res.json();
                showToast('蓝牙配对信息已成功清空，已恢复自由配对状态！');
                await refreshBleInfo();
                refreshLogs();
            } catch (e) {
                showToast('清空配对信息失败: ' + e);
            }
        }

        async function reconnectBle() {
            try {
                await fetch('/api/ble/reconnect', { method: 'POST' });
                showToast('已触发重新扫描与连接');
                await refreshBleInfo();
                refreshLogs();
            } catch (e) {
                showToast('操作失败: ' + e);
            }
        }

        async function scanBleDevices() {
            const container = document.getElementById('ble-dev-list');
            const scanBtn = document.getElementById('btn-ble-scan');
            if (scanBtn) {
                scanBtn.disabled = true;
                scanBtn.innerText = '正在扫描...';
            }
            container.innerHTML = '<div style="color:var(--text-muted);">正在检索周围蓝牙广播信号...</div>';
            try {
                const res = await fetch('/api/ble/scan');
                const d = await res.json();
                if (!d.devices || d.devices.length === 0) {
                    container.innerHTML = '<div style="color:var(--text-muted); padding:12px; background:#090d16; border-radius:8px;">未发现附近活跃广播的蓝牙设备。<br><small style="color:var(--text-muted); margin-top:4px; display:block;">提示：遥控器休眠时不会发送广播，请按住遥控器「主页键 + 菜单键」或按任意键唤醒广播后重新点击扫描。</small></div>';
                    return;
                }

                // Get current bound mac
                let curBoundMac = '';
                try {
                    const infoRes = await fetch('/api/ble/info');
                    const infoData = await infoRes.json();
                    curBoundMac = (infoData.bound_mac || '').toLowerCase();
                } catch(e) {}

                let html = '<div style="display:grid; gap:10px;">';
                d.devices.forEach(dev => {
                    const isBound = curBoundMac.length > 0 && dev.mac.toLowerCase() === curBoundMac;
                    const safeName = (dev.name || 'Unnamed BLE Device').replace(/'/g, "\\'").replace(/"/g, "&quot;");
                    html += `<div style="display:flex; justify-content:space-between; align-items:center; background:#0b0f17; padding:12px; border-radius:8px; border:1px solid ${isBound ? 'var(--accent-cyan)' : '#243247'};">
                        <div>
                            <b>${dev.name}</b> ${isBound ? '<span class="badge" style="background:rgba(6,182,212,0.2); color:var(--accent-cyan); margin-left:6px;">当前绑定</span>' : ''}
                            <div style="font-size:12px; color:var(--text-muted); font-family:monospace; margin-top:2px;">
                                ${dev.mac} | RSSI: ${dev.rssi}dBm | 类型: ${dev.type === 0 ? 'Public' : 'Random'}
                            </div>
                        </div>
                        <button class="btn ${isBound ? 'btn-outline' : ''}" style="padding:6px 14px; font-size:12px;" onclick="connectMac('${dev.mac}', '${safeName}', ${dev.type}, this)">${isBound ? '重新连接' : '连接并绑定'}</button>
                    </div>`;
                });
                html += '</div>';
                container.innerHTML = html;
            } catch(e) {
                container.innerText = '扫描出错: ' + e;
            } finally {
                if (scanBtn) {
                    scanBtn.disabled = false;
                    scanBtn.innerText = '扫描蓝牙设备';
                }
            }
        }

        async function connectMac(mac, name, type, btnEl) {
            if (btnEl) {
                btnEl.disabled = true;
                btnEl.innerText = '正在连接...';
            }
            showToast(`正在发起连接至 ${name || mac}...`);
            try {
                const res = await fetch('/api/ble/connect', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ mac: mac, name: name, type: type })
                });
                const d = await res.json();
                if (d.status === 'ok') {
                    showToast(`已成功锁定并下发连接指令！已将【${name || mac}】保存为绑定遥控器。`);
                } else {
                    showToast('连接指令下发失败: ' + (d.error || '未知错误'));
                }
            } catch (e) {
                showToast('请求发生错误: ' + e);
            } finally {
                setTimeout(refreshBleInfo, 500);
                setTimeout(refreshLogs, 500);
                if (btnEl) {
                    btnEl.disabled = false;
                    btnEl.innerText = '连接并绑定';
                }
            }
        }

        async function scanWifiNetworks() {
            const list = document.getElementById('wifi-scan-list');
            list.innerHTML = '正在搜索周围 2.4GHz Wi-Fi 网络...';
            try {
                const res = await fetch('/api/wifi/scan');
                const d = await res.json();
                if (!d.networks || d.networks.length === 0) {
                    list.innerHTML = '未扫描到无线网络';
                    return;
                }
                let html = '<div style="display:flex; flex-wrap:wrap; gap:8px; margin-top:8px;">';
                d.networks.forEach(net => {
                    if (net.ssid) {
                        html += `<button class="btn btn-outline" style="font-size:12px; padding:6px 12px;" onclick="selectWifi('${net.ssid}')">${net.ssid} (${net.rssi}dBm)</button>`;
                    }
                });
                html += '</div>';
                list.innerHTML = html;
            } catch(e){ list.innerText = '搜索出错: ' + e; }
        }

        function selectWifi(ssid) {
            document.getElementById('wifi-ssid').value = ssid;
            document.getElementById('wifi-pass').focus();
        }

        let s_logsPaused = false;
        let s_lastLogsText = '';

        async function copyTextToClipboard(text) {
            if (navigator.clipboard && window.isSecureContext) {
                try {
                    await navigator.clipboard.writeText(text);
                    return true;
                } catch (_) {}
            }
            const ta = document.createElement('textarea');
            ta.value = text;
            ta.setAttribute('readonly', '');
            ta.style.position = 'fixed';
            ta.style.top = '-9999px';
            ta.style.left = '-9999px';
            document.body.appendChild(ta);
            ta.select();
            ta.setSelectionRange(0, text.length);
            let ok = false;
            try { ok = document.execCommand('copy'); } catch (_) { ok = false; }
            document.body.removeChild(ta);
            return ok;
        }

        function toggleLogPause() {
            s_logsPaused = !s_logsPaused;
            const btn = document.getElementById('btn-log-pause');
            if (btn) {
                btn.innerText = s_logsPaused ? '▶️ 继续刷新' : '⏸️ 暂停刷新';
                btn.style.borderColor = s_logsPaused ? '#f59e0b' : '';
                btn.style.color = s_logsPaused ? '#fbbf24' : '';
            }
            showToast(s_logsPaused ? '已暂停自动刷新，可放心划选或复制日志' : '已恢复日志自动刷新');
            if (!s_logsPaused) refreshLogs(true);
        }

        async function copyLogs() {
            const terminal = document.getElementById('log-terminal');
            const text = s_lastLogsText || (terminal ? terminal.innerText : '');
            if (!text || text === '正在加载运行日志...') {
                showToast('暂无日志可复制');
                return;
            }
            const ok = await copyTextToClipboard(text);
            if (ok) {
                const lines = text.split('\n').length;
                showToast(`已复制 ${lines} 行日志到剪贴板`);
            } else {
                showToast('复制失败，可先点「暂停刷新」后手动全选复制');
            }
        }

        async function refreshLogs(force = false) {
            if (s_logsPaused && !force) return;
            try {
                const terminal = document.getElementById('log-terminal');
                if (!force && terminal) {
                    const sel = window.getSelection();
                    if (sel && !sel.isCollapsed && sel.anchorNode && terminal.contains(sel.anchorNode)) {
                        return; // Preserve user's active text selection
                    }
                }
                const res = await fetch('/api/logs');
                const d = await res.json();
                const logs = Array.isArray(d.logs) ? d.logs : [];
                const nextText = logs.join('\n');
                const countEl = document.getElementById('log-count');
                if (countEl) countEl.innerText = `(${logs.length} 条)`;
                if (terminal && nextText !== s_lastLogsText) {
                    const wasNearBottom = (terminal.scrollHeight - terminal.scrollTop - terminal.clientHeight) < 40;
                    s_lastLogsText = nextText;
                    terminal.innerText = nextText;
                    if (wasNearBottom || force) {
                        terminal.scrollTop = terminal.scrollHeight;
                    }
                }
            } catch(e){}
        }

        async function clearLogs() {
            await fetch('/api/logs/clear', { method: 'POST' });
            s_lastLogsText = '';
            refreshLogs(true);
        }

        async function saveWifi() {
            const ssid = document.getElementById('wifi-ssid').value.trim();
            const pass = document.getElementById('wifi-pass').value;
            if (!ssid) return alert('请输入 Wi-Fi 名称');
            const box = document.getElementById('wifi-save-status');
            if (box) {
                box.style.display = 'block';
                box.style.background = 'rgba(59,130,246,0.08)';
                box.style.borderColor = 'rgba(59,130,246,0.3)';
                box.innerHTML = '⏳ Wi-Fi 配置已保存，正在尝试连接路由器，请稍候...';
            }
            try {
                const res = await fetch('/api/wifi/config', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ ssid, pass }) });
                if (res.ok) {
                    let connectedIp = '';
                    for (let i = 0; i < 12; i++) {
                        await new Promise(r => setTimeout(r, 1200));
                        try {
                            const stRes = await fetch('/api/status');
                            if (stRes.ok) {
                                const st = await stRes.json();
                                if (st.sta_connected && st.sta_ip && st.sta_ip.indexOf('.') >= 0) {
                                    connectedIp = st.sta_ip;
                                    break;
                                }
                            }
                        } catch (_) {
                            break; // SoftAP closed during phone/PC Wi-Fi switch
                        }
                    }
                    if (connectedIp && box) {
                        box.style.background = 'rgba(16,185,129,0.08)';
                        box.style.borderColor = 'rgba(16,185,129,0.3)';
                        box.innerHTML = '✅ 已连上家庭 Wi-Fi！热点已自动关闭。<br>' +
                            '以下三种局域网地址均可访问（任选其一）：<br>' +
                            '1) 局域网直连 IP：<a href="http://' + connectedIp + '" target="_blank" style="color:#34d399;font-weight:600;">http://' + connectedIp + '</a><br>' +
                            '2) 主机名直连：<a href="http://remotemapper/" target="_blank" style="color:#60a5fa;font-weight:600;">http://remotemapper/</a><br>' +
                            '3) mDNS 域名：<a href="http://remotemapper.local/" target="_blank" style="color:#60a5fa;font-weight:600;">http://remotemapper.local/</a><br>' +
                            '<span style="font-size:12px;color:var(--text-muted);">如因路由器代理/组播限制均无法打开，请用 <a href="https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html" target="_blank" style="color:#93c5fd;">USB 有线控制台</a> 兜底。</span>';
                        fetchStatus();
                    } else {
                        if (box) {
                            box.innerHTML = 'ℹ️ 配置已下发。连网后设备会自动关闭热点，请切换回家庭 Wi-Fi，通过以下任一方式访问：<br>' +
                                '• <a href="http://remotemapper/" target="_blank" style="color:#60a5fa;">http://remotemapper/</a><br>' +
                                '• <a href="http://remotemapper.local/" target="_blank" style="color:#60a5fa;">http://remotemapper.local/</a><br>' +
                                '• 路由器分配的局域网 IP（在路由器客户端列表查找 <b>remotemapper</b>）<br>' +
                                '若均无法访问，可使用 <a href="https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html" target="_blank" style="color:#93c5fd;">USB 有线配置控制台</a> 兜底。';
                        }
                        alert('Wi-Fi 配置已保存，ESP32 正在尝试连接！\n\n【重要提示】\n连接成功后设备将自动关闭 RemoteMapper-AP 热点。\n请将手机/电脑切换至同一家庭网络，使用以下任一地址访问后台：\n1. http://remotemapper/\n2. http://remotemapper.local/\n3. 路由器分配的局域网 IP（设备名：remotemapper）\n\n如因网络限制均打不开，可用 Chrome/Edge 打开 USB 有线配置控制台（config.html）作为兜底。');
                    }
                } else {
                    if (box) box.style.display = 'none';
                    alert('保存失败，请检查设备状态');
                }
            } catch(e) {
                if (box) box.style.display = 'none';
                alert('保存并提交出错: ' + e.message);
            }
        }

        async function saveApConfig() {
            const ap_pass = document.getElementById('ap-pass').value.trim();
            if (ap_pass.length > 0 && ap_pass.length < 8) {
                alert('AP 热点密码至少需要 8 位字符（留空表示无密码开放热点）');
                return;
            }
            try {
                const res = await fetch('/api/wifi/ap', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ ap_pass })
                });
                const d = await res.json();
                if (res.ok) {
                    showToast(ap_pass ? 'AP 密码已保存并启用 WPA2 加密' : 'AP 密码已清空，恢复为开放热点');
                    fetchStatus();
                } else {
                    alert(d.message || d.error || '保存失败');
                }
            } catch(e) {
                alert('保存失败: ' + e.message);
            }
        }

        async function restartDevice() {
            if (!confirm('确定要重启 ESP32-S3 设备吗？')) return;
            await fetch('/api/system/restart', { method: 'POST' });
            alert('正在重启...');
        }

        async function refreshOtaStatus() {
            try {
                const st = await (await fetch('/api/ota/status')).json();
                const elVer = document.getElementById('ota-cur-version');
                if (elVer) elVer.textContent = (st.version || '--') + (st.supported ? '' : '');
                const badge = document.getElementById('ota-mode-badge');
                if (badge) {
                    if (!st.supported) {
                        badge.textContent = '不支持';
                        badge.style.color = '#f87171';
                        badge.style.borderColor = 'rgba(239,68,68,0.4)';
                        badge.style.background = 'rgba(239,68,68,0.12)';
                    } else {
                        badge.textContent = '在线升级';
                    }
                }
                const run = document.getElementById('ota-run-label');
                if (run && st.running_label) run.textContent = ' · 分区 ' + st.running_label;
                const btn = document.getElementById('ota-pick-btn');
                if (btn && !st.supported) {
                    btn.disabled = true;
                    btn.style.opacity = '0.5';
                }
            } catch(e) {}
        }

        function setOtaProgress(loaded, total) {
            const bar = document.getElementById('ota-progress-bar');
            const pct = document.getElementById('ota-progress-pct');
            const txt = document.getElementById('ota-progress-text');
            if (!bar) return;
            if (!total) {
                bar.style.width = '100%';
                if (pct) pct.textContent = '...';
                return;
            }
            const p = Math.min(100, Math.round(loaded / total * 100));
            bar.style.width = p + '%';
            if (pct) pct.textContent = p + '%';
            if (txt && total >= 1048576) txt.textContent = (loaded / 1048576).toFixed(2) + ' / ' + (total / 1048576).toFixed(2) + ' MB';
        }

        function resetOtaUi() {
            const prog = document.getElementById('ota-progress');
            if (prog) prog.style.display = 'none';
            const btn = document.getElementById('ota-pick-btn');
            if (btn) btn.disabled = false;
            const inp = document.getElementById('ota-file-input');
            if (inp) inp.value = '';
        }

        async function startOtaUpdate(e) {
            const file = e.target.files[0];
            if (!file) return;
            if (!/\.(bin|fw)$/i.test(file.name)) {
                showToast('请选择固件 .bin 文件', true);
                e.target.value = '';
                return;
            }
            try {
                const st = await (await fetch('/api/ota/status')).json();
                if (!st.supported) {
                    showToast('当前型号固件不支持在线升级', true);
                    e.target.value = '';
                    return;
                }
            } catch(err) {
                showToast('无法连接设备，请确认设备已联网', true);
                e.target.value = '';
                return;
            }
            if (!confirm(`确认上传固件「${file.name}」（${(file.size / 1048576).toFixed(2)} MB）？\n\n升级将保留 Wi-Fi / AP / 蓝牙配对 / 按键映射，完成后设备自动重启。`)) {
                e.target.value = '';
                return;
            }
            const prog = document.getElementById('ota-progress');
            const btn = document.getElementById('ota-pick-btn');
            if (prog) prog.style.display = 'block';
            if (btn) btn.disabled = true;
            setOtaProgress(0, file.size);
            document.getElementById('ota-progress-text').textContent = '正在上传...请勿关闭本页面';

            const xhr = new XMLHttpRequest();
            xhr.open('POST', '/api/ota/upload');
            xhr.upload.onprogress = evt => { if (evt.lengthComputable) setOtaProgress(evt.loaded, evt.total); };
            xhr.onload = function() {
                let d = null;
                try { d = JSON.parse(xhr.responseText); } catch(e) {}
                if (xhr.status >= 200 && xhr.status < 300 && d && d.success) {
                    setOtaProgress(1, 1);
                    document.getElementById('ota-progress-text').textContent = '固件写入完成，设备重启中...';
                    showToast('固件升级成功，请稍候...');
                    setTimeout(() => { try { location.reload(); } catch(e) {} }, 6000);
                } else {
                    showToast((d && d.message) || '固件升级失败，请重试', true);
                    document.getElementById('ota-progress-text').textContent = '升级失败';
                    resetOtaUi();
                }
            };
            xhr.onerror = function() {
                showToast('连接中断，升级失败（原固件不受影响）', true);
                document.getElementById('ota-progress-text').textContent = '升级失败';
                resetOtaUi();
            };
            xhr.onabort = function() { resetOtaUi(); };
            const form = new FormData();
            form.append('firmware', file, file.name);
            xhr.send(form);
        }

        function showToast(msg, isError = false) {
            let toast = document.getElementById('app-toast');
            if (!toast) {
                toast = document.createElement('div');
                toast.id = 'app-toast';
                toast.style.cssText = 'position:fixed; bottom:24px; left:50%; transform:translateX(-50%); padding:10px 20px; border-radius:10px; font-size:14px; font-weight:600; color:#fff; z-index:9999; box-shadow:0 8px 24px rgba(0,0,0,0.5); transition:opacity 0.3s; pointer-events:none;';
                document.body.appendChild(toast);
            }
            toast.style.background = isError ? '#ef4444' : '#10b981';
            toast.innerText = msg;
            toast.style.opacity = '1';
            clearTimeout(window.__toastTimer);
            window.__toastTimer = setTimeout(() => {
                toast.style.opacity = '0';
            }, 3000);
        }

        // Config Management: Export Keymap
        async function exportKeymapConfig() {
            try {
                const res = await fetch('/api/keymap');
                const data = await res.json();
                const jsonStr = JSON.stringify(data, null, 2);
                const blob = new Blob([jsonStr], { type: 'application/json' });
                const url = URL.createObjectURL(blob);
                const a = document.createElement('a');
                const now = new Date();
                const pad = n => String(n).padStart(2, '0');
                const dateStr = `${now.getFullYear()}${pad(now.getMonth()+1)}${pad(now.getDate())}_${pad(now.getHours())}${pad(now.getMinutes())}${pad(now.getSeconds())}`;
                a.href = url;
                a.download = `RemoteMapper_Keymap_${dateStr}.json`;
                document.body.appendChild(a);
                a.click();
                document.body.removeChild(a);
                URL.revokeObjectURL(url);
                showToast('按键与层级配置已成功导出！');
            } catch(e) {
                showToast('导出配置失败: ' + e.message, true);
            }
        }

        // Config Management: Import Keymap
        function importKeymapConfig(e) {
            const file = e.target.files[0];
            if (!file) return;
            const reader = new FileReader();
            reader.onload = async function(evt) {
                try {
                    const data = JSON.parse(evt.target.result);
                    if (!data || !Array.isArray(data.layers)) {
                        throw new Error('无效的按键配置格式（必须包含 layers 数组）');
                    }
                    if (!confirm(`确定要导入按键配置文件「${file.name}」吗？\n\n导入后将覆盖所有按键映射与层级设置，保留现有的 Wi-Fi 与蓝牙配置。`)) {
                        return;
                    }
                    const res = await fetch('/api/keymap/save', {
                        method: 'POST',
                        headers: { 'Content-Type': 'application/json' },
                        body: JSON.stringify(data)
                    });
                    const ret = await res.json();
                    if (res.ok) {
                        showToast('按键配置导入成功并已保存！');
                        await loadKeymap();
                    } else {
                        showToast('导入失败: ' + (ret.error || '服务器拒绝该配置'), true);
                    }
                } catch(err) {
                    showToast('导入解析失败: ' + err.message, true);
                } finally {
                    e.target.value = '';
                }
            };
            reader.readAsText(file);
        }

        // Config Management: Export full system config backup
        async function exportSystemConfig(full) {
            if (full) {
                if (!confirm('完整备份将包含 Wi-Fi 密码与 AP 密码明文！\n\n请确认导出后将妥善保管该文件，不随意分享。\n\n是否继续导出？')) {
                    return;
                }
            }
            try {
                const res = await fetch('/api/config/export?mode=' + (full ? 'full' : 'safe'));
                if (!res.ok) throw new Error('HTTP ' + res.status);
                const text = await res.text();
                const blob = new Blob([text], { type: 'application/json' });
                const url = URL.createObjectURL(blob);
                const a = document.createElement('a');
                const now = new Date();
                const pad = n => String(n).padStart(2, '0');
                const dateStr = `${now.getFullYear()}${pad(now.getMonth()+1)}${pad(now.getDate())}_${pad(now.getHours())}${pad(now.getMinutes())}${pad(now.getSeconds())}`;
                a.href = url;
                a.download = `RemoteMapper_${full ? 'Full' : 'Safe'}_Config_${dateStr}.json`;
                document.body.appendChild(a);
                a.click();
                document.body.removeChild(a);
                URL.revokeObjectURL(url);
                showToast(full ? '完整备份已导出（含明文密码）' : '安全备份已导出（密码已脱敏）');
            } catch(e) {
                showToast('备份导出失败: ' + e.message, true);
            }
        }

        // Config Management: Import full system config backup
        function importSystemConfig(e) {
            const file = e.target.files[0];
            if (!file) return;
            const reader = new FileReader();
            reader.onload = async function(evt) {
                try {
                    if (!confirm(`确定要从「${file.name}」恢复系统配置吗？\n\n将覆盖 Wi-Fi、热点、策略与按键映射，设备会立即重启。\n\n蓝牙配对不受影响。`)) {
                        return;
                    }
                    const res = await fetch('/api/config/import', {
                        method: 'POST',
                        headers: { 'Content-Type': 'application/json' },
                        body: evt.target.result
                    });
                    const ret = await res.json();
                    if (res.ok) {
                        showToast('配置恢复成功，设备即将重启...');
                        setTimeout(() => location.reload(), 2500);
                    } else {
                        showToast('配置恢复失败: ' + (ret.message || '服务器拒绝该备份'), true);
                    }
                } catch(err) {
                    showToast('恢复解析失败: ' + err.message, true);
                } finally {
                    e.target.value = '';
                }
            };
            reader.readAsText(file);
        }

        // Config Management: Reset Keymap Only (preserve WiFi & BLE)
        async function resetKeymapOnly() {
            if (!confirm('确定要清空所有按键映射与层级设置吗？\n\n所有按键将恢复为出厂默认映射规则。\n蓝牙遥控器配对与 Wi-Fi 网络参数将完全保留！')) {
                return;
            }
            try {
                const res = await fetch('/api/keymap/reset', { method: 'POST' });
                if (res.ok) {
                    await loadKeymap();
                    showToast('按键与层级数据已恢复出厂默认（蓝牙与Wi-Fi配置已保留）');
                } else {
                    showToast('重置按键映射失败', true);
                }
            } catch(e) {
                showToast('请求失败: ' + e.message, true);
            }
        }

        // Config Management: Factory Reset (wipe all NVS)
        async function resetNvsFactory() {
            if (!confirm('⚠️ 严重警告：此操作将清空 ESP32 内部的全部 NVS 持久化数据！\n\n包括：\n• 所有 Wi-Fi 密码与 AP 热点设置\n• 绑定的蓝牙遥控器配对信息\n• 所有自定义按键与多层级映射\n\n设备将自动重启并完全恢复出厂设置！是否继续？')) {
                return;
            }
            try {
                const res = await fetch('/api/nvs/reset', { method: 'POST' });
                const ret = await res.json();
                showToast(ret.message || '全部 NVS 已清空，设备重启中...');
                setTimeout(() => location.reload(), 3500);
            } catch(e) {
                showToast('操作失败: ' + e.message, true);
            }
        }

        // Config Management: Read-Only NVS Debug Viewer
        function onNvsDebugToggle(detailsEl) {
            const arrow = document.getElementById('nvs-details-arrow');
            if (arrow) arrow.innerText = detailsEl.open ? '▼' : '▶';
            if (detailsEl.open) {
                loadNvsReadOnly(false);
            }
        }

        async function loadNvsReadOnly(forceToast = false) {
            const viewer = document.getElementById('nvs-readonly-viewer');
            if (!viewer) return;
            if (forceToast) viewer.textContent = '正在刷新 NVS 内部数据...';
            try {
                const res = await fetch('/api/nvs');
                const json = await res.json();
                viewer.textContent = JSON.stringify(json, null, 2);
                if (forceToast) showToast('NVS 内部数据已刷新');
            } catch(e) {
                viewer.textContent = '读取 NVS 数据失败: ' + e.message;
                if (forceToast) showToast('读取 NVS 失败: ' + e.message, true);
            }
        }

        async function copyNvsReadOnly() {
            const viewer = document.getElementById('nvs-readonly-viewer');
            if (!viewer) return;
            const ok = await copyTextToClipboard(viewer.textContent);
            showToast(ok ? '已复制 NVS 只读数据到剪贴板' : '复制失败，请手动选取文本');
        }

        function onLedBrightnessInput(val) {
            const label = document.getElementById('led-brightness-val');
            if (label) label.innerText = `${val}%`;
        }

        async function loadLedBrightness() {
            try {
                const res = await fetch('/api/led');
                if (!res.ok) return;
                const data = await res.json();
                const b = (typeof data.brightness === 'number') ? data.brightness : 100;
                const slider = document.getElementById('led-brightness-slider');
                if (slider) slider.value = b;
                onLedBrightnessInput(b);
            } catch(e) {}
        }

        async function saveLedBrightness(val) {
            const b = Math.max(0, Math.min(100, parseInt(val, 10) || 0));
            onLedBrightnessInput(b);
            try {
                const res = await fetch('/api/led', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/json' },
                    body: JSON.stringify({ brightness: b })
                });
                if (res.ok) {
                    showToast(b === 0 ? '已关闭板载指示灯' : `板载指示灯亮度已设为 ${b}%`);
                } else {
                    showToast('灯光亮度保存失败', true);
                }
            } catch(e) {
                showToast('请求失败: ' + e.message, true);
            }
        }

        // Periodic background pollers
        setInterval(fetchKeyTelemetry, 100);
        setInterval(fetchStatus, 3000);
        setInterval(refreshLogs, 2000);
        loadKeymap();
        fetchStatus();
        refreshOtaStatus();
        loadLedBrightness();
    </script>
</body>
</html>
)rawliteral";
