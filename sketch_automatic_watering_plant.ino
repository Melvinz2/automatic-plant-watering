#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int PIN_SENSOR  = A0;
const int PIN_LED     = 13;
const int PIN_POMPA   = 10;

const int SENSOR_MIN  = 0;
const int SENSOR_MAX  = 1023;
const int BATAS_RENDAH = 30;
const int BATAS_TINGGI = 70;

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  pinMode(PIN_LED,   OUTPUT);
  pinMode(PIN_POMPA, OUTPUT);
  Serial.begin(9600);

  delay(2000);
  lcd.clear();
}

int bacaKelembapan() {
  int raw = analogRead(PIN_SENSOR);
  return constrain(map(raw, SENSOR_MIN, SENSOR_MAX, 0, 100), 0, 100);
}

void tampilkanLCD(int persen) {
  lcd.setCursor(0, 0);
  lcd.print("Soil Moisture:  ");
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(persen);
  lcd.print("%");
}

void kontrolAktuator(int persen) {
  bool tanahKering = persen < BATAS_RENDAH;
  digitalWrite(PIN_LED,   tanahKering ? HIGH : LOW);
  digitalWrite(PIN_POMPA, tanahKering ? LOW  : HIGH); // relay aktif LOW
}

void loop() {
  int kelembapan = bacaKelembapan();

  Serial.print("Kelembapan: ");
  Serial.println(kelembapan);

  tampilkanLCD(kelembapan);
  kontrolAktuator(kelembapan);

  delay(1000);
}
