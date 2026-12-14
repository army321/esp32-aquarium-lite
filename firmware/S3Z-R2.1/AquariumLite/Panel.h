#pragma once
#include <SPI.h>
#include "Config.h"
#include "Light.h"

namespace panel {
using namespace cfg;
static uint16_t rows[240*2];
static int rateHz=spiHz;
inline void selectPanel(bool on) {
  if(cs>=0) digitalWrite(cs,on?LOW:HIGH);
}
inline void command(uint8_t value) {
  digitalWrite(dc,LOW); SPI.write(value); digitalWrite(dc,HIGH);
}
inline void start() {
  SPI.beginTransaction(SPISettings(rateHz,MSBFIRST,SPI_MODE0));
  selectPanel(true);
}
inline void finish() { selectPanel(false); SPI.endTransaction(); }
inline void beginPanel() {
  if(cs>=0) { pinMode(cs,OUTPUT); selectPanel(false); }
  if(backlight>=0) { pinMode(backlight,OUTPUT); digitalWrite(backlight,LOW); }
  pinMode(dc,OUTPUT);
  SPI.begin(clockPin,-1,dataPin,-1);
  if(resetPin>=0) {
    pinMode(resetPin,OUTPUT); digitalWrite(resetPin,LOW); delay(20);
    digitalWrite(resetPin,HIGH); delay(130);
  }
  start(); command(0x01); finish(); delay(150);
  start(); command(0x11); finish(); delay(130);
  start();
  command(0x3a); SPI.write(0x55); // 16-bit RGB565
  command(0x36); SPI.write(bgr?8:0);
  command(inverted?0x21:0x20); command(0x13); command(0x29);
  finish(); delay(20);
}
inline void show() {
  start();
  command(0x2a); SPI.write16(xOffset); SPI.write16(xOffset+239);
  command(0x2b); SPI.write16(yOffset); SPI.write16(yOffset+239);
  command(0x2c);
  for(int offset=0;offset<240*240;offset+=480) {
    for(int j=0;j<480;++j) rows[j]=tide::colors[tide::light[57599-offset-j]];
    SPI.writePixels(rows,sizeof(rows)); // Arduino-ESP32 takes bytes, swaps RGB565
  }
  finish();
  if(backlight>=0) digitalWrite(backlight,HIGH);
}
}
