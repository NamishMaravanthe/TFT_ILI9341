#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "im.h"  // include your image array

#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
void drawImage(int16_t x, int16_t y, int16_t w, int16_t h, const uint16_t *img) {
  tft.startWrite();
  tft.setAddrWindow(x, y, w, h);

  for (int32_t i = 0; i < w * h; i++) {
    uint16_t color = pgm_read_word(&img[i]); // read from PROGMEM
    tft.pushColor(color);
  }

  tft.endWrite();
}

void setup() {
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  // now this works because drawImage is defined
  drawImage(0, 0, UPSCALEMEDIA_TRANSFORMED_WIDTH, UPSCALEMEDIA_TRANSFORMED_HEIGHT, upscalemedia_transformed);
}

void loop() {}
void drawImageRGB565(int16_t x, int16_t y, int16_t w, int16_t h, const uint16_t *img) {
  tft.startWrite();
  tft.setAddrWindow(x, y, w, h);
  for (int32_t i = 0; i < w * h; i++) {
    uint16_t color = pgm_read_word(&img[i]);
    tft.writePixel(x + (i % w), y + (i / w), color);
  }
  tft.endWrite();
}
