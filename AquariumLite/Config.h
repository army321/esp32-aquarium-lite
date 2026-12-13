#pragma once
namespace cfg {
// Example GPIO numbers only. Verify against the actual board before use.
constexpr int clockPin=12, dataPin=11, cs=10, dc=9, resetPin=8;
constexpr int backlight=-1; // optional active-high logic input only
constexpr int spiHz=40000000, xOffset=0, yOffset=0;
constexpr bool inverted=true, bgr=false;
constexpr int mode=3; // 0 alternate close-ups, 1 jellyfish, 2 manta, 3 tank
constexpr unsigned interval=50, sceneMs=12000;
static_assert(mode>=0 && mode<=3, "Invalid aquarium mode");
}
