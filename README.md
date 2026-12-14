# ESP32 Fire Safety Gateway

An ESP32 fire-safety monitor written in **ESP-IDF (C) with FreeRTOS**. It detects flame locally and sounds a buzzer through a relay without needing WiFi or any server. It also streams sensor data over **MQTT** to a self-hosted stack (Mosquitto, Node-RED, InfluxDB, Grafana) and pushes **Telegram** alerts to a phone.

> **Prototype, not a certified alarm.** A flame-sensor module detects infrared light at short range. Do not rely on this as your only fire protection.

<!-- Replace these image files with your own (see docs/images/) -->
| Hardware | TFT in alert | Telegram alert |
|---|---|---|
| ![wiring](docs/images/wiring.jpg) | ![tft](docs/images/tft-alert.jpg) | ![telegram](docs/images/telegram.png) |

| Live dashboard (Node-RED) | History (Grafana) |
|---|---|
| ![dashboard](docs/images/dashboard.png) | ![grafana](docs/images/grafana.png) |

## Features
- **Local fail-safe alarm:** flame detection and the buzzer relay run on the ESP32 and keep working if WiFi, the broker or the server is down.
- **Debounce and hysteresis:** a flame must be seen on 2 consecutive 200 ms reads (about 400 ms) to confirm, and must be absent for 5 s before the alarm clears, so the buzzer doesn't flicker.
- **Touch "silence" button:** silences the buzzer for 2 minutes while the alert stays active everywhere else. It re-arms automatically.
- **Three alert levels:** 0 OK, 1 WARNING (temperature above 35 °C), 2 CRITICAL (flame).
- **Instant publish on state change:** the alert level is published the moment it changes, not on the next 5 s timer.
- **Device-offline detection:** MQTT Last Will publishes `offline` if the ESP32 disappears, and Node-RED alerts on it.
- **Self-written drivers:** DHT11 (bit-banged single-wire), BMP280 (I2C with Bosch compensation maths), ST7735 (SPI with a DMA frame buffer and built-in font).
- **Dashboards and history:** Node-RED live dashboard, InfluxDB time-series storage, Grafana charts.

## Architecture

```mermaid
flowchart LR
  S[Flame, DHT11, BMP280, Touch] --> E[ESP32 firmware ESP-IDF and FreeRTOS]
  E --> R[Relay and buzzer]
  E --> T[ST7735 TFT]
  E -->|MQTT over WiFi| M[Mosquitto broker]
  M --> N[Node-RED]
  N --> D[Live dashboard]
  N --> TG[Telegram bot]
  N --> I[(InfluxDB)]
  I --> G[Grafana]
```

The alarm path (sensor to relay) never leaves the ESP32. Everything to the right of the broker is monitoring and notification.

## Protocols and technologies

| Layer | What is used |
|---|---|
| Wireless | WiFi 802.11 b/g/n, 2.4 GHz, station mode (ESP-IDF `esp_wifi`) |
| Messaging | **MQTT 3.1.1** over TCP (ESP-IDF `esp-mqtt` client, Eclipse Mosquitto broker) |
| MQTT QoS | Readings: QoS 0. Status and Last Will: QoS 1, retained. Keepalive 15 s |
| Payload | JSON |
| Sensors | **I2C** (BMP280, 100 kHz, address 0x76), **single-wire timed protocol** (DHT11, bit-banged), digital GPIO (flame, touch) |
| Display | **SPI** (ST7735, 20 MHz, DMA, SPI3/VSPI host) |
| Actuator | GPIO to a 5 V relay module driving an active buzzer |
| RTOS | **FreeRTOS** (via ESP-IDF): tasks, priorities, mutex |
| Notifications | Telegram Bot API over HTTPS (called from Node-RED) |
| Storage | InfluxDB 2 (Flux), written over HTTP from Node-RED |
| Visualisation | Node-RED Dashboard, Grafana (Flux queries) |
| Deployment | Docker Compose |
| Build | PlatformIO, `espressif32@6.9.0` (ESP-IDF 5.3.x), C |

## Firmware design (FreeRTOS)

| Task | Priority | Period | Job |
|---|---|---|---|
| `safety` | 5 (highest) | 200 ms | Reads the flame pin, applies debounce and hysteresis, computes the alert level, drives the buzzer relay, handles touch silence. No network calls. |
| `sensors` | 4 | 2 s | Reads DHT11 and BMP280 |
| `network` | 3 | 200 ms | WiFi supervision with exponential backoff (2 s up to 60 s), MQTT start, publishes every 5 s or on a level change |
| `display` | 2 | 500 ms | Draws the TFT frame in RAM and flushes it over SPI |

Shared sensor data sits in one struct protected by a **FreeRTOS mutex**. The safety task is created first and has the highest priority so a slow WiFi or MQTT problem can never delay the alarm. WiFi is started without blocking.

MQTT reconnection uses the esp-mqtt client's automatic reconnect at a fixed 5 s interval. The WiFi layer uses exponential backoff.

## MQTT topics

| Topic | Direction | Content |
|---|---|---|
| `gateway/room1/readings` | ESP32 to broker | JSON every 5 s, and immediately when the level changes |
| `gateway/room1/status` | ESP32 to broker | `online` (retained, on connect) / `offline` (retained Last Will) |

```json
{"temp":27.4,"hum":54.0,"pressure":1012.0,"flame":0,"level":0,"silenced":0,"rssi":-60}
```

## Alert levels

| Level | Condition | Buzzer | Telegram |
|---|---|---|---|
| 2 CRITICAL | Flame confirmed | On (unless silenced) | Immediately, repeated every 1 min while active |
| 1 WARNING | Temperature above 35 °C | Off | On entering, repeated every 15 min |
| 0 OK | Otherwise | Off | "Cleared" message when returning from an alert |
| Offline | MQTT Last Will fires | n/a | Immediately, plus "back online" |

## Hardware

DOIT ESP32 DevKit V1, DHT11, BMP280, ST7735 1.8" SPI TFT (128x160), flame sensor module, TTP223 touch module, 1-channel 5 V relay module, active 5 V buzzer.

| Part | Part pin | ESP32 GPIO |
|---|---|---|
| DHT11 | DATA | 4 |
| BMP280 | SDA / SCL | 21 / 22 |
| ST7735 | CS / RST / DC | 5 / 17 / 16 |
| ST7735 | MOSI / SCK | 23 / 18 |
| Flame sensor | DO | 27 |
| Touch (TTP223) | OUT | 32 |
| Relay | IN | 25 |
| Buzzer | + to relay NO, relay COM to 5 V, buzzer - to GND | |

Sensors, TFT and touch run from 3.3 V. The relay module and buzzer run from the 5 V (VIN) rail. All grounds are common.

## Getting started

### 1. Firmware
1. Install VS Code and the PlatformIO extension.
2. Copy `src/secrets.h.example` to `src/secrets.h` and fill in your WiFi (2.4 GHz) and the server's IP.
3. If your relay is active-low or your flame module outputs the opposite level, edit `src/config.h` (`RELAY_ON`/`RELAY_OFF`, `FLAME_ACTIVE_LEVEL`).
4. Build and upload, then open the serial monitor at 115200 baud.

### 2. Server stack
```
cd server
docker compose up -d
```
Services: Mosquitto (1883), Node-RED (1880), InfluxDB (8086), Grafana (3000). The credentials in `docker-compose.yml` are demo values for a local network. Change them before using this anywhere else.

### 3. Node-RED
1. Install `node-red-dashboard`, `node-red-contrib-telegrambot`, `node-red-contrib-influxdb` from the palette manager.
2. Import `node-red/flows.json` (menu, Import).
3. Create your own Telegram bot with @BotFather, add its token to the Telegram sender node, and set your chat ID in the alert functions. Add an InfluxDB token with write access to the `sensors` bucket.

### 4. Grafana
Add an InfluxDB data source (query language Flux, URL `http://influxdb:8086`, your org, a read token, bucket `sensors`), then build panels such as:
```
from(bucket: "sensors")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) => r._measurement == "readings" and r._field == "temp")
```

## Test results

| Test | Result |
|---|---|
| Flame to buzzer (local) | TBD ms |
| Flame to Telegram message | TBD s (average of N runs) |
| Buzzer with WiFi off | Works / not tested |
| Offline alert after unplugging | TBD s |

(Replace TBD with your measured numbers before publishing.)

## Repository layout
```
.
├── README.md
├── platformio.ini
├── CMakeLists.txt
├── sdkconfig.defaults
├── src/
│   ├── main.c
│   ├── config.h
│   ├── secrets.h.example
│   ├── dht11.c / dht11.h
│   ├── bmp280.c / bmp280.h
│   └── st7735.c / st7735.h
├── server/
│   ├── docker-compose.yml
│   └── mosquitto/config/mosquitto.conf
├── node-red/flows.json
└── docs/images/
```

## Limitations and next steps
- Plain MQTT without TLS or a login, intended for a trusted local network only.
- No offline buffering: readings sent while the broker is unreachable are dropped (the local alarm still works).
- The flame sensor module is prototype grade, and the DHT11 has low accuracy.
- Possible extensions: MQTT username/password and TLS, OTA updates, LittleFS buffering, a vibration-based tamper sensor.

## License
MIT. See `LICENSE`.
