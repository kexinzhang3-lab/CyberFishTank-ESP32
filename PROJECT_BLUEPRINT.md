# 🤖 给 AI 的任务指令：生成《CyberFishTank-ESP32 赛博全息桌面鱼缸》全套 GitHub 开源仓库文件

请你作为一名资深嵌入式工程师与开源文档撰写专家，根据以下经过真机验证的完整技术规格、踩坑经验与纯小白操作流，为我一次性生成整个 GitHub 仓库的全部文件（包含 `README.md`、`firmware/` 下的代码、`docs/` 下的 4 份保姆级文档以及 `LICENSE`）。

本仓库依据以下完整规格组织文件。

## 项目核心档案

- 项目名称：CyberFishTank-ESP32
- 主控：经典 ESP32-WROOM-32
- 屏幕：1.69寸 ST7789，240×280，8针
- 固件原则：零第三方屏幕库、480字节行缓冲、40MHz硬件SPI逐行推流
- 网络：AP热点 `CyberFishTank`，密码 `12345678`，控制台 `192.168.4.1`
- 接线：GND→GND、VCC→3V3、SCL→D18、SDA→D23、RST→D4、DC→D2、CS→D15、BL→D32、触摸天线→D13

## 固件要求

原生固件应包含：

- 严格的引脚定义
- ST7789寄存器直驱
- `0x36` MADCTL镜像切换
- 240×240逐行渲染
- 手机控制台和像素画板
- 默认鱼、手绘鱼、鱼食、星星、气泡、水草
- D13触摸喂食校准与防抖

## 文档要求

- 接线表和断电插拔防呆流程
- Wokwi编译和Adafruit WebSerial烧录流程
- 偏移量 `0x10000` 与拔D2线的原理
- 国内Gitee、GitCode、ESP Launchpad、ESPHome和Arduino IDE替代方案
- 开发踩坑日记和未来扩展方向
