

const uint8_t RELAY_PIN = 5;
const uint8_t SENSOR_PIN = A0;
const bool RELAY_ACTIVE_LOW = true;

const int DRY_VALUE = 800;
const int WET_VALUE = 400;

const float MOISTURE_ON = 35.0;
const float MOISTURE_OFF = 60.0;

const unsigned long SAMPLE_INTERVAL = 200UL;
const unsigned long DECISION_INTERVAL = 2000UL;
const unsigned long PRINT_INTERVAL = 5000UL;
const unsigned long PUMP_MAX_RUN = 30000UL;
const unsigned long PUMP_MIN_REST = 600000UL;

const int FAULT_LOW_RAW = 5;
const int FAULT_HIGH_RAW = 1020;
const uint8_t FAULT_LIMIT = 3;
const uint8_t RECOVER_LIMIT = 3;

const uint8_t BUFFER_SIZE = 15;

enum SystemState { STATE_IDLE, STATE_PUMPING, STATE_FAULT };

SystemState state = STATE_IDLE;

int buffer[BUFFER_SIZE];
uint8_t bufferIndex = 0;
uint8_t bufferCount = 0;

unsigned long lastSample = 0;
unsigned long lastDecision = 0;
unsigned long lastPrint = 0;
unsigned long pumpStart = 0;
unsigned long pumpEnd = 0;

bool hasPumped = false;
uint8_t faultCounter = 0;
uint8_t recoverCounter = 0;

int lastRaw = 0;
float lastMoisture = 0.0;
bool lastValid = false;

void setPump(bool on) {
  digitalWrite(RELAY_PIN, (on == RELAY_ACTIVE_LOW) ? LOW : HIGH);
}

int medianOfBuffer() {
  int temp[BUFFER_SIZE];
  for (uint8_t i = 0; i < bufferCount; i++) {
    temp[i] = buffer[i];
  }
  for (uint8_t i = 1; i < bufferCount; i++) {
    int key = temp[i];
    int j = i - 1;
    while (j >= 0 && temp[j] > key) {
      temp[j + 1] = temp[j];
      j--;
    }
    temp[j + 1] = key;
  }
  return temp[bufferCount / 2];
}

float rawToPercent(int raw) {
  float pct = (float)(DRY_VALUE - raw) * 100.0 / (float)(DRY_VALUE - WET_VALUE);
  if (pct < 0.0) pct = 0.0;
  if (pct > 100.0) pct = 100.0;
  return pct;
}

void stopPump(const char *reason) {
  setPump(false);
  pumpEnd = millis();
  hasPumped = true;
  Serial.print(F("[PUMP] OFF - "));
  Serial.println(reason);
}

void startPump() {
  setPump(true);
  pumpStart = millis();
  state = STATE_PUMPING;
  Serial.println(F("[PUMP] ON"));
}

void sampleSensor() {
  int raw = analogRead(SENSOR_PIN);
  buffer[bufferIndex] = raw;
  bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;
  if (bufferCount < BUFFER_SIZE) bufferCount++;
}

void evaluate() {
  if (bufferCount < BUFFER_SIZE) return;

  lastRaw = medianOfBuffer();
  lastMoisture = rawToPercent(lastRaw);
  lastValid = (lastRaw > FAULT_LOW_RAW && lastRaw < FAULT_HIGH_RAW);

  if (!lastValid) {
    recoverCounter = 0;
    if (faultCounter < 255) faultCounter++;
    if (faultCounter >= FAULT_LIMIT && state != STATE_FAULT) {
      if (state == STATE_PUMPING) {
        stopPump("sensor fault");
      } else {
        setPump(false);
      }
      state = STATE_FAULT;
      Serial.println(F("[FAULT] Sensor tidak valid, pompa dikunci"));
    }
    return;
  }

  faultCounter = 0;

  if (state == STATE_FAULT) {
    recoverCounter++;
    if (recoverCounter >= RECOVER_LIMIT) {
      recoverCounter = 0;
      state = STATE_IDLE;
      if (!hasPumped) {
        hasPumped = false;
      }
      pumpEnd = millis();
      hasPumped = true;
      Serial.println(F("[RECOVER] Sensor kembali normal"));
    }
    return;
  }

  if (state == STATE_PUMPING) {
    if (lastMoisture >= MOISTURE_OFF) {
      stopPump("target kelembaban tercapai");
      state = STATE_IDLE;
    }
    return;
  }

  if (state == STATE_IDLE) {
    bool restOk = !hasPumped || (millis() - pumpEnd >= PUMP_MIN_REST);
    if (lastMoisture < MOISTURE_ON && restOk) {
      startPump();
    }
  }
}

void printStatus() {
  Serial.print(F("RAW: "));
  Serial.print(lastRaw);
  Serial.print(F(" | Moisture: "));
  Serial.print(lastMoisture, 1);
  Serial.print(F("% | Sensor: "));
  Serial.print(lastValid ? F("OK") : F("ERROR"));
  Serial.print(F(" | State: "));
  if (state == STATE_IDLE) Serial.print(F("IDLE"));
  else if (state == STATE_PUMPING) Serial.print(F("PUMPING"));
  else Serial.print(F("FAULT"));
  Serial.print(F(" | Uptime: "));
  Serial.print(millis() / 1000UL);
  Serial.println(F("s"));
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);

  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println(F("Smart Irrigation Started"));

  for (uint8_t i = 0; i < BUFFER_SIZE; i++) {
    buffer[i] = analogRead(SENSOR_PIN);
    delay(10);
  }
  bufferCount = BUFFER_SIZE;

  ESP.wdtEnable(8000);

  unsigned long now = millis();
  lastSample = now;
  lastDecision = now;
  lastPrint = now;
}

void loop() {
  ESP.wdtFeed();
  unsigned long now = millis();

  if (state == STATE_PUMPING && (now - pumpStart >= PUMP_MAX_RUN)) {
    stopPump("batas waktu maksimum");
    state = STATE_IDLE;
  }

  if (now - lastSample >= SAMPLE_INTERVAL) {
    lastSample = now;
    sampleSensor();
  }

  if (now - lastDecision >= DECISION_INTERVAL) {
    lastDecision = now;
    evaluate();
  }

  if (now - lastPrint >= PRINT_INTERVAL) {
    lastPrint = now;
    printStatus();
  }

  yield();
}
