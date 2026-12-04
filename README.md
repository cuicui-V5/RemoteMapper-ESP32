<div align="center">

# ⚡ RemoteMapper-ESP32

**Windows 下小米蓝牙语音遥控器 2 Pro 的最佳免驱动硬件桥接方案**

基于 ESP32-S3 原生 USB OTG · 免驱动物理 UAC 1.0 麦克风 · 100% 捕获 13 个按键 · 5 层宏映射 · 局域网 WOL 远程开机

[![GitHub Release](https://img.shields.io/github/v/release/cuicui-V5/RemoteMapper-ESP32?color=06b6d4&label=Release&logo=github&style=flat-square)](https://github.com/cuicui-V5/RemoteMapper-ESP32/releases)
[![Official Website](https://img.shields.io/badge/Website-Online-10b981?logo=googlechrome&logoColor=white&style=flat-square)](https://cuicui-v5.github.io/RemoteMapper-ESP32/)
[![Web Flasher](https://img.shields.io/badge/Web%20Flasher-Ready-3b82f6?logo=espressif&logoColor=white&style=flat-square)](https://cuicui-v5.github.io/RemoteMapper-ESP32/flash.html)
[![USB Config](https://img.shields.io/badge/USB%20Config-Web%20Serial-06b6d4?logo=usb&logoColor=white&style=flat-square)](https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html)
[![License: MIT](https://img.shields.io/badge/License-MIT-f59e0b?style=flat-square)](./LICENSE)
[![GitHub Stars](https://img.shields.io/github/stars/cuicui-V5/RemoteMapper-ESP32?color=8b5cf6&logo=github&style=flat-square)](https://github.com/cuicui-V5/RemoteMapper-ESP32/stargazers)

<p>
  <a href="https://cuicui-v5.github.io/RemoteMapper-ESP32/"><strong>🌐 官方网站</strong></a> •
  <a href="https://cuicui-v5.github.io/RemoteMapper-ESP32/flash.html"><strong>⚡ 网页在线刷机</strong></a> •
  <a href="https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html"><strong>🔌 USB 有线配置后台</strong></a> •
  <a href="./TUTORIAL.md"><strong>📚 详细图文实战教程 (新手必读)</strong></a> •
  <a href="https://github.com/cuicui-V5/RemoteMapper-ESP32/releases"><strong>📦 离线固件下载</strong></a> •
  <a href="./DEVELOPMENT.md"><strong>📖 完整技术全景文档</strong></a>
</p>

</div>

---

> [!TIP]
> 🚀 **新手初次上手？** 请直接阅读超详细的 **[《RemoteMapper-ESP32 完整新手图文实战教程》(TUTORIAL.md)](./TUTORIAL.md)**，涵盖从硬件选购避坑、网页一键免驱刷机、遥控器无感配对、Wi-Fi 域名访问、13 按键与多图层宏绑定，到 PC 伴侣守护程序与 AutoHotkey 复杂自动化的全流程保姆级指导！

---

## 💡 为什么需要 RemoteMapper-ESP32？

在 Windows 下直接通过蓝牙连接小米蓝牙遥控器 2 Pro 时，存在两大致命系统级限制：

1. **部分物理按键被系统内核无情过滤**：
   遥控器的「音量+ (0x80)」、「音量- (0x81)」、「返回 (0xF1)」采用非标键码，Windows 自带蓝牙驱动（`kbdhid.sys`）会在内核层直接丢弃，应用层 Hook / AutoHotkey 完全截获不到。若编写内核驱动则必须开启测试模式，极易触发竞技游戏反作弊封禁。
2. **语音功能严重依赖第三方虚拟声卡**：
   私有 ATVV 压缩音频必须借助虚拟声卡（如 VB-Cable）二次路由，引入明显音频延迟且经常出现声道占用或采样率不匹配。

### 方案对比

| 对比维度 | 传统纯软件直连方案 | RemoteMapper-ESP32 硬件桥接方案 |
| :--- | :--- | :--- |
| **按键捕获完整度** | ❌ 音量键、返回键被内核过滤丢弃 | ✅ **13 个物理按键 100% 空口完整捕获** |
| **语音输入体验** | ❌ 依赖虚拟声卡二次路由，配置繁琐高延迟 | ✅ **免驱动硬件级 USB 物理麦克风 (UAC 1.0)**，插上即录 |
| **反作弊与安全性** | ❌ 过滤驱动需开启系统测试模式，易遭封禁 | ✅ **模拟标准免驱 HID 键盘**，游戏反作弊 100% 免疫 |
| **远程开机 / 唤醒** | ❌ PC 关机或深度睡眠时蓝牙断开，无法唤醒 | ✅ **支持局域网 WOL 远程网络开机**，沙发上一键开机 |
| **后台软件依赖** | ❌ 电脑必须常驻 Hook 软件与驱动进程 | ✅ **零后台运行**，芯片独立运算，即插即用 |

---

## ⚡ 极速开始：网页端免驱动一键刷机

> [!TIP]
> **官方首选推荐**：无需下载 Python、Git、PlatformIO 或任何串口驱动，准备一根 Type-C 数据线，在电脑浏览器中即可完成线刷！

👉 **[点击打开网页端在线刷机平台 (Web Serial Flasher)](https://cuicui-v5.github.io/RemoteMapper-ESP32/flash.html)**

### 刷机 3 步操作：

1. **硬件连接**：使用具备数据传输功能的 Type-C 数据线，连接 ESP32-S3 开发板标有 **`USB`** 的原生 OTG 接口（双口板切勿插在 COM/UART 口）。
2. **手动进入刷机模式（关键）**：
   > **按住开发板上的 `BOOT` 键不放 &rarr; 点按一下 `RST` 重启键松开 &rarr; 最后松开 `BOOT` 键**
   > *(大多数开发板无法自动拉低电平，必须按此物理组合键进入 Bootloader 状态)*
3. **一键烧录与重启**：
   * 打开 [网页刷机平台](https://cuicui-v5.github.io/RemoteMapper-ESP32/flash.html)，点击 **「连接开发板 (Connect)」**；
   * 系统将**自动读取 Flash 与 PSRAM 规格，并智能检测是否已安装过本项目**（新板自动全量刷写，老用户自动推荐保留配置升级）；
   * 点击 **「立即开始刷机」**，约 15 秒写入完成；
   * **👉 烧录完成后，必须按一下开发板上的物理【RST】按键重启设备！**

---

## ✨ 核心特性

* 🎙️ **免驱动 UAC 1.0 硬件级物理麦克风**  
  模拟标准 16kHz 16-Bit 单声道输入设备。芯片内置 4-bit IMA-ADPCM 实时流解码、Declip 尖峰消除、3-Tap FIR 滤波与动态 AGC 增益控制。按住语音键瞬间自动注入输入法快捷键，并施加 150ms 杂音消隐与 10ms 淡入平滑，彻底消除微动按键爆音。
* 🎛️ **5 层独立宏映射系统**  
  提供默认层与 4 个独立自定义层。每个按键均支持**单击、长按（200~2000ms 可调）与双击（100~600ms 可调）**。具备穿透继承、一次性层、闲置超时自动返回与 RGB 状态指示灯。
* 📡 **局域网远程无线开机 (Wake-on-LAN / WOL)**  
  可将任意按键（甚至长按动作）绑定为局域网网络唤醒魔术包（Magic Packet）。无论电脑处于关机（S5）还是睡眠状态，轻按遥控器即可唤醒开机。
* 🌐 **内置嵌入式可视化 Web 控制台 + USB 有线直连配置**  
  ESP32 固件集成 Web 服务器与 AP 热点（`RemoteMapper-AP`）。手机或电脑连接后在网页中即可直观修改按键映射，**设备连入家庭路由器后自动关闭 AP 射频以降低发热与功耗**；若台式机无无线网卡或网络环境受限，也可直接打开 **[🔌 USB 有线配置控制台](https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html)**（正常插线即可，无需按 BOOT/RST），通过 USB 数据线完成全部配置。配置存储于 Flash NVS 掉电不丢。
* 🔋 **遥控器电量实时监控与低电量预警**  
  自动监听 BLE 标准电池服务，Web 后台实时展示内置锂电池电量百分比；当遥控器电量 $\le 15\%$ 时，板载 RGB 指示灯以双闪白光警示插线充电。
* 🧩 **主流 ESP32-S3 硬件全系支持**  
  开箱适配主流 ESP32-S3-WROOM-1 开发板，包括 N16R8（16MB Flash/8MB PSRAM）、N8R8、N8R2、N4R2 等，刷机网页自动检测匹配。

---

## 🎮 默认出厂按键映射

| 遥控器物理按键 | 物理键码 | 单击行为 | 长按行为 | 双击行为 |
| :--- | :--- | :--- | :--- | :--- |
| **电源键** | `0x66` | `Alt + F4` (关闭当前窗口) | 系统休眠 (`0x0032`) | — |
| **语音键** | `0x04` | 麦克风音频推流 + `RAlt + ,` (微信语音输入) | 按住持续录音 | — |
| **方向上 / 下** | `0x52 / 0x51` | 键盘方向键 `↑` / `↓` | — | — |
| **方向左 / 右** | `0x50 / 0x4F` | 键盘方向键 `←` / `→` (播放快进/快退) | — | — |
| **确定键 (OK)** | `0x28` | 回车键 (`Enter`) | — | — |
| **返回键** | `0xF1` | 多媒体返回 (`AC Back / 0x0224`) | — | — |
| **主页键** | `0x24` | 显示桌面 (`Win + D`) | — | — |
| **菜单键** | `0x5D` | 播放 / 暂停 (`Space`) | — | — |
| **音量+ / 音量-** | `0x80 / 0x81` | 系统全局音量增加 (`0x00E9`) / 减小 (`0x00EA`) | 持续平滑调节 | — |
| **电视键 (TV)** | `0xC0` | 快捷键 `F8` (可用于触发伴侣脚本) | — | — |

> [!NOTE]
> 以上所有按键的行为、长按时间、双击间隔均可在内置 Web 控制台中自由修改、互换或清除。

---

## 📖 5 步快速上手指南

```text
[1. 手动按 RST 重启] ──► [2. 手机连接 RemoteMapper-AP] ──► [3. 打开 http://192.168.4.1]
                                                                    │
[5. 开始使用享受桌面] ◄── [4. 按住遥控器「主页+菜单」配对] ◄────────┘
```

1. **重启设备**：固件烧录完成后，按一下开发板上的 **【RST】** 实体按键启动系统（板载 RGB 彩灯亮起即进入就绪状态）。
2. **连接配置热点**：使用手机或电脑连接名为 **`RemoteMapper-AP`** 的 Wi-Fi 热点（默认无密码）。
3. **打开 Web 后台**：浏览器访问 **`http://192.168.4.1/`**。可在后台「Wi-Fi 与系统配置」中将设备连入家庭 Wi-Fi，连网后可通过以下**三种局域网地址（任选其一）**访问：
   * **`http://remotemapper/`**（路由器主机名直连，OpenWrt 等路由器通常也支持 `http://remotemapper.lan/`）
   * **`http://remotemapper.local/`**（mDNS 局域网域名）
   * **路由器分配的局域网 IP**（可在 Wi-Fi 保存后页面提示或路由器客户端列表查看 `remotemapper`）
   > 💡 **以上地址均打不开或电脑无无线网卡？** 可使用 **[🔌 USB 有线配置控制台](https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html)** 作为兜底（Chrome/Edge 打开后点击「连接 USB 设备」即可，无需按 BOOT/RST；纯离线电脑可运行离线包中的 `USB有线配置.bat`）。
4. **一键配对遥控器**：
   * 拿起小米遥控器 2 Pro，**同时按住「主页键」与「菜单键」持续约 3~5 秒**；
     > *(★ 注意：该款遥控器进入配对广播时表面**没有任何声光提示或指示灯反馈**，这是完全正常的物理特性，直接按住几秒即可)*
   * 在 Web 后台「蓝牙配对」页面点击「开始扫描」，找到设备点击连接绑定。
5. **配置语音输入联动**：
   * 打开 Windows「设置」➔「系统」➔「声音」，在**输入设备列表**中确认已新识别到 **`RemoteMapper Mic`** 硬件麦克风（**无需**将其设为系统全局默认设备，不影响日常耳机与游戏开黑）；
   * 打开常用语音输入法（如**微信输入法**、**讯飞输入法**等）设置，将**语音输入麦克风单独指定为 `RemoteMapper Mic`**；
   * 将输入法内的语音快捷键设置为与 Web 控制台中一致（出厂默认预设为 **`右Alt + 逗号`**）。现在按住遥控器语音键说话，即可享受超低延迟的无线语音转文字！

---

## 🛠️ 进阶：源码自主编译与开发

如果您需要深度二次开发（如扩展协议栈、修改 BLE 广播过滤、重定向引脚），可使用 PlatformIO 进行编译：

```bash
# 克隆本仓库
git clone https://github.com/cuicui-V5/RemoteMapper-ESP32.git
cd RemoteMapper-ESP32

# 编译所有板型 (N16R8 / N8R8 / N8R2 / N4R2)
build.bat all

# 直接指定型号线刷
flash.bat n16r8

# 运行串口实时监控
monitor.bat
```

详细的系统多核调度、DSP 音频流水线、NVS 自愈存储机制与 RESTful API 规范，请参阅：  
👉 **[完整技术全景与架构开发手册 (DEVELOPMENT.md)](./DEVELOPMENT.md)**

---

## 📝 更新日志

### 2026-11-29
* **新增 USB 有线直连配置方案**（[在线控制台](https://cuicui-v5.github.io/RemoteMapper-ESP32/config.html)）：抽取传输层无关的统一 API 路由 `api_router`，基于 ESP32-S3 原生 USB CDC 串口新增 `@API` JSON-RPC 桥接通道与 TinyUSB `tud_cdc_n_write` 免 DTR 直通发送，配合前端 Web Serial `fetch` 代理实现完整有线后台配置（无需 Wi-Fi、无需按 BOOT/RST）；并在离线包 `RemoteMapper-Flasher` 中新增零依赖 `USB有线配置.bat`。

### 2026-11-28
* **自动化 Git Hash 版本号与在线更新检测**：引入 PlatformIO 预构建脚本 `git_version.py` 自动注入当前 Git Commit Hash 作为固件版本号，网页刷机平台展示最新版本号与提交说明，Web 控制台右上角新增在线更新检测与一键跳转刷机按钮。
* **修复电脑关机/重启后 USB 失灵问题**：重构 `usb_composite_task()` 休眠与唤醒恢复逻辑，移除原先在 SOF 恢复时强行拉低 D+/D- 并 `esp_restart()` 的机制，改为 TinyUSB 协议栈级端点清理与软重连（`tud_disconnect`/`tud_connect`）；同时延后 `usb_composite_init()` 至系统初始化完成之后，避免 BIOS 与系统交接期枚举超时导致需要重新插拔。

### 2026-11-27
* **新增 Home Assistant 智能家居实体触发**（PR #19）：在「高级扩展 → 连接到 Home Assistant」中支持配置 HA 地址与长期访问令牌，支持将单个或多个 `light.*` / `button.*` 实体绑定到遥控器按键（独立后台异步任务执行，不阻塞蓝牙与音频流水线）。
* **新增板载 RGB 灯光亮度调节**（#23）：在「Wi-Fi 与系统配置 → 系统控制」新增 `0%~100%` 实时亮度调节滑块（设为 `0%` 可完全关闭指示灯），配置自动持久化至 NVS。
* **新增连击触发模式与 AHK 风格按键宏序列**（#22）：动作模式新增「连击」（支持按住连发 / 切换连发，`20ms ~ 2000ms` 间隔调节）；启用「高级扩展 → ⌨️ 按键宏序列」支持 `^`/`+`/`!`/`#`、`{Enter}`/`{Tab}`/`{F1~F12}`、`{Ctrl down}a{Ctrl up}`、`{Sleep 100}`、`{Enter 3}` 及英文文本输入。

### 2026-10-18 ~ 2026-10-20
* **新增保姆级图文实战教程**（[TUTORIAL.md](./TUTORIAL.md)）：涵盖开发板选型、网页刷机、小米 RC003 无反馈配对特性、AI 语音输入法（微信/讯飞/网易叭哥说/AutoGLM）、板载 RGB 灯光颜色说明与 AutoHotkey 进阶联动。
* **修饰键扩展与稳定性修复**：快捷键菜单新增右修饰键（`RWin`/`RCtrl`/`RAlt`/`RShift`）与 `RAlt + ,` 预设，修复纯修饰键持久化与语音热键显示异常；增强 NVS 损坏自愈并在网页刷机完成后主动释放串口占用。

### 2026-10-15
* **上线零依赖网页端在线刷机平台与官方门户**（`web-flasher/` + `gh-pages`）：基于 Web Serial API 实现浏览器免驱动一键烧录与芯片型号自动探测，支持中英双语自适应；Consumer 多媒体控制升级为原生按住直通连发。

### 2026-09-23 ~ 2026-09-29
* **网页 OTA 升级与全量/安全配置备份恢复**：新增 Web OTA 在线升级（带安全启动与回滚保护）及配置 JSON 导入/导出；`RemoteMapper-Flasher` 新增保留 NVS 配置的分段升级刷机模式。
* **硬件型号与快捷预设扩展**：新增 `ESP32-S3 N8R8` 编译与刷机支持、`flash.bat` 串口自动识别；扩展纯修饰键、`Win` 系统快捷键与窗口管理预设。
* **语音输入双模式与 Wi-Fi 功耗优化**：语音键支持按住/单击切换双模式（#13）；STA 连入家庭路由器后自动关闭 `RemoteMapper-AP` 热点并支持 `http://remotemapper.local` mDNS 域名访问。

### 2026-09-07 ~ 2026-09-14
* **局域网 WOL 远程开机与遥控器电量监控**：支持绑定任意按键向局域网发送 Wake-on-LAN 魔术包无线开机；自动监听 BLE 电池服务，低电量（$\le 15\%$）触发板载白灯双闪预警。
* **USB CDC 命令行与 Wi-Fi 全局开关**（PR #4）：新增串口 CLI 控制台（支持开关 Wi-Fi 射频与按需休眠策略），解决长时间无需后台时射频发热与功耗问题。
* **BLE 深度休眠、音频与 HID 稳定性修复**：消除 60s 空闲轮询实现遥控器真深度休眠、修复配对死锁与邻近设备误抢占、解决 ATVV 白噪声及长时间运行后 HID 端点错乱导致的语音键/键盘卡死问题；推出 `RemoteMapper-Flasher` 免环境绿色刷机包。

### 2026-09-04 ~ 2026-09-06
* **5 层独立宏映射系统与 AP WPA2 加密**：支持默认层 + 4 个独立自定义层（穿透继承、一次性层、闲置超时自动返回、图层颜色指示灯）；支持为 `RemoteMapper-AP` 设置 WPA2 密码；新增 `N8R2` / `N4R2` 型号支持。
* **音频爆音与 2.4GHz 干扰优化**：加入 150ms 前置静音消隐、10ms 淡入平滑、Declip 削顶消除与动态 AGC；优化 BLE 扫描占空比解决与 SoftAP 丢包冲突。

### 2026-08-27 ~ 2026-09-01
* **项目初始化与核心架构里程碑**：完成 ESP32-S3 原生 USB 复合设备（UAC 1.0 免驱物理麦克风 + HID 键盘/多媒体）、小米蓝牙遥控器 BLE SMP 加密绑定与 HOGP/ATVV 报文捕获、1:1 虚拟遥控器 Web 控制台（单击/长按/双击录制）、Flash NVS 自愈存储、双核无锁化重构及 `pc_companion` PC 伴侣程序（F13~F24 扩展映射）。

---

## 💖 赞助与支持

**RemoteMapper-ESP32 作为社区最早将小米蓝牙语音遥控器完整适配到 ESP32 硬件桥接的开创性开源项目之一**，率先攻克了 Windows 下特定按键被系统底层驱动丢弃的历史痛点，开创性地在 ESP32-S3 双核架构下完整实现了 **BLE 遥控捕获 + USB HID 复合设备模拟 + UAC 实时无线麦克风音频推流 + 网页端可视化配置与免环境刷写工具**。

作者投入了大量的业余心血与精力进行底层逆向与打磨，并将整套成熟稳定的软硬件方案**完全开源、永久免费分享给社区**。

如果你觉得本项目为你解决了遥控器痛点、带来了便利，欢迎自愿请作者喝一杯咖啡 ☕ / 冰阔落 🥤！你的支持是持续维护与迭代新特性的最大动力 ❤️。

<div align="center">
  <img src="./docs/images/wechat_reward.png" width="260" alt="微信赞赏码" />
  <p><em>微信赞赏码（感谢每一位支持开源的朋友 ❤️）</em></p>
</div>

---

## ⭐ Star History

<div align="center">
  <a href="https://star-history.com/#cuicui-V5/RemoteMapper-ESP32&Date">
    <img src="https://api.star-history.com/svg?repos=cuicui-V5/RemoteMapper-ESP32&type=Date" alt="Star History Chart" />
  </a>
</div>

---

## 📄 鸣谢与开源许可证

* [QL-4/RemoteMapper](https://github.com/QL-4/RemoteMapper)：提供了 Windows 纯软件方案与 ATVV 协议分析参考。
* [godarrenw/mi_remote_control](https://github.com/godarrenw/mi_remote_control)：提供了遥控器蓝牙协议分析参考。
* [Espressif esptool-js](https://github.com/espressif/esptool-js)：为网页端 Web Serial 在线刷机平台提供了底层通信支持。

本项目遵循 [MIT License](./LICENSE) 协议开源。
