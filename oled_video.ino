#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "video_data.h"

#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(800000);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true) delay(1000);
  }
  display.clearDisplay();
  display.display();
}

void loop() {
  const uint32_t frameTime = 1000 / VIDEO_FPS;
  for (int i = 0; i < VIDEO_FRAMES; i++) {
    uint32_t start = millis();
    display.clearDisplay();
    display.drawBitmap(0, 0, video_frames[i], VIDEO_W, VIDEO_H, SSD1306_WHITE);
    display.display();
    uint32_t used = millis() - start;
    if (used < frameTime) delay(frameTime - used);
  }
}
