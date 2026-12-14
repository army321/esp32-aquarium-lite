#pragma once
#include <stdint.h>

enum Gesture : uint8_t { None, Tap, Hold };
struct Button {
  bool raw=false, down=false, consumed=false;
  uint32_t changed=0, since=0;

  void begin(bool held,uint32_t now) {
    raw=down=consumed=held; // consume a boot-time hold without triggering a gesture
    changed=since=now;
  }
  Gesture sample(bool pressed,uint32_t now) {
    if(raw!=pressed) { raw=pressed; changed=now; }
    if(raw!=down && now-changed>=25) {
      down=raw;
      if(!down) return consumed ? None : (changed-since>=1000 ? Hold : Tap);
      consumed=false;
      since=changed;
    }
    if(down && raw && !consumed && now-since>=1000) {
      consumed=true;
      return Hold;
    }
    return None;
  }
};
