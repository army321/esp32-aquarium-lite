#pragma once
namespace cfg {
// S3Z-R2: same wiring as R1, with USB facing right.
constexpr int clockPin=11, dataPin=10, cs=7, dc=8, resetPin=9;
constexpr int button=4, rgb=21; // normally open button to GND; panel BLK not connected
constexpr int spiHz=40000000, safeHz=20000000;
constexpr unsigned interval=33, sceneMs=12000;
}
