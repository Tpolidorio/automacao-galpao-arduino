#include <DHT.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN     2
#define DHTTYPE    DHT22
#define PIR_PIN    3
#define RELAY_PIN  4
#define BUZZER_PIN 5
#define LED_PIN    6

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastMotion = 0;
const long timeout = 120000; // 2 minutos

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  dht.begin();
  delay(2000); // DHT22 precisa estabilizar antes da primeira leitura

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Sistema OK...");
  delay(1500);
  lcd.clear();
}

void loop() {
  float temp = dht.readTemperature();
  float umid = dht.readHumidity();

  lcd.setCursor(0, 0);

  // Verifica se a leitura e valida
  if (isnan(temp) || isnan(umid)) {
    lcd.print("Sensor erro!    ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
  } else {
    // Linha 1: temperatura
    lcd.print("Temp: ");
    lcd.print(temp, 1);
    lcd.print("C  ");

    // Linha 2: alerta ou umidade
    lcd.setCursor(0, 1);
    if (temp > 30.0) {
      lcd.print("!! TEMP ALTA !! ");
    } else {
      lcd.print("Umid: ");
      lcd.print(umid, 1);
      lcd.print("%  ");
    }
  }

  // Deteccao de movimento (PIR)
  if (digitalRead(PIR_PIN) == HIGH) {
    lastMotion = millis();
    digitalWrite(RELAY_PIN, HIGH);  // Liga luz
    digitalWrite(LED_PIN, HIGH);    // LED acende
    digitalWrite(BUZZER_PIN, HIGH); // Alarme
    delay(3000);
    digitalWrite(BUZZER_PIN, LOW);  // Para alarme apos 3s
  }

  // Desliga luz e LED apos 2 minutos sem movimento
  if (millis() - lastMotion > timeout) {
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  delay(2000); // Leitura a cada 2s
}
