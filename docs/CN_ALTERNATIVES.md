# 国内网络替代方案

## Gitee / GitCode

可将仓库同步镜像到：

- Gitee（码云）：<https://gitee.com>
- GitCode：<https://gitcode.com>

这种方式适合国内用户直接下载源码、固件和接线图，而不需要访问 GitHub。

## 网页烧录替代工具

### 乐鑫 ESP Launchpad

<https://espressif.github.io/esp-launchpad/>

若使用自定义固件，必须将应用固件偏移量填写为 `0x10000`。不要让工具自动选择不适合裸 `.bin` 的地址。

### ESPHome Web

<https://web.esphome.io>

部分国内网络下可直接使用 Chrome 或 Edge；仍需确认工具支持 ESP32 串口下载模式。

## Arduino IDE 2.x 本地方案

网络条件允许时可下载 Arduino IDE 2.x：

1. 在首选项中配置 ESP32 国内加速 JSON 链接。
2. 在开发板管理器中安装 `esp32` 支持包。
3. 开发板选择 `ESP32 Dev Module`。
4. 保持原接线中开发板处于断电状态。
5. 点击上传；如上传失败，按住 `BOOT` 后点击 `Upload`，成功后松开。

此项目不依赖 TFT_eSPI、Adafruit_GFX 等外部屏幕库，因此不需要复制 `libraries.txt` 或修改 `User_Setup.h`。

## 选择建议

| 环境 | 推荐方案 |
|---|---|
| 不想装软件 | Wokwi + WebSerial ESPTool |
| Wokwi排队慢 | 本地 Arduino IDE |
| 网页烧录打不开 | ESP Launchpad / ESPHome Web |
| GitHub访问慢 | Gitee 或 GitCode镜像 |
