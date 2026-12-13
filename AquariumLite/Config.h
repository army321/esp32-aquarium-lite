#pragma once
namespace cfg {
// Example GPIO numbers only. Verify against the actual board before use.
constexpr int clockPin=12, dataPin=11, cs=10, dc=9, resetPin=8;
constexpr int backlight=-1; // optional active-high logic input only
constexpr int feedPin=4; // example only: normally open button to GND; -1 disables it
static_assert(feedPin<0 || (feedPin!=clockPin && feedPin!=dataPin && feedPin!=cs &&
              feedPin!=dc && feedPin!=resetPin && feedPin!=backlight),"Button conflicts with display");
constexpr int spiHz=40000000, xOffset=0, yOffset=0;
constexpr bool inverted=true, bgr=false;
constexpr int mode=3; // 0 alternate close-ups, 1 jellyfish, 2 manta, 3 tank
constexpr unsigned interval=50, sceneMs=12000;
static_assert(mode>=0 && mode<=3, "Invalid aquarium mode");
}
