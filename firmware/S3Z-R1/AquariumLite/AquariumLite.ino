#include <Arduino.h>
#include <esp_system.h>
#include "Panel.h"
#include "Render.h"

static uint32_t last, elapsed;
static void pollFeed(uint32_t now) {
  static bool raw=false, pressed=false;
  static uint32_t changed=0;
  if(cfg::mode!=3 || cfg::feedPin<0) return;
  bool down=digitalRead(cfg::feedPin)==LOW;
  if(raw!=down) { raw=down; changed=now; }
  if(raw!=pressed && now-changed>=25) {
    pressed=raw;
    if(pressed) tide::feed();
  }
}
void setup() {
  Serial.begin(115200);
  panel::beginPanel();
  const uint16_t test[] = {0xffff,0xf800,0x07e0,0x001f};
  tide::erase();
  for(uint16_t rgb : test) {
    tide::colors[0]=rgb;
    panel::show();
    if(Serial) Serial.printf("S3Z-R1 test %04x\n", unsigned(rgb));
    delay(1200);
  }
  if(cfg::mode==4) tide::startOcean(esp_random()&65535);
  if(cfg::mode==3) {
    if(cfg::feedPin>=0) pinMode(cfg::feedPin,INPUT_PULLUP);
    tide::startTank(esp_random()&65535);
  }
  last=millis()-cfg::interval;
}
void loop() {
  uint32_t now=millis(), delta=now-last;
  pollFeed(now);
  if(delta<cfg::interval) { delay(1); return; }
  last=now;
  elapsed=(elapsed+delta)%(2*cfg::sceneMs);
  int scene=cfg::mode==0 ? int(elapsed>=cfg::sceneMs) : cfg::mode-1;
  if(scene==2) tide::stepTank((delta>100?100:delta)*.001f);
  if(scene==3) tide::stepOcean((delta>100?100:delta)*.001f);
  uint32_t period=scene==2 ? 2*cfg::sceneMs : cfg::sceneMs;
  tide::render(scene,(elapsed%period)/float(period));
  panel::show();
  static uint32_t report;
  if(now-report>=2000) {
    report=now;
    if(Serial) Serial.printf("S3Z-R1 tank %lu ms CS7 DC8 RES9 SDA10 SCL11 BLK=NC\n", (unsigned long)now);
  }
  delay(1);
}
