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
  neopixelWrite(cfg::rgb,0,0,0);
  Serial.begin(115200);
  delay(25);
  bool safe=digitalRead(cfg::button)==LOW;
  hz=safe?cfg::safeHz:cfg::spiHz;
  panel::beginPanel(hz);
  tide::startTank(esp_random()&65535);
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
    if(Serial) Serial.printf("S3Z-R2 %s %.1f fps SPI=%dMHz t=%lu ms\n",
      names[scene],1000.0f*frames/span,hz/1000000,(unsigned long)end);
    frames=0; report=end;
  }
  delay(1);
}
