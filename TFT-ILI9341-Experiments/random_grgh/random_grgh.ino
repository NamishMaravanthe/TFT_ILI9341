// Random Image on ILI9341 for ESP32
// Requires: Adafruit_GFX, Adafruit_ILI9341
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// Adjust these to match your wiring
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1); // 0-3, pick orientation you like
  // Seed randomness from a floating analog pin (unconnected)
  randomSeed(analogRead(34));

  // Draw initial background (black)
  tft.fillScreen(ILI9341_BLACK);

  // Draw a first random image
  drawRandomImage();
}

void loop() {
  // Wait a moment then draw a new one
  delay(2500);
  drawRandomImage();
}

// Helper: return 16-bit color from three 0-255 components,
// but scaled to 5/6/5 needed by color565
uint16_t rgbTo565(uint8_t r, uint8_t g, uint8_t b) {
  return tft.color565(r, g, b);
}

void drawRandomImage() {
  // Clear with a random base color
  uint16_t base = rgbTo565(random(10,246), random(10,246), random(10,246));
  tft.fillScreen(base);

  int w = tft.width();
  int h = tft.height();

  // Draw many random filled rectangles (fast, pleasing noise)
  int rectCount = random(600, 1400);
  for (int i = 0; i < rectCount; ++i) {
    int rw = random(2, max(3, w/6));
    int rh = random(2, max(3, h/6));
    int x = random(-rw/2, w - rw/2);
    int y = random(-rh/2, h - rh/2);

    uint16_t c = rgbTo565(random(0,256), random(0,256), random(0,256));
    tft.fillRect(x, y, rw, rh, c);
  }

  // Add some random circles and outlines for structure
  int circles = random(6, 20);
  for (int i = 0; i < circles; ++i) {
    int cx = random(-20, w+20);
    int cy = random(-20, h+20);
    int r = random(8, min(w,h)/3);
    uint16_t fillc = rgbTo565(random(0,256), random(0,256), random(0,256));
    uint16_t strokec = rgbTo565(random(0,256), random(0,256), random(0,256));
    if (random(0,2)) tft.fillCircle(cx, cy, r, fillc);
    tft.drawCircle(cx, cy, r, strokec);
  }

  // Add a few random diagonal lines
  int lines = random(20, 80);
  for (int i = 0; i < lines; ++i) {
    int x0 = random(0, w);
    int y0 = random(0, h);
    int x1 = random(0, w);
    int y1 = random(0, h);
    tft.drawLine(x0, y0, x1, y1, rgbTo565(random(0,256), random(0,256), random(0,256)));
  }

  // Optional: overlay a translucent-like grid by drawing many thin rectangles
  if (random(0,2)) {
    for (int gx = 0; gx < w; gx += random(6, 18)) {
      tft.drawFastVLine(gx, 0, h, rgbTo565(random(50,200), random(50,200), random(50,200)));
    }
    for (int gy = 0; gy < h; gy += random(6, 18)) {
      tft.drawFastHLine(0, gy, w, rgbTo565(random(50,200), random(50,200), random(50,200)));
    }
  }

  // Add centered random text stamp (small)
  tft.setTextSize(1 + random(0,2));
  tft.setTextWrap(false);
  tft.setCursor(max(0, (w/2) - 40), max(0, (h/2) - 6));
  tft.setTextColor(rgbTo565(random(0,256), random(0,256), random(0,256)));
  tft.print("RND");
}
