#include <Arduino.h>
#include "Panel.h"
#include "Render.h"

static uint32_t last, elapsed;
void setup() {
  panel::beginPanel();
  last=millis()-cfg::interval;
}
void loop() {
  uint32_t now=millis(), delta=now-last;
  if(delta<cfg::interval) { delay(1); return; }
  last=now;
  elapsed=(elapsed+delta)%(2*cfg::sceneMs);
  int scene=cfg::mode==0 ? int(elapsed>=cfg::sceneMs) : cfg::mode-1;
  tide::render(scene,(elapsed%cfg::sceneMs)/float(cfg::sceneMs));
  panel::show();
  delay(1);
}
