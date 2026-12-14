#pragma once
namespace cfg {
// S3Z-R2.1: same wiring as R1, with USB facing right.
constexpr int clockPin=11, dataPin=10, cs=7, dc=8, resetPin=9;
constexpr int button=4, rgb=21; // normally open button to GND; panel BLK not connected
constexpr int spiHz=10000000, fastHz=20000000;
constexpr int backlight=-1, xOffset=0, yOffset=0;
constexpr bool inverted=true, bgr=false;
constexpr unsigned interval=33, sceneMs=12000;
}
