# CyberFishTank-ESP32 🐠

赛博全息桌面电子鱼缸：使用经典 ESP32、1.69 英寸 240×280 ST7789 屏幕，直接在浏览器完成编译与烧录，不需要在电脑上安装 Arduino IDE 或第三方屏幕库。

> ⚠️ 本仓库包含硬件接线和网页烧录教程，请严格按顺序断电、拔线、烧录、恢复接线。VCC 只能接 3V3，切勿接 5V/VIN。

## 功能亮点

- 原生零库行缓冲渲染引擎：`uint16_t lineBuf[240]`
- 40MHz 硬件 SPI，逐行推送 ST7789
- 3 条默认鱼、水草、气泡、鱼食和吃食星星特效
- ESP32 创建热点 `CyberFishTank`，手机控制台访问 `192.168.4.1`
- 手机像素画板放生手绘鱼，最多同时存在 3 条
- 手绘鱼可追吃鱼食并产生星星特效
- D13裸露杜邦线触摸喂食
- 分光棱镜水平镜像切换
- 零外部显示库依赖

## 硬件清单

| 名称 | 推荐规格 | 说明 |
|---|---|---|
| 主控 | ESP32-WROOM-32，30 Pin / 38 Pin | 必须是经典 ESP32；不要选择 ESP32-C3 或 ESP8266 |
| 屏幕 | 1.69寸 IPS TFT ST7789，240×280，8 针 | 需有 GND、VCC、SCL、SDA、RST、DC、CS、BL |
| 杜邦线 | 至少 9 根母对母杜邦线 | 屏幕 8 针 + D13触摸天线 |
| 数据线 | Micro-USB 或 Type-C 数据线 | 必须支持数据传输，不能只充电 |
| 电源 | 充电宝或 5V 充电头 | 屏幕供电引脚仍应接 3V3 |

完整接线表见 [docs/WIRING_GUIDE.md](docs/WIRING_GUIDE.md)。

## 快速开始

### 1. 接线

| 屏幕 | ESP32 | 必须注意 |
|---|---|---|
| GND | GND | 共地 |
| VCC | 3V3 | 禁止接 5V/VIN |
| SCL | D18 | SPI 时钟 |
| SDA | D23 | SPI 数据 |
| RST | D4 | 不可悬空 |
| DC | D2 | 烧录前必须拔掉 |
| CS | D15 | SPI片选 |
| BL | D32 或 3V3 | D32可由程序控制；接3V3则常亮 |
| 触摸天线 | D13 | 开机后用手接触金属头喂食 |

### 2. 云端编译

1. 打开 <https://wokwi.com/projects/new/esp32>
2. 确认 `libraries.txt`为空
3. 将 `firmware/CyberFishTank_Native.ino` 粘贴到 `sketch.ino`
4. 按 `F1`，执行 `Download Compiled Firmware`
5. 保存得到的 `.bin` 文件

详细避坑说明见 [docs/FLASHING_TUTORIAL.md](docs/FLASHING_TUTORIAL.md)。

### 3. 浏览器烧录

1. 烧录前断开 USB
2. 临时拔掉屏幕的 D2/DC 接线
3. 重新接上 USB
4. 打开 <https://adafruit.github.io/Adafruit_WebSerial_ESPTool/>
5. Connect → 选择串口 → Offset 填 `10000` → 选择 `.bin` → Program

> ⚠️ 偏移量必须是 `0x10000`，不是 `0x1000`。Wokwi 导出的固件是应用程序 `.bin`，需要写入 ESP32 默认应用分区起始地址。

烧录完成后，先拔USB，再把D2/DC线插回，最后给设备重新上电。

### 4. 手机控制台

手机连接热点：

- SSID：`CyberFishTank`
- 密码：`12345678`
- 地址：<http://192.168.4.1>

## 仓库结构

```text
CyberFishTank-ESP32/
├── README.md
├── firmware/
│   ├── CyberFishTank_Native.ino
│   └── CyberFishTank_Adafruit.ino
├── docs/
│   ├── WIRING_GUIDE.md
│   ├── FLASHING_TUTORIAL.md
│   ├── CN_ALTERNATIVES.md
│   └── DEV_LOG_AND_IDEAS.md
├── PROJECT_BLUEPRINT.md
└── LICENSE
```

## 替代方案

国内网络环境下可使用乐鑫 Launchpad、ESPHome Web 或 Arduino IDE 本地编译。详见 [docs/CN_ALTERNATIVES.md](docs/CN_ALTERNATIVES.md)。

## 开源协议

MIT License，详见 [LICENSE](LICENSE)。

## 社区扩展方向

- Preferences/NVS掉电记忆
- Wi-Fi STA+AP 双模及天气时间
- MPU6050 重力摇晃互动
- 自定义鱼食和鱼缸主题
