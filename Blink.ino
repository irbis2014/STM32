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

// Измеренные базовые напряжения в чистом воздухе (на пинах A0 модулей)
const float VCC_SENSOR = 5.0;
const float V_CLEAN_1  = 2.60; // Датчик 1 (после спирта)
const float V_CLEAN_2  = 0.53; // Датчик 2 (здоровый)

// Отношение Rs/R0 в чистом воздухе по даташиту MQ-3
const float CLEAN_AIR_FACTOR = 60.0;

// Условное R0 (при RL = 1.0, так как RL сокращается при делении Rs/R0)
float R0_1 = ((VCC_SENSOR - V_CLEAN_1) / V_CLEAN_1) / CLEAN_AIR_FACTOR;
float R0_2 = ((VCC_SENSOR - V_CLEAN_2) / V_CLEAN_2) / CLEAN_AIR_FACTOR;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Пересчёт отношения Rs/R0 в концентрацию спирта (мг/л) по кривой даташита MQ-3
float getAlcoholMgL(float rs_r0_ratio) {
  if (rs_r0_ratio >= CLEAN_AIR_FACTOR) return 0.0;
  // Степенная аппроксимация графика MQ-3: mg/L = 0.4 * (Rs/R0)^(-1.43)
  float mgL = 0.4 * pow(rs_r0_ratio, -1.43);
  return (mgL < 0.02) ? 0.0 : mgL; // Отсекаем мелкий шум в чистом воздухе
}

void setup() {
  pinMode(MQ3_PIN_1, INPUT_ANALOG);
  pinMode(MQ3_PIN_2, INPUT_ANALOG);
  analogReadResolution(12);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for (;;);
  }
}

void loop() {
  // Усредняем 10 замеров для стабильности показаний
  long sum1 = 0, sum2 = 0;
  for (int i = 0; i < 10; i++) {
    sum1 += analogRead(MQ3_PIN_1);
    sum2 += analogRead(MQ3_PIN_2);
    delay(10);
  }

  // Напряжение на выходе A0 датчиков (делитель 10к + 20к -> множитель 1.5)
  float v1 = ((sum1 / 10.0) / 4095.0) * 3.3 * 1.5;
  float v2 = ((sum2 / 10.0) / 4095.0) * 3.3 * 1.5;

  // Защита от деления на ноль
  if (v1 < 0.01) v1 = 0.01;
  if (v2 < 0.01) v2 = 0.01;

  // Текущее сопротивление Rs (в условных единицах RL)
  float rs1 = (VCC_SENSOR - v1) / v1;
  float rs2 = (VCC_SENSOR - v2) / v2;

  float mgL_1 = getAlcoholMgL(rs1 / R0_1);
  float mgL_2 = getAlcoholMgL(rs2 / R0_2);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Строка 1: Датчик 1
  display.setCursor(0, 2);
  display.print(F("S1: "));
  display.print(mgL_1, 2);
  display.print(F(" mg/L ("));
  display.print(v1, 2);
  display.print(F("V)"));

  // Строка 2: Датчик 2
  display.setCursor(0, 18);
  display.print(F("S2: "));
  display.print(mgL_2, 2);
  display.print(F(" mg/L ("));
  display.print(v2, 2);
  display.print(F("V)"));

  display.display();
  delay(200);
}
