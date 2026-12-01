

#include <Arduino.h>

constexpr uint8_t PIN_RELAY = D1;
constexpr uint8_t PIN_SENSOR = A0;

constexpr uint8_t RELAY_ON = LOW;
constexpr uint8_t RELAY_OFF = HIGH;

constexpr int RAW_DRY = 780;
constexpr int RAW_WET = 330;

constexpr int RAW_MIN_VALID = 5;
constexpr int RAW_MAX_VALID = 1020;

constexpr int MOISTURE_START = 35;
constexpr int MOISTURE_STOP = 60;

constexpr uint32_t SAMPLE_INTERVAL_MS = 100UL;
constexpr uint8_t SAMPLE_COUNT = 11;

constexpr uint32_t PUMP_MAX_RUN_MS = 30000UL;
constexpr uint32_t PUMP_MIN_REST_MS = 600000UL;

constexpr uint32_t REPORT_INTERVAL_MS = 2000UL;
constexpr uint8_t FAULT_LIMIT = 3;

int samples[SAMPLE_COUNT];
uint8_t sampleIndex = 0;
uint32_t lastSampleMs = 0;

int lastRaw = 0;
int lastMoisture = -1;
bool sensorFault = false;
uint8_t faultCounter = 0;
bool hasReading = false;

bool pumpOn = false;
bool hasRunBefore = false;
uint32_t pumpStartMs = 0;
uint32_t pumpStopMs = 0;
uint8_t lastStopReason = 0;

uint32_t lastReportMs = 0;

void setPump(bool state) {
  if (state == pumpOn) {
    return;
  }
  pumpOn = state;
  digitalWrite(PIN_RELAY, state ? RELAY_ON : RELAY_OFF);
  uint32_t now = millis();
  if (state) {
    pumpStartMs = now;
  } else {
    pumpStopMs = now;
    hasRunBefore = true;
  }
}

int medianOf(int *data, uint8_t n) {
  int tmp[SAMPLE_COUNT];
  for (uint8_t i = 0; i < n; i++) {
    tmp[i] = data[i];
  }
  for (uint8_t i = 1; i < n; i++) {
    int key = tmp[i];
    int j = i - 1;
    while (j >= 0 && tmp[j] > key) {
      tmp[j + 1] = tmp[j];
      j--;
    }
    tmp[j + 1] = key;
  }
  return tmp[n / 2];
}

int rawToPercent(int raw) {
  long value = map(raw, RAW_DRY, RAW_WET, 0, 100);
  if (value < 0) {
    value = 0;
  }
  if (value > 100) {
    value = 100;
  }
  return (int)value;
}

void processReading(int raw) {
  lastRaw = raw;
  if (raw < RAW_MIN_VALID || raw > RAW_MAX_VALID) {
    if (faultCounter < 255) {
      faultCounter++;
    }
    if (faultCounter >= FAULT_LIMIT) {
      sensorFault = true;
      lastMoisture = -1;
      setPump(false);
    }
    return;
  }
  faultCounter = 0;
  sensorFault = false;
  hasReading = true;
  lastMoisture = rawToPercent(raw);
}

void sampleSensor(uint32_t now) {
  if ((uint32_t)(now - lastSampleMs) < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleMs = now;
  samples[sampleIndex++] = analogRead(PIN_SENSOR);
  if (sampleIndex >= SAMPLE_COUNT) {
    sampleIndex = 0;
    processReading(medianOf(samples, SAMPLE_COUNT));
  }
}

void controlPump(uint32_t now) {
  if (pumpOn) {
    if (sensorFault) {
      setPump(false);
      lastStopReason = 3;
      return;
    }
    if ((uint32_t)(now - pumpStartMs) >= PUMP_MAX_RUN_MS) {
      setPump(false);
      lastStopReason = 2;
      return;
    }
    if (hasReading && lastMoisture >= MOISTURE_STOP) {
      setPump(false);
      lastStopReason = 1;
    }
    return;
  }
  if (sensorFault || !hasReading) {
    return;
  }
  bool restOk = !hasRunBefore || (uint32_t)(now - pumpStopMs) >= PUMP_MIN_REST_MS;
  if (restOk && lastMoisture <= MOISTURE_START) {
    setPump(true);
  }
}

void report(uint32_t now) {
  if ((uint32_t)(now - lastReportMs) < REPORT_INTERVAL_MS) {
    return;
  }
  lastReportMs = now;
  Serial.print(F("t="));
  Serial.print(now / 1000UL);
  Serial.print(F("s raw="));
  Serial.print(lastRaw);
  Serial.print(F(" moist="));
  if (lastMoisture < 0) {
    Serial.print(F("NA"));
  } else {
    Serial.print(lastMoisture);
    Serial.print('%');
  }
  Serial.print(F(" pump="));
  Serial.print(pumpOn ? F("ON") : F("OFF"));
  Serial.print(F(" sensor="));
  Serial.print(sensorFault ? F("FAULT") : F("OK"));
  Serial.print(F(" lastStop="));
  switch (lastStopReason) {
    case 1: Serial.print(F("target")); break;
    case 2: Serial.print(F("maxrun")); break;
    case 3: Serial.print(F("fault")); break;
    default: Serial.print(F("-")); break;
  }
  Serial.println();
}

void setup() {
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, RELAY_OFF);
  Serial.begin(115200);
  for (uint8_t i = 0; i < SAMPLE_COUNT; i++) {
    samples[i] = 0;
  }
  lastSampleMs = millis();
  lastReportMs = millis();
}

void loop() {
  uint32_t now = millis();
  sampleSensor(now);
  controlPump(now);
  report(now);
  ESP.wdtFeed();
  yield();
}
