

#define PIN_SOIL    A0
#define PIN_RELAY   5

#define RELAY_ON    LOW
#define RELAY_OFF   HIGH

const int SOIL_DRY = 800;
const int SOIL_WET = 350;

const int THRESHOLD_ON  = 30;
const int THRESHOLD_OFF = 60;

const unsigned long READ_INTERVAL = 200;
const unsigned long PUMP_MAX_TIME = 30000;
const unsigned long PUMP_COOLDOWN = 500;
const unsigned long PUMP_LOCKOUT = 500;

const int SOIL_VALID_MIN = 150;
const int SOIL_VALID_MAX = 1024;
const int FAULT_LIMIT = 5;

bool pumpOn = false;
unsigned long pumpStart = 0;
unsigned long pumpStop = 0;
unsigned long lastRead = 0;

int soilRaw = 0;
int faultCount = 0;
bool sensorFault = false;
bool lockout = false;
unsigned long lockoutStart = 0;

int readSoilPercent() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(PIN_SOIL);
    delayMicroseconds(500);
  }
  int raw = sum / 10;
  soilRaw = raw;
  if (raw < SOIL_VALID_MIN || raw > SOIL_VALID_MAX) return -1;
  int pct = map(raw, SOIL_DRY, SOIL_WET, 0, 100);
  return constrain(pct, 0, 100);
}

void pumpControl(bool on) {
  pumpOn = on;
  digitalWrite(PIN_RELAY, on ? RELAY_ON : RELAY_OFF);
}

void setup() {
  digitalWrite(PIN_RELAY, RELAY_OFF);
  pinMode(PIN_RELAY, OUTPUT);

  Serial.begin(115200);

  digitalWrite(PIN_RELAY, RELAY_OFF);

  Serial.println("AquaSense siap.");
}

void loop() {
  unsigned long now = millis();

  if (now - lastRead < READ_INTERVAL) return;
  lastRead = now;

  int soil = readSoilPercent();

  if (soil < 0) {
    if (faultCount < FAULT_LIMIT) faultCount++;
    if (faultCount >= FAULT_LIMIT && !sensorFault) {
      sensorFault = true;
      if (pumpOn) pumpControl(false);
      Serial.println("ERROR: invalid sensor, pompa dimatikan");
    }
  } else {
    if (sensorFault) Serial.println("Sensor kembali normal");
    faultCount = 0;
    sensorFault = false;
  }

  if (lockout && now - lockoutStart >= PUMP_LOCKOUT) {
    lockout = false;
    Serial.println("Lockout selesai");
  }

  unsigned long cooldownLeft = 0;
  if (!pumpOn && pumpStop != 0 && now - pumpStop < PUMP_COOLDOWN) cooldownLeft = (PUMP_COOLDOWN - (now - pumpStop)) / 1000;

  Serial.printf("Raw: %d | Kelembapan: %d%% | Pompa: %s | Sensor: %s | Lockout: %s | Cooldown: %lus\n", soilRaw, soil, pumpOn ? "ON" : "OFF", sensorFault ? "FAULT" : "OK", lockout ? "YA" : "TIDAK", cooldownLeft);

  if (soil < 0) return;

  if (!pumpOn) {
    bool cooldownDone = (pumpStop == 0) || (now - pumpStop >= PUMP_COOLDOWN);
    if (soil < THRESHOLD_ON && cooldownDone && !lockout) {
      pumpControl(true);
    }
  } else {
    if (soil >= THRESHOLD_OFF) {
      pumpControl(false);
    } else if (now - pumpStart >= PUMP_MAX_TIME) {
      pumpControl(false);
      lockout = true;
      lockoutStart = now;
      Serial.println("WARN: pump timeout, lockout aktif");
    }
  }

}
