#pragma once
#include <driver/spi_master.h>
#include "Config.h"
#include "Light.h"

// Keep ESP_ERROR_CHECK diagnostics independent of the local build path.
#line 8 "Panel.h"

namespace panel {
using namespace cfg;
static spi_device_handle_t lcd;
// Each transaction fits the S3's 18-bit SPI length field. While DMA owns
// these pixels the renderer can already work on the next indexed canvas.
constexpr int parts=4, count=240*240/parts;
static DMA_ATTR uint16_t pixels[parts][count];
static spi_transaction_t transfers[parts];
static bool pending=false;

inline void send(bool data,uint32_t bytes,int n) {
  digitalWrite(dc,data?HIGH:LOW);
  spi_transaction_t t={};
  t.flags=SPI_TRANS_USE_TXDATA;
  t.length=n*8;
  for(int i=0;i<n;i++) t.tx_data[i]=bytes>>(8*(n-1-i));
  ESP_ERROR_CHECK(spi_device_polling_transmit(lcd,&t));
}
inline void command(uint8_t c) { send(false,c,1); }
inline void beginPanel(int hz) {
  pinMode(cs,OUTPUT); digitalWrite(cs,HIGH);
  pinMode(dc,OUTPUT); pinMode(resetPin,OUTPUT);
  spi_bus_config_t bus={};
  bus.sclk_io_num=clockPin; bus.mosi_io_num=dataPin;
  bus.miso_io_num=bus.quadwp_io_num=bus.quadhd_io_num=-1;
  bus.data4_io_num=bus.data5_io_num=bus.data6_io_num=bus.data7_io_num=-1;
  bus.max_transfer_sz=sizeof(pixels[0]);
  ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST,&bus,SPI_DMA_CH_AUTO));
  spi_device_interface_config_t dev={};
  dev.clock_speed_hz=hz; dev.spics_io_num=-1; dev.queue_size=parts;
  dev.flags=SPI_DEVICE_NO_DUMMY;
  ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST,&dev,&lcd));
  for(int i=0;i<parts;i++) {
    transfers[i].length=sizeof(pixels[i])*8;
    transfers[i].tx_buffer=pixels[i];
  }
  digitalWrite(resetPin,LOW); delay(20);
  digitalWrite(resetPin,HIGH); delay(130);
  digitalWrite(cs,LOW);
  command(0x01); delay(150); command(0x11); delay(130);
  command(0x3a); send(true,0x55,1);
  command(0x36); send(true,0,1);
  command(0x21); command(0x13);
  command(0x2a); send(true,239,4);
  command(0x2b); send(true,239,4);
  digitalWrite(cs,HIGH);
}
inline void show() {
  static bool first=true;
  if(pending) {
    for(int i=0;i<parts;i++) {
      spi_transaction_t *done;
      ESP_ERROR_CHECK(spi_device_get_trans_result(lcd,&done,portMAX_DELAY));
    }
    digitalWrite(cs,HIGH);
    // Do not expose uninitialised LCD memory on startup.
    if(first) {
      digitalWrite(cs,LOW); command(0x29); digitalWrite(cs,HIGH);
      first=false;
    }
  }
  uint16_t wire[256];
  for(int i=0;i<256;i++) wire[i]=__builtin_bswap16(tide::colors[i]);
  digitalWrite(cs,LOW); command(0x2c); digitalWrite(dc,HIGH);
  for(int i=0;i<parts;i++) {
    // Reverse both axes without changing the R1 controller window or offsets.
    const uint8_t *src=tide::light+count*(parts-i)-1;
    for(int j=0;j<count;j++) pixels[i][j]=wire[src[-j]];
    ESP_ERROR_CHECK(spi_device_queue_trans(lcd,&transfers[i],portMAX_DELAY));
  }
  pending=true;
}
}
