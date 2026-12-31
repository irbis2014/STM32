#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

#define MQ3_PIN_1 PA0
#define MQ3_PIN_2 PA1

const float VCC_SENSOR = 5.0;
const float CLEAN_AIR_FACTOR = 60.0;

float R0_1 = 1.0;
float R0_2 = 1.0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

float readSensorVoltage(uint8_t pin) {
  long sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(pin);
    delay(4);
  }
  float v = ((sum / 20.0) / 4095.0) * 3.3 * 1.5;
  return (v < 0.02) ? 0.02 : v;
}

float getAlcoholMgL(float rs_r0_ratio) {
  if (rs_r0_ratio >= CLEAN_AIR_FACTOR) return 0.0;
  float mgL = 0.4 * pow(rs_r0_ratio, -1.43);
  return (mgL < 0.002) ? 0.0 : mgL;
}

void setup() {
  pinMode(MQ3_PIN_1, INPUT_ANALOG);
  pinMode(MQ3_PIN_2, INPUT_ANALOG);
  analogReadResolution(12);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for (;;);
  }

  // Автокалибровка нуля в чистом воздухе при запуске
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 12);
  display.print(F("Calibrating R0..."));
  display.display();

  float vClean1 = 0, vClean2 = 0;
  for (int i = 0; i < 30; i++) {
    vClean1 += readSensorVoltage(MQ3_PIN_1);
    vClean2 += readSensorVoltage(MQ3_PIN_2);
    delay(40);
  }
  vClean1 /= 30.0;
  vClean2 /= 30.0;

  R0_1 = ((VCC_SENSOR - vClean1) / vClean1) / CLEAN_AIR_FACTOR;
  R0_2 = ((VCC_SENSOR - vClean2) / vClean2) / CLEAN_AIR_FACTOR;
}

void loop() {
  float v1 = readSensorVoltage(MQ3_PIN_1);
  float v2 = readSensorVoltage(MQ3_PIN_2);

  float rs1 = (VCC_SENSOR - v1) / v1;
  float rs2 = (VCC_SENSOR - v2) / v2;

  float mgL_1 = getAlcoholMgL(rs1 / R0_1);
  float mgL_2 = getAlcoholMgL(rs2 / R0_2);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Датчик 1: мг/л и напряжение
  display.setCursor(0, 2);
  display.print(F("1:"));
  display.print(mgL_1, 3);
  display.print(F("mg/L "));
  display.print(v1, 2);
  display.print(F("V"));

  // Датчик 2: мг/л и напряжение
  display.setCursor(0, 18);
  display.print(F("2:"));
  display.print(mgL_2, 3);
  display.print(F("mg/L "));
  display.print(v2, 2);
  display.print(F("V"));

  display.display();
  delay(150);
}
