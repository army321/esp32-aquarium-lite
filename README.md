# 微光鱼缸 · ESP32 Aquarium Lite

在 ESP32-S3 和 ST7789 240×240 SPI 彩屏上实时绘制的小鱼缸。两只水母在水草上方漂浮，一只魔鬼鱼从侧面游过，三条橙白条纹的像素小丑鱼各自摆尾巡游。无需 Wi-Fi、PSRAM 或额外屏幕库。

| 小鱼缸（默认） | 水母特写 | 魔鬼鱼特写 |
| :---: | :---: | :---: |
| ![小鱼缸](tank.gif) | ![水母](jelly.gif) | ![魔鬼鱼](manta.gif) |

[下载完整工程 ZIP](https://github.com/army321/esp32-aquarium-lite/archive/refs/heads/main.zip) 后先解压。双击 `index.html` 即可离线预览，支持切换场景、暂停、拖动进度和 1× 原始像素。网页和 GIF 不会烧入开发板。

## 在另一台电脑上烧录

1. 安装 [Arduino IDE 2](https://www.arduino.cc/en/software/)。按 [Espressif 安装说明](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) 在开发板管理器安装 **esp32 by Espressif Systems**，建议使用 2.0.17 版本。
2. 打开解压后的 [AquariumLite/AquariumLite.ino](AquariumLite/AquariumLite.ino)，保留同目录的全部 `.h` 文件。无需安装 Python、Adafruit 或 TFT_eSPI。
3. **先核对板型和接线。** 断电后按开发板与屏幕模块的资料接线，核对供电、共地、背光和可用 GPIO。在 [Config.h](AquariumLite/Config.h) 中改成实际针脚。下表只是示例，不代表特定开发板的固定接线。
4. 选择实际开发板、Flash 容量和模式。编译验证采用 `ESP32S3 Dev Module`、4 MB、默认分区、DIO、PSRAM Disabled。仅在硬件相符时使用这些设置。
5. 点「验证」编译。上传会替换板上程序，请先备份需要的内容。用 USB 数据线连接，选择对应端口，点「上传」。完成后按需复位。

| ST7789 信号 | Config.h | 示例 GPIO |
| --- | --- | --- |
| SCL / SCK | `clockPin` | 12 |
| SDA / MOSI | `dataPin` | 11 |
| CS | `cs` | 10 |
| DC | `dc` | 9 |
| RES / RST | `resetPin` | 8 |
| BL | `backlight` | -1，默认不驱动；按模块说明接背光 |

如颜色颠倒，检查 `inverted`、`bgr`；显示偏移检查 `xOffset`、`yOffset`；花屏可将 `spiHz` 从 40000000 降到 20000000。背光引脚配置仅适用于高电平有效的逻辑控制输入，不要直接用 GPIO 给背光供电。

## 投喂

小鱼缸中，点击网页的「投喂 5 颗」、点鱼缸或按 F 键。暂停时投喂会恢复播放。每次从上沿撒下 5 颗金色鱼食，有的聚在一起，有的散落，入水时间、颗粒大小和下沉速度各不相同。水母、魔鬼鱼和小丑鱼会各自追食，吃到时闪光。网页统计水中剩余和已吃掉的数量。最多同时 15 颗，剩余超过 10 颗时暂停接收新一批。沉底未吃到的会消失。

实体按键：先断电。用常开、按下导通的瞬时按钮，一端接 GND，另一端接 `Config.h` 的 `feedPin`（示例 GPIO4，必须先确认已引出且未被屏幕或板载外设占用）。使用内部上拉，低电平有效，不接 5V。25 ms 消抖，按住只触发一次，松开后再按。设 `feedPin=-1` 可禁用；投喂仅在 `mode=3` 下生效。

## 场景与资源

在 `Config.h` 修改 `mode` 后重新编译上传：`3` 小鱼缸，`1` 水母，`2` 魔鬼鱼，`0` 两种特写每 12 秒轮换。水母和魔鬼鱼每 3 到 7 秒随机调整游速和高度。小丑鱼巡游时每 1.7 到 4.4 秒各自选择新去向，摆尾随游速变化；追食时预判落点，接近鱼食后减速，吃完短暂停留。特写可拖动进度。网页按钮只控制本地预览。

小鱼缸使用一张 57,600 字节的索引画布，每像素 2 位色组和 6 位亮度。显示前通过 512 字节调色板分两行转换为 RGB565，行缓冲 960 字节。水母和魔鬼鱼用曲线实时绘制，三条小丑鱼共用一张 19×11 的像素图，动态调整身体倾角和尾部弯曲，不存储动画帧序列。

两只水母各自收伞上浮、舒展回落，触须随水流和转向延迟摆动。追食时加快收伞节奏，吃到后逐渐恢复。

近处的气泡带有反光，成簇从缸底两侧升起；远处的小气泡上浮较慢。前后两层水草共用气泡的水流方向，叶尖摆幅比根部大。

默认小鱼缸在 Arduino CLI 1.6.0、ESP32 核心 2.0.17-cn 下编译通过：程序 275,285 B，静态 RAM 78,324 B。目标更新间隔 50 ms。**尚未实机验证**，实际速度、色彩及屏幕偏移取决于硬件。仓库提供源码，不含通用烧录镜像。

## 重新生成预览（可选）

在仓库根目录运行 `python preview.py`，从共享绘图头文件和 `screen.html.in` 生成 `index.html`。浏览器浮点精度与板端略有差异，预览不模拟 SPI 时序。测试需 Python 3、Pillow 和 Playwright：

```sh
python -m pip install pillow playwright
python -m playwright install chromium
python check.py
```

测试覆盖三个场景的逐帧变化、原尺寸和轮换；截图保存在 `.work/`。现有特写 GIF 默认保留。

## 许可证

[MIT](LICENSE)
