// Real-Time Water Level Monitor: ESP32 + HC-SR04 + 5 LEDs + buzzer
const int TRIG = 5, ECHO = 18, BUZZER = 33;
const int LEDS[5] = {13, 14, 27, 26, 25};        // lowest to highest
const int LED_AT[5] = {1, 25, 50, 70, 90};       // % at which each LED joins

const float FULL_CM = 5, EMPTY_CM = 100;         // sensor-to-water distance
const int ALERT_ON = 90, ALERT_OFF = 85;         // % (gap stops flicker)

volatile bool alarmOn = false;

int readLevel() {                                // -1 = no echo
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);
  if (us == 0) return -1;
  float cm = us * 0.0343 / 2;
  return constrain((int)((EMPTY_CM - cm) * 100 / (EMPTY_CM - FULL_CM) + 0.5), 0, 100);
}

void alertTask(void *p) {                        // separate FreeRTOS task
  for (;;) {
    if (alarmOn) {
      tone(BUZZER, 1000);
      vTaskDelay(pdMS_TO_TICKS(200));
      noTone(BUZZER);
      vTaskDelay(pdMS_TO_TICKS(200));
    } else {
      vTaskDelay(pdMS_TO_TICKS(50));
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  for (int pin : LEDS) pinMode(pin, OUTPUT);
  xTaskCreate(alertTask, "alert", 2048, NULL, 1, NULL);
}

void loop() {
  int level = readLevel();
  if (level < 0) { Serial.println("Sensor error"); delay(500); return; }

  if (level >= ALERT_ON) alarmOn = true;
  else if (level < ALERT_OFF) alarmOn = false;

  Serial.printf("Level: %d%%%s\n", level, alarmOn ? "  ALERT: tank almost full" : "");

  // blink the LEDs one by one, up to the current level
  for (int i = 0; i < 5; i++) {
    if (level >= LED_AT[i]) {
      digitalWrite(LEDS[i], HIGH);
      delay(200);
      digitalWrite(LEDS[i], LOW);
    }
  }
  delay(300);
}
