# 纯网页零安装烧录教程

本文目标：不安装 Arduino IDE、不配置环境，只在浏览器中编译并烧录固件。

## 第一步：打开 Wokwi

浏览器推荐 Chrome 或 Edge，打开：

<https://wokwi.com/projects/new/esp32>

1. 左侧找到 `libraries.txt`。
2. 确保文件完全为空。
3. 打开 `sketch.ino`。
4. 用 `Ctrl+A` 删除默认代码。
5. 将仓库中的 `firmware/CyberFishTank_Native.ino` 完整复制进去。

不要只复制部分代码，不要遗漏结尾的 `setup()` 或 `loop()`。

## 第二步：下载编译后的固件

1. 在代码编辑区按 `F1`。
2. 若按 `F1` 无反应，尝试 `Fn+F1`。
3. 在弹出的命令框中选择 `Download Compiled Firmware`。
4. 等待 `Compiling project...` 完成。
5. 保存弹出的 `.bin` 文件。

## 第三步：断电拔线

> ⚠️ **插拔杜邦线前必须先拔掉 USB 或充电器。**

找到屏幕 `DC` 对应的杜邦线，拔掉 ESP32 上标有 `D2` 的那端，保持悬空。不要让裸露金属头碰到其他引脚。

D2 是 ESP32 启动模式 Strapping Pin。烧录时屏幕或其他外部电路拉高 D2，可能阻止芯片进入下载模式，出现 `Connecting...` 卡住。

## 第四步：连接并烧录

1. 使用数据线连接 ESP32 和电脑。
2. 打开 <https://adafruit.github.io/Adafruit_WebSerial_ESPTool/>
3. 点击右上角 `Connect`。
4. 在串口列表中选择 CP2102 或 CH340 对应的端口。
5. 波特率保持 `921600`；失败可尝试 `460800` 或 `115200`。
6. 在第一个文件槽位的 Offset 中填写 `10000`，即地址 `0x10000`。
7. 点击 `Choose a file...`，选择刚下载的 `.bin`。
8. 点击 `Program`。

> ⚠️ 不要填写 `1000`。地址 `0x1000` 是其他数据结构区域，错误填写可能破坏启动引导区。

成功时最后会看到：

```text
Leaving... To run the new firmware, please reset your device.
```

## 第五步：恢复接线并启动

1. 从电脑拔出USB线。
2. 等红灯或蓝灯熄灭。
3. 将拔出的DC/D2杜邦线重新插回。
4. 连接充电宝或充电头供电。
5. 等待屏幕亮起。

## 第六步：连接手机

- 搜索热点：`CyberFishTank`
- 密码：`12345678`
- 浏览器输入：`192.168.4.1`

## 未找到串口端口

若浏览器中没有串口：

- 确认 USB 数据线不是纯充电线
- 安装 CP2102 或 CH340 对应驱动
- Windows重新插拔USB并选择正确 COM口
- 重启浏览器后再次点击 `Connect`

## 烧录失败排查

| 现象 | 检查项 |
|---|---|
| Connecting 卡住 | D2/DC线是否拔掉；是否按住BOOT；是否使用正确串口 |
| 端口不存在 | 数据线、CP2102/CH340驱动、USB端口 |
| 进度中断 | 降低波特率；更换USB线；保持供电稳定 |
| 烧录成功后不停重启 | 接线松动；偏移量错误；屏幕供电接错 |
