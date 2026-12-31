#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("OLED не найден! Проверь провода или адрес 0x3D."));
    for (;;);
  }

  // 1. Проверка всех пикселей (заливка белым)
  display.fillScreen(SSD1306_WHITE);
  display.display();
  delay(1500);

  // 2. Проверка границ экрана (рамка по краям 128x32)
  display.clearDisplay();
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 12);
  display.print(F("128x32 BORDER OK"));
  display.display();
  delay(2000);
}

void loop() {
  // 3. Проверка масштаба шрифта и инверсии цвета
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(12, 8);
  display.print(F("TEST OK!"));
  display.display();
  delay(1000);

  display.invertDisplay(true);  // Инверсия (чёрный текст на белом фоне)
  delay(1000);
  display.invertDisplay(false); // Обычный режим
}
