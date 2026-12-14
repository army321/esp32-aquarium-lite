#pragma once
namespace cfg {
// S3Z-R1: CS DC RES SDA SCL run left to right with USB facing right.
constexpr int clockPin=11, dataPin=10, cs=7, dc=8, resetPin=9;
constexpr int backlight=-1; // optional active-high logic input only
constexpr int feedPin=4; // example only: normally open button to GND; -1 disables it
static_assert(feedPin<0 || (feedPin!=clockPin && feedPin!=dataPin && feedPin!=cs &&
              feedPin!=dc && feedPin!=resetPin && feedPin!=backlight),"Button conflicts with display");
constexpr int spiHz=10000000, xOffset=0, yOffset=0;
constexpr bool inverted=true, bgr=false;
constexpr int mode=3; // 0 alternate close-ups, 1 jellyfish, 2 manta, 3 tank, 4 ocean
constexpr unsigned interval=50, sceneMs=12000;
static_assert(mode>=0 && mode<=4, "Invalid aquarium mode");
}
