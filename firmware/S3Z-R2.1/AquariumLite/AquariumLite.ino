#include <Arduino.h>
#include <esp_system.h>
#include <esp32-hal-rgb-led.h>
#include "Button.h"
#include "Panel.h"
#include "Render.h"

static Button key;
static int scene=2, hz;
static const char* names[]={"jelly","manta","tank","ocean"};
static uint32_t last,elapsed,report,frames;

void setup() {
  pinMode(cfg::button,INPUT_PULLUP);
  Serial.begin(115200);
  delay(25);
  bool fast=digitalRead(cfg::button)==LOW;
  hz=fast?cfg::fastHz:cfg::spiHz;
  panel::beginPanel();
  const uint16_t test[] = {0xffff,0xf800,0x07e0,0x001f};
  tide::erase();
  for(uint16_t rgb : test) {
    tide::colors[0]=rgb;
    panel::show();
    if(Serial) Serial.printf("S3Z-R2.1 test %04x\n",unsigned(rgb));
    delay(1200);
  }
  tide::startTank(esp_random()&65535);
  tide::render(2,0.0f);
  panel::show();
  panel::rateHz=hz;
  if(Serial) Serial.println("S3Z-R2.1 first frame sent at 10 MHz");
  neopixelWrite(cfg::rgb,0,0,0);
  tide::startOcean(esp_random()&65535);
  report=millis(); last=report-cfg::interval;
  key.begin(digitalRead(cfg::button)==LOW,report);
}

void loop() {
  uint32_t now=millis();
  Gesture action=key.sample(digitalRead(cfg::button)==LOW,now);
  if(action==Hold) {
    scene=(scene+1)%4;
    elapsed=frames=0; report=now;
  } else if(action==Tap) {
    if(scene==2) tide::feed();
    if(scene==3) tide::gatherAt(120,120);
  }
  uint32_t delta=now-last;
  if(delta<cfg::interval) { delay(1); return; }
  last=now;
  uint32_t period=scene==2?2*cfg::sceneMs:cfg::sceneMs;
  elapsed=(elapsed+delta)%period;
  float dt=(delta>100?100:delta)*.001f;
  if(scene==2) tide::stepTank(dt);
  if(scene==3) tide::stepOcean(dt);
  tide::render(scene,elapsed/float(period));
  panel::show();
  ++frames;
  uint32_t end=millis(), span=end-report;
  if(span>=3000) {
    if(Serial) Serial.printf("S3Z-R2.1 %s %.1f fps SPI=%dMHz t=%lu ms\n",
      names[scene],1000.0f*frames/span,hz/1000000,(unsigned long)end);
    frames=0; report=end;
  }
  delay(1);
}
