<div align="center">

# IoT Projects Documentation

**Labschool Project** &nbsp;•&nbsp; **ToT Project**

</div>

## Daftar Isi

| Bagian | Project | Board |
| :-- | :-- | :-- |
| [Bagian A](#labschool) | **Labschool Project** | ESP8266 NodeMCU |
| &nbsp;&nbsp;↳ [A1](#a1-irrigation-system) | Irrigation System | ESP8266 NodeMCU |
| &nbsp;&nbsp;↳ [A2](#a2-hydroponic-water-level-system) | Hydroponic Water Level System | ESP8266 NodeMCU |
| &nbsp;&nbsp;↳ [A3](#a3-parking-gate-system) | Parking Gate System | ESP8266 NodeMCU |
| &nbsp;&nbsp;↳ [A4](#a4-parking-slot-detection-system) | Parking Slot Detection System | ESP8266 NodeMCU |
| [Bagian B](#tot) | **ToT Project** | ESP32 DevKit V1 |
| &nbsp;&nbsp;↳ [B1](#b1-smart-learning-signal-station) | Smart Learning Signal Station | ESP32 DevKit V1 |
| &nbsp;&nbsp;↳ [B2](#b2-package-condition-box) | Package Condition Box | ESP32 DevKit V1 |
| &nbsp;&nbsp;↳ [B3](#b3-irrigation-system-v2) | Irrigation System v2 | ESP8266 NodeMCU |

<br><br><br>

---
---

<a id="labschool"></a>

<div align="center">

# BAGIAN A: LABSCHOOL PROJECT

</div>

---
---

## ESP8266 30 Pin NodeMCU Pin-Out

![Pinout ESP8266 NodeMCU](https://github.com/NugrohoESBB/projectToT/blob/main/esp8266-nodemcu-pinout.jpg)

<br>

---

<a id="a1-irrigation-system"></a>

## A1. Irrigation System

**Run Website:** not available

### Schematic

![Wiring Irrigation System](https://github.com/NugrohoESBB/projectToT/blob/main/irrigationSystem/Wiring%20Irrigation%20System.jpg)

### Documentation

#### Soil Moisture Sensor → ESP8266 NodeMCU

| PIN Soil | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `DATA` | Communication | `A0` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `3.3V` |

#### Relay 1 Channel → ESP8266 NodeMCU

| PIN Relay | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `IN` | Communication | `D1 (GPIO5)` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `3.3V` |

#### Water Pump & Battery → Relay 1 Channel

| PIN Water Pump & Battery | Type | Pin Relay & Battery |
| :-- | :-- | :-- |
| `VCC` | Power | `NO` |
| `VCC Battery` | Power | `COM` |
| `GND` | Ground | `GND Battery` |

#### Buzzer → ESP8266 NodeMCU

| PIN Buzzer | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `VCC` | Power & Communication | `D2 (GPIO4)` |
| `GND` | Ground | `GND` |

#### Buzzer → WeMos D1 Mini (3 Pin Version)

| PIN Buzzer | Type | Pin WeMos D1 Mini |
| :-- | :-- | :-- |
| `DATA` | Communication | `D2 (GPIO4)` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `5V` |

#### LED Traffic Light → ESP8266 NodeMCU

| PIN LED | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `Red` | Power & Communication | `D5 (GPIO14)` |
| `Yellow` | Power & Communication | `D6 (GPIO12)` |
| `Green` | Power & Communication | `D7 (GPIO13)` |
| `GND` | Ground | `GND` |

#### Formula: membaca soil moisture sensor dalam persen

```c++
int readSoilPercent() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(PIN_SOIL);
    delay(5);
  }
  int raw = sum / 10;
  int pct = map(raw, SOIL_DRY, SOIL_WET, 0, 100);
  return constrain(pct, 0, 100);
}
```

<br>

---

<a id="a2-hydroponic-water-level-system"></a>

## A2. Hydroponic Water Level System

**Run Website:** not available

### Schematic

![Wiring Hydroponic Water Level](https://github.com/NugrohoESBB/projectToT/blob/main/hydroponicWaterLevel/Wiring%20Hydroponic%20Water%20Level.jpg)

### Documentation

#### Water Level Sensor → ESP8266 NodeMCU

| PIN Water Level | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `DATA` | Communication | `A0` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `D0 (GPIO16)` |

#### Relay 1 Channel → ESP8266 NodeMCU

| PIN Relay | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `IN` | Communication | `D1 (GPIO5)` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `3.3V` |

#### Water Pump & Battery → Relay 1 Channel

| PIN Water Pump & Battery | Type | Pin Relay & Battery |
| :-- | :-- | :-- |
| `VCC` | Power | `NO` |
| `VCC Battery` | Power | `COM` |
| `GND` | Ground | `GND Battery` |

#### Buzzer → ESP8266 NodeMCU

| PIN Buzzer | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `VCC` | Power & Communication | `D2 (GPIO4)` |
| `GND` | Ground | `GND` |

#### Buzzer → WeMos D1 Mini (3 Pin Version)

| PIN Buzzer | Type | Pin WeMos D1 Mini |
| :-- | :-- | :-- |
| `DATA` | Communication | `D2 (GPIO4)` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `5V` |

#### LED Traffic Light → ESP8266 NodeMCU

| PIN LED | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `Red` | Power & Communication | `D5 (GPIO14)` |
| `Yellow` | Power & Communication | `D6 (GPIO12)` |
| `Green` | Power & Communication | `D7 (GPIO13)` |
| `GND` | Ground | `GND` |

#### Formula: membaca water level dalam persen

```c++
int readLevelPercent() {
  digitalWrite(PIN_SENSOR_PWR, HIGH);
  delay(50);
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(PIN_LEVEL);
    delay(5);
  }
  digitalWrite(PIN_SENSOR_PWR, LOW);
  int raw = sum / 10;
  int pct = map(raw, LEVEL_EMPTY, LEVEL_FULL, 0, 100);
  return constrain(pct, 0, 100);
}
```

<br>

---

<a id="a3-parking-gate-system"></a>

## A3. Parking Gate System

**Run Website:** not available

### Schematic

![Wiring Parking Gate](https://github.com/NugrohoESBB/projectToT/blob/main/parkingGate/parking%20system.png)

### Schematic (Powerbank Version)

![Wiring Parking Gate Powerbank](https://github.com/NugrohoESBB/projectToT/blob/main/parkingGate/parking%20system%20(powerbank%20version).png)

### Documentation

#### HC-SR04 (Ultrasonic Sensor) → ESP8266 NodeMCU

| PIN HC-SR04 | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `ECHO` | Communication | `D2 (GPIO4)` |
| `TRIG` | Communication | `D1 (GPIO5)` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `5V` |

#### Servo → ESP8266 NodeMCU

| PIN Servo | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `DATA (Orange)` | Communication | `D5 (GPIO14)` |
| `GND (Brown)` | Ground | `GND` |
| `VCC (Red)` | Power | `5V` |

#### Formula: membaca jarak (cm) dari sensor ultrasonic

```c++
float readDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duration = pulseIn(PIN_ECHO, HIGH, 30000);
  if (duration == 0) {
    return 999.0;
  }
  return duration * 0.0343 / 2.0;
}
```

<br>

---

<a id="a4-parking-slot-detection-system"></a>

## A4. Parking Slot Detection System

**Run Website:** not available

### Schematic

![Wiring Parking Slot](https://github.com/NugrohoESBB/projectToT/blob/main/parkingSlot/parking%20slot%20detection.png)

### Schematic (Powerbank Version)

![Wiring Parking Slot Powerbank](https://github.com/NugrohoESBB/projectToT/blob/main/parkingSlot/parking%20slot%20detection%20(powerbank%20version).png)

### Documentation

#### IR Sensor → ESP8266 NodeMCU

| PIN IR Sensor | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `DATA` | Communication | `D5 (GPIO14)` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `3.3V or 5V` |

#### LCD 16x2 with I2C → ESP8266 NodeMCU

| PIN LCD | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `SDA` | Communication Serial | `D2 (SDA)` |
| `SCL` | Communication Serial | `D1 (SCL)` |
| `GND` | Ground | `GND` |
| `5V` | VCC | `5V` |

#### LED Traffic Light → ESP8266 NodeMCU

| PIN LED | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `Red` | Power & Communication | `D6 (GPIO12)` |
| `Yellow` | Power & Communication | `D7 (GPIO13)` |
| `Green` | Power & Communication | `D0 (GPIO16)` |
| `GND` | Ground | `GND` |

### Troubleshooting: LCD Initialization Error on ESP8266

Saat compile sketch ESP8266, salah satu error berikut bisa muncul karena perbedaan versi library `LiquidCrystal_I2C`.

| Error | Solusi |
| :-- | :-- |
| `error: 'class LiquidCrystal_I2C' has no member named 'init'` | Ganti `lcd.init();` dengan `lcd.begin();` |
| `error: 'class LiquidCrystal_I2C' has no member named 'begin'` | Ganti `lcd.begin();` dengan `lcd.init();` |

<br><br><br><br>

---
---
---

<a id="tot"></a>

<div align="center">

# BAGIAN B: TOT PROJECT

</div>

---
---
---

## ESP32 30 Pin DevKit V1 Pin-Out

![Pinout ESP32 DevKit V1](https://github.com/NugrohoESBB/projectToT/blob/main/ESP32-DevKit-V1-Pinout-Diagram.png)

<br>

---

<a id="b1-smart-learning-signal-station"></a>

## B1. Smart Learning Signal Station

**Run Website:** not available

Project IoT berbasis ESP32 yang menggabungkan display OLED, sensor suhu dan kelembapan, sensor gerak, sensor cahaya, signal bar 5 LED, buzzer, serta relay untuk mengontrol USB Lamp.

### Schematic

![Wiring Smart Learning Signal Station](https://github.com/NugrohoESBB/allProjectIoT/blob/main/projectToT/learningSignalStation/smart%20learning%20signal%20station.png)

### Schematic (Breadboard Version)

![Wiring Smart Learning Signal Station Breadboard](https://github.com/NugrohoESBB/allProjectIoT/blob/main/projectToT/learningSignalStation/smart%20learning%20signal%20station%20(breadboard%20version).png)

### Documentation

#### Power Rail → ESP32 DevKit

| PIN ESP32 | Type | Connected To |
| :-- | :-- | :-- |
| `3V3` | Power 3.3V | Plus (+) breadboard rail |
| `GND` | Ground | Minus (-) breadboard rail |
| `VIN` | Power 5V | VCC Relay, NO Relay, Battery (+) |

> **Warning:** Jangan hubungkan `VIN (5V)` ke rail plus breadboard 3.3V. `VIN` hanya untuk relay dan baterai.

#### OLED 0.96" I2C → ESP32 DevKit

| PIN OLED | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC` | Power | `3.3V (rail +)` |
| `GND` | Ground | `GND (rail -)` |
| `SDA` | Communication Serial | `D21 (GPIO21)` |
| `SCL` | Communication Serial | `D22 (GPIO22)` |

#### DHT22 → ESP32 DevKit

| PIN DHT22 | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC (+)` | Power | `3.3V (rail +)` |
| `DATA (out)` | Communication Digital | `D26 (GPIO26)` |
| `GND (-)` | Ground | `GND (rail -)` |

#### PIR Motion Sensor → ESP32 DevKit

| PIN PIR | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC` | Power | `3.3V (rail +)` |
| `OUT` | Communication Digital | `D27 (GPIO27)` |
| `GND` | Ground | `GND (rail -)` |

> **Note:** PIR membutuhkan 30 sampai 60 detik untuk kalibrasi awal setelah diberi daya.

#### LDR Light Sensor → ESP32 DevKit

LDR dirangkai sebagai pembagi tegangan (voltage divider) dengan resistor.

| PIN LDR | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `Leg 1` | Power | `3.3V (rail +)` |
| `Leg 2` | Communication Analog | `D34 (GPIO34)` |
| `Resistor 220 Ω (between Leg 2 and GND)` | Ground | `GND (rail -)` |

> **Note:** Jangan hubungkan LDR langsung ke plus dan minus tanpa resistor.

#### LED Signal Bar → ESP32 DevKit

Setiap LED wajib memakai resistor 220 Ω dengan pola:
`GPIO → anoda (kaki panjang) → katoda (kaki pendek) → resistor 220 Ω → GND`.

| PIN LED | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `LED 1 Red (Anode)` | Power & Communication | `D13 (GPIO13)` |
| `LED 2 Yellow (Anode)` | Power & Communication | `D25 (GPIO25)` |
| `LED 3 Green (Anode)` | Power & Communication | `D14 (GPIO14)` |
| `LED 4 Blue (Anode)` | Power & Communication | `D15 (GPIO15)` |
| `LED 5 White (Anode)` | Power & Communication | `D4 (GPIO4)` |
| `Cathode (all LED)` | Ground | `Resistor 220 Ω then GND (rail -)` |

#### Buzzer → ESP32 DevKit

| PIN Buzzer | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `Red (+)` | Power & Communication | `D18 (GPIO18)` |
| `Black (-)` | Ground | `GND (rail -)` |

> **Note:** Jangan hubungkan kabel merah buzzer ke rail plus, karena buzzer akan menyala terus.

#### Relay Module → ESP32 DevKit

| PIN Relay | Type | Pin ESP32 DevKit / Connected To |
| :-- | :-- | :-- |
| `VCC` | Power | `VIN (5V)` |
| `GND` | Ground | `GND (rail -)` |
| `IN1` | Communication Digital | `D19 (GPIO19)` |
| `NO (Normally Open)` | Power Switch Input | `VIN (5V)` |
| `COM (Common)` | Power Switch Output | `USB Female Connector (red wire, +5V)` |
| `NC (Normally Closed)` | Not Used | `-` |

#### USB Female Connector (USB Lamp) → Relay & ESP32 DevKit

| PIN USB Female | Type | Connected To |
| :-- | :-- | :-- |
| `Red (+5V / VBUS)` | Power | `COM Relay` |
| `Black (GND)` | Ground | `GND (rail -)` |

> **Note:** Jalur 5V ke lampu harus melewati relay (`NO` dan `COM`). Jika `VIN` disambung langsung ke konektor, lampu akan menyala terus.

#### Battery Holder → ESP32 DevKit

| PIN Battery Holder | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `Red (+)` | Power | `VIN (5V)` |
| `Black (-)` | Ground | `GND (rail -)` |

<br>

### Library Installation (Arduino IDE)

Kode program memakai 7 header. Tiga di antaranya sudah bawaan ESP32 dan empat library perlu diinstall.

| Header | Library | Author | Perlu Install? |
| :-- | :-- | :-- | :-- |
| `WiFi.h` | WiFi | Espressif (ESP32 core) | Tidak, sudah bawaan |
| `WebServer.h` | WebServer | Espressif (ESP32 core) | Tidak, sudah bawaan |
| `Wire.h` | Wire | Espressif (ESP32 core) | Tidak, sudah bawaan |
| `WiFiManager.h` | WiFiManager | tablatronix | **Ya** |
| `DHT.h` | DHT sensor library | Adafruit | **Ya** |
| `Adafruit_GFX.h` | Adafruit GFX Library | Adafruit | **Ya** |
| `Adafruit_SSD1306.h` | Adafruit SSD1306 | Adafruit | **Ya** |

Library pendukung (dependency) yang ikut dibutuhkan:

| Library | Dibutuhkan Oleh | Keterangan |
| :-- | :-- | :-- |
| Adafruit Unified Sensor | DHT sensor library | Wajib, jika tidak ada akan error `Adafruit_Sensor.h` |
| Adafruit BusIO | Adafruit SSD1306 / GFX | Biasanya ikut terinstall otomatis |

#### Step 1: Install Board ESP32

1. Install **Arduino IDE versi 1.8.19** dari arduino.cc/en/software
2. Buka **File > Preferences**, isi **Additional boards manager URLs** dengan:

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

> **Catatan:** Jika kolom tersebut sudah berisi URL lain (misalnya ESP8266), pisahkan setiap URL dengan koma. Contoh:
>
> ```text
> http://arduino.esp8266.com/stable/package_esp8266com_index.json,https://espressif.github.io/arduino-esp32/package_esp32_index.json
> ```
>
> Jika ada URL lama `https://dl.espressif.com/dl/package_esp32_index.json`, ganti dengan URL baru di atas.

3. Buka **Tools > Board > Boards Manager**, cari `esp32`, lalu install **esp32 by Espressif Systems**.

#### Step 2: Install Library

1. Buka **Tools > Manage Libraries** (atau tekan `Ctrl+Shift+I`).
2. Cari dan install satu per satu:

   | Cari di Library Manager | Pilih |
   | :-- | :-- |
   | `WiFiManager` | WiFiManager by tablatronix |
   | `DHT sensor library` | DHT sensor library by Adafruit |
   | `Adafruit Unified Sensor` | Adafruit Unified Sensor by Adafruit |
   | `Adafruit GFX Library` | Adafruit GFX Library by Adafruit |
   | `Adafruit SSD1306` | Adafruit SSD1306 by Adafruit |

3. Jika muncul pop-up dependency, pilih **Install all**.

> **Catatan Library `WebServer.h`:** `WebServer.h` bukan library terpisah di Library Manager. File ini baru tersedia setelah paket board **esp32 by Espressif Systems** terinstall dan board ESP32 dipilih di **Tools > Board**. Jika tidak ada di Library Manager, itu normal.

Cara mengecek `WebServer.h` sudah ada:

1. Pilih board **ESP32 Dev Module** di **Tools > Board**.
2. Buka **File > Examples**, lalu cari kelompok **Examples for ESP32 Dev Module > WebServer**. Jika contoh `HelloServer` muncul, `WebServer.h` sudah tersedia.
3. Lokasi file di Windows: `C:\Users\<nama-user>\AppData\Local\Arduino15\packages\esp32\hardware\esp32\<versi>\libraries\WebServer`.

#### Step 3: Upload Kode

1. Simpan sketch dalam folder dengan nama yang sama dengan file `.ino`. Contoh: `smart_learning_signal_station/smart_learning_signal_station.ino`.
2. Pilih **Tools > Board > esp32 > ESP32 Dev Module**.
3. Sambungkan ESP32 ke USB, lalu pilih **Tools > Port** yang sesuai.
4. Klik **Verify** (ikon centang) untuk cek kode *(langkah ini bisa dilewati)*.
5. Klik **Upload** (ikon panah).
6. Buka **Tools > Serial Monitor** dengan baud rate `115200`.

### Troubleshooting Library

| Error / Masalah | Penyebab | Solusi |
| :-- | :-- | :-- |
| `WiFiManager.h: No such file or directory` | Library WiFiManager belum terinstall | Install WiFiManager by tablatronix |
| `Adafruit_Sensor.h: No such file or directory` | Dependency DHT belum ada | Install Adafruit Unified Sensor |
| `Adafruit_GFX.h` atau `Adafruit_SSD1306.h` tidak ditemukan | Library OLED belum terinstall | Install Adafruit GFX Library dan Adafruit SSD1306 |
| `WebServer.h: No such file or directory` | Board yang dipilih bukan ESP32 (misalnya ESP8266 atau Arduino) | Pilih Tools > Board > esp32 > ESP32 Dev Module |
| `WebServer.h: No such file or directory` | Paket board esp32 belum terinstall atau belum selesai terunduh | Install esp32 by Espressif Systems di Boards Manager, lalu restart Arduino IDE |
| `WebServer.h` error aneh (misalnya `http_parser.h` tidak ditemukan) | Ada library WebServer manual di `Documents/Arduino/libraries` yang bentrok dengan bawaan board | Hapus folder WebServer di `Documents/Arduino/libraries`, lalu restart Arduino IDE |
| `WebServer.h` tidak terbaca padahal board benar | Ada file bernama `WebServer.h` di folder sketch yang menimpa bawaan | Ganti nama atau pindahkan file tersebut, lalu Verify ulang |
| `Failed to connect to ESP32: Timed out waiting for packet header` | ESP32 belum masuk mode upload | Tahan tombol **BOOT** saat proses upload dimulai |
| Port COM tidak muncul | Kabel USB hanya untuk charging atau driver belum ada | Ganti kabel data, install driver CP210x atau CH340 |
| OLED tidak menyala | Alamat I2C atau wiring salah | Cek SDA ke D21, SCL ke D22, dan alamat `0x3C` di kode |

<br>

---

<a id="b2-package-condition-box"></a>

## B2. Package Condition Box

**Run Website:** not available

Project IoT berbasis ESP32 untuk memantau kondisi paket selama pengiriman, yang menggabungkan display OLED, sensor suhu dan kelembapan, sensor guncangan (MPU6050), sensor cahaya, RFID untuk membuka kunci, load cell dengan HX711 untuk berat paket, reed switch dan magnet untuk status tutup box, 3 LED indikator, buzzer, serta relay untuk mengontrol kunci box.

### Schematic

![Wiring Package Condition Box](https://github.com/NugrohoESBB/allProjectIoT/blob/main/projectToT/packageConditionBox/package%20condition%20box.png)

### Documentation

#### Power Rail → ESP32 DevKit

| PIN ESP32 | Type | Connected To |
| :-- | :-- | :-- |
| `3V3` | Power 3.3V | Plus (+) breadboard rail |
| `GND` | Ground | Minus (-) breadboard rail |

> **Note:** Pasang ESP32 di ujung breadboard dan pastikan ESP32 belum tersambung ke USB saat merakit.

#### OLED 0.96" I2C → ESP32 DevKit

| PIN OLED | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC` | Power | `3.3V (rail +)` |
| `GND` | Ground | `GND (rail -)` |
| `SDA` | Communication Serial | `D26 (GPIO26)` |
| `SCL` | Communication Serial | `D27 (GPIO27)` |

#### MPU6050 (Sensor Guncangan) → ESP32 DevKit

MPU6050 berbagi jalur I2C yang sama dengan OLED, jadi SDA dan SCL dipasang paralel (satu baris breadboard).

| PIN MPU6050 | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC` | Power | `3.3V (rail +)` |
| `GND` | Ground | `GND (rail -)` |
| `SDA` | Communication Serial | `D26 (GPIO26)` (satu titik dengan SDA OLED) |
| `SCL` | Communication Serial | `D27 (GPIO27)` (satu titik dengan SCL OLED) |
| `ADO` | Address Select | `GND (rail -)` |
| `INT` | Not Used | `-` |

> **Note:** Pin `ADO` wajib ke GND agar alamat MPU6050 (`0x68`) tidak bentrok dengan OLED (`0x3C`).

#### DHT22 → ESP32 DevKit

| PIN DHT22 | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC (+)` | Power | `3.3V (rail +)` |
| `OUT` | Communication Digital | `D15 (GPIO15)` |
| `GND (-)` | Ground | `GND (rail -)` |

#### RFID RC522 → ESP32 DevKit

| PIN RC522 | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `SDA (SS)` | Communication SPI | `D21 (GPIO21)` |
| `SCK` | Communication SPI | `D18 (GPIO18)` |
| `MOSI` | Communication SPI | `D23 (GPIO23)` |
| `MISO` | Communication SPI | `D19 (GPIO19)` |
| `RST` | Communication Digital | `D4 (GPIO4)` |
| `3.3V` | Power | `3.3V (rail +)` |
| `GND` | Ground | `GND (rail -)` |
| `IRQ` | Not Used | `-` (dibiarkan kosong) |

#### LDR Light Sensor Module → ESP32 DevKit

| PIN Modul LDR | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC` | Power | `3.3V (rail +)` |
| `AO` | Communication Analog | `D34 (GPIO34)` |
| `GND` | Ground | `GND (rail -)` |

#### HX711 & Load Cell → ESP32 DevKit

| PIN HX711 | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `VCC` | Power | `3.3V (rail +)` |
| `GND` | Ground | `GND (rail -)` |
| `DT` | Communication Digital | `D33 (GPIO33)` |
| `SCK` | Communication Digital | `D32 (GPIO32)` |

Load Cell → HX711:

| Kabel Load Cell | Pin HX711 |
| :-- | :-- |
| Merah | `E+` |
| Hitam | `E-` |
| Putih | `A-` |
| Hijau | `A+` |

> **Note:** Warna kabel load cell berbeda tiap produsen, jadi cocokkan dengan label atau datasheet. Kosongkan platform timbangan setiap kali box dinyalakan.

#### Reed Switch & Magnet → ESP32 DevKit

| PIN Reed Switch | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `Kaki 1` | Communication Digital | `D16 (GPIO16)` |
| `Kaki 2` | Ground | `GND (rail -)` |

> **Note:** Pasang reed switch di badan box dan magnet di tutup, sejajar satu sama lain. Saat tutup tertutup, keduanya harus berdekatan agar sistem membaca "tertutup".

#### LED Indicator → ESP32 DevKit

Setiap LED wajib memakai resistor 220 Ω dengan pola:
`GPIO → anoda (kaki panjang) → katoda (kaki pendek) → resistor 220 Ω → GND`.

| PIN LED | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `LED 1 Green (Anode)` | Power & Communication | `D17 (GPIO17)` |
| `LED 2 Red (Anode)` | Power & Communication | `D13 (GPIO13)` |
| `LED 3 Yellow (Anode)` | Power & Communication | `D14 (GPIO14)` |
| `Cathode (all LED)` | Ground | `Resistor 220 Ω then GND (rail -)` |

#### Buzzer → ESP32 DevKit

| PIN Buzzer | Type | Pin ESP32 DevKit |
| :-- | :-- | :-- |
| `Positif (+)` | Power & Communication | `D2 (GPIO2)` |
| `Negatif (-)` | Ground | `GND (rail -)` |

> **Note:** Jangan hubungkan kaki positif buzzer ke rail plus, karena buzzer akan berbunyi terus.

#### Relay Module → ESP32 DevKit

| PIN Relay | Type | Pin ESP32 DevKit / Connected To |
| :-- | :-- | :-- |
| `VCC` | Power | `3.3V (rail +)`, atau `VIN (5V)` jika modul relay butuh 5V |
| `GND` | Ground | `GND (rail -)` |
| `IN` | Communication Digital | `D25 (GPIO25)` |
| `COM` dan `NO` | Power Switch | Rangkaian kunci box, sesuai rancangan box |

> **Note:** Relay bekerja sebagai saklar. Saat ESP32 memberi sinyal ke `IN`, `COM` tersambung ke `NO` dan kunci terbuka. Cek spesifikasi modul relay sebelum memilih 3.3V atau 5V.

<!-- ### Library Installation (Arduino IDE)

| Header | Library | Author | Perlu Install? |
| :-- | :-- | :-- | :-- |
| `Wire.h`, `SPI.h` | Wire, SPI | Espressif (ESP32 core) | Tidak, sudah bawaan |
| `Adafruit_GFX.h` | Adafruit GFX Library | Adafruit | **Ya** |
| `Adafruit_SSD1306.h` | Adafruit SSD1306 | Adafruit | **Ya** |
| `DHT.h` | DHT sensor library | Adafruit | **Ya** |
| `MFRC522.h` | MFRC522 | GithubCommunity (miguelbalboa) | **Ya** |
| `HX711.h` | HX711 | Bogdan Necula (bogde) | **Ya** |
| `MPU6050.h` | sesuai library yang dipakai di kode | - | **Ya** |

### Troubleshooting B2

| Error / Masalah | Penyebab | Solusi |
| :-- | :-- | :-- |
| OLED atau MPU6050 tidak terdeteksi | SDA/SCL tidak satu baris, atau `ADO` tidak ke GND | Cek SDA ke D26, SCL ke D27, dan `ADO` ke GND |
| I2C tidak jalan padahal wiring benar | Pin I2C bukan default ESP32 (21/22) | Pakai `Wire.begin(26, 27);` di kode |
| RFID tidak membaca kartu | Wiring SPI salah atau RC522 diberi 5V | Cek SDA, SCK, MOSI, MISO, RST, dan pakai 3.3V |
| Buzzer berbunyi terus | Kaki positif tersambung ke rail plus | Pindahkan kaki positif ke D2 |
| Berat load cell tidak stabil | Platform tidak kosong saat boot atau kabel E/A tertukar | Kosongkan platform saat dinyalakan, cek warna kabel |
| Reed switch selalu terbaca terbuka | Magnet tidak sejajar | Dekatkan dan sejajarkan magnet dengan reed switch | -->

<br>

---

<a id="b3-irrigation-system-v2"></a>

## B3. Irrigation System v2

**Run Website:** not available

### Schematic

![Wiring Package Condition Box](https://github.com/NugrohoESBB/allProjectIoT/blob/main/irrigationSystemToT041126/schematic.png)

### Documentation

#### Soil Moisture Sensor → ESP8266 NodeMCU

| PIN Soil | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `DATA` | Communication | `A0` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `3.3V` |

#### Relay 1 Channel → ESP8266 NodeMCU

| PIN Relay | Type | Pin ESP8266 NodeMCU |
| :-- | :-- | :-- |
| `IN` | Communication | `D1 (GPIO5)` |
| `GND` | Ground | `GND` |
| `VCC` | Power | `5V` |

#### Water Pump & Battery → Relay 1 Channel

| PIN Water Pump & Battery | Type | Pin Relay & Battery |
| :-- | :-- | :-- |
| `VCC` | Power | `NO` |
| `VCC Battery` | Power | `COM` |
| `GND` | Ground | `GND Battery` |

<br><br>

---

<div align="center">

**NUBARA © Nugroho Eko S Batubara 2020 - 2026. All Rights Reserved.**

</div>

