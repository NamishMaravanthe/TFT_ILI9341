#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "im.h"  // include your image array

#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  drawImage(0, 0, 320, 240, myImage);
}


void loop() {}
void drawImage(int16_t x, int16_t y, int16_t w, int16_t h, const uint8_t *img) {
  tft.startWrite();
  tft.setAddrWindow(x, y, w, h);

  for (int32_t i = 0; i < w * h * 2; i += 2) {
    uint16_t color = (pgm_read_byte(&img[i]) << 8) | pgm_read_byte(&img[i + 1]);
    tft.pushColor(color);  // ✅ Correct
  }

  tft.endWrite();
}

