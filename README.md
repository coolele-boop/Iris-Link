# 👁️ Iris-Link: Ultra-Lightweight AI Glasses Bridge for OpenClaw

> 用不到 $15 的硬件成本，让 OpenClaw 成为你的"随身义眼"。

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

## 📖 项目愿景

在"孤独经济"与"泛在智能"交汇的时代，AI 不应仅存在于屏幕之中。Iris-Link 是一套专为嵌入式 RTOS 设计的轻量化方案，它将繁重的协议处理卸载至云端，通过极简的 MQTT 通道将 OpenClaw (Autonomous AI Agent) 引入到廉价的 RISC-V 硬件中。

我们拒绝臃肿的 Android 系统，追求极致的功耗控制与响应速度。

## ✨ 技术亮点

- 🪶 **哑终端哲学**：眼镜端仅保留音视频采集与流式传输，复杂逻辑由云端 Relay 与 OpenClaw 协同完成
- ⚡ **三核异构加速**：针对 BL808 架构深度优化。M0 核负责多媒体，D0 核负责网络栈，LP 核负责低功耗巡检
- 💰 **极致 BOM 成本**：基于"华强北"通用芯片体系，核心 BOM 成本控制在 100 元人民币以内
- 🔌 **IM 协议解耦**：利用 Telegram/Discord 作为中间件，无需在设备端实现复杂的社交平台 SDK

## 🏗️ 系统架构

```
┌─────────────────────────────────────────────────────────┐
│                    Device Layer (RTOS)                   │
│  BL808 · I2S MEMS Mic + OV2640 Camera · MQTT Stream   │
└────────────────────────┬────────────────────────────────┘
                         │ MQTT (binary stream)
┌────────────────────────▼────────────────────────────────┐
│                   Relay Layer (Cloud)                     │
│           Python · Flask · MQTT Broker                  │
│     协议转换：MQTT Binary → Telegram Bot API            │
└────────────────────────┬────────────────────────────────┘
                         │ HTTP / Telegram Bot API
┌────────────────────────▼────────────────────────────────┐
│               Intelligence Layer (OpenClaw)               │
│          Claude 3.5 / GPT-4o · Autonomous Agent          │
└─────────────────────────────────────────────────────────┘
```

## 🛠️ 硬件清单

| 模块 | 推荐型号 | 关键特性 |
|------|---------|---------|
| SoC | Bouffalo Lab BL808 | RISC-V 三核, 64MB DRAM, 硬件 JPEG 编码 |
| Mic | MSM261S4030H0 | 高灵敏度 I2S MEMS 麦克风 |
| Camera | OV2640 | 200万像素, 硬件 JPEG 压缩 |
| 开发板 | Sipeed M1s Dock | 最佳性价比 BL808 开发板 |
| Battery | 350mAh Li-Po | LP 核待机，全天候续航 |

## 🚀 快速开始

### 1. 固件编译

```bash
# 克隆官方 SDK
git clone https://github.com/bouffalolab/bl_mcu_sdk.git
cd bl_mcu_sdk

# 配置 RISC-V 工具链
export PATH=$PATH:/opt/riscv-gcc/bin

# 编译固件
cd firmware
make BOARD=bl808_glass CHIP=bl808
```

### 2. 云端 Relay 服务器

```bash
cd relay
pip install -r requirements.txt

# 启动中转网关（请先配置 .env 文件）
python relay_server.py
```

## 📈 性能表现

- **冷启动响应：** < 800ms
- **端到端延迟：** 约 1.2s - 2.5s（视网络与 LLM 响应速度）
- **待机功耗：** < 5mA（LP 核守候模式）

## 🤝 贡献与路线图

- [ ] 支持 Opus 高压缩比编码
- [ ] 引入本地离线 VAD（语音活动检测）
- [ ] 多模态增强：物体识别 + 语音播报
- [ ] 适配轻量化 OLED 交互界面

## 📄 许可证

MIT License — 欢迎任何形式的商业化落地与创意分支。

---

> ⚠️ 本项目仅供技术交流，使用时请遵守相关平台的 API 使用指南。
