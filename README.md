# 🔥 ESP32 Fire Safety Gateway and IoT Monitoring System

**An IoT-Based Fire Detection, Environmental Monitoring and Remote Alert System using ESP32, ESP-IDF, FreeRTOS and MQTT.**

The ESP32 Fire Safety Gateway is an embedded IoT project designed to detect flame conditions, monitor environmental parameters and provide real-time local and remote alerts.

Developed using **Embedded C, ESP-IDF and FreeRTOS**, the system integrates multiple sensors with an ESP32 microcontroller. It provides local buzzer alerts, TFT-based monitoring, MQTT communication, Telegram notifications and web-based dashboards.

The backend monitoring platform uses **Eclipse Mosquitto, Node-RED, InfluxDB and Grafana**, deployed through Docker Compose.

> ⚠️ **Safety Notice:** This is an educational prototype, not a certified fire alarm. It must not replace certified smoke detectors or approved fire protection equipment.

---

## 📌 1. Project Overview

The system continuously monitors:

- Temperature
- Relative humidity
- Atmospheric pressure
- Flame detection
- Gateway connectivity
- Alert status

When a flame is detected, the ESP32 processes the condition and activates a buzzer through a relay. Sensor readings and alert information are simultaneously transmitted to the monitoring server using MQTT.

The server processes the incoming information through Node-RED, stores historical readings in InfluxDB, visualizes data using Grafana and sends remote notifications through Telegram.

**Primary design objective:** Maintain independent local flame detection and buzzer operation without depending on Wi-Fi, MQTT or server availability.

---

## 📸 2. Project Demonstration

### 2.1 Hardware Implementation

The hardware prototype integrates the DOIT ESP32 DevKit V1, environmental sensors, flame sensor, TFT display, touch module, relay and buzzer.

<p align="center">
  <img src="docs/images/wiring.jpeg" width="350" alt="ESP32 Fire Safety Gateway hardware implementation">
</p>

<p align="center">
  <b>Figure 1: Complete hardware prototype and sensor interfacing.</b>
</p>

### 2.2 Telegram Alert Notifications

The Telegram integration provides remote notifications for important system events, including flame detection, gateway disconnection, recovery and alert clearance.

<p align="center">
  <img src="docs/images/telegram.jpeg" width="290" alt="Telegram fire detection and gateway status notifications">
</p>

<p align="center">
  <b>Figure 2: Remote fire alerts and gateway connectivity notifications through Telegram.</b>
</p>

### 2.3 Real-Time Node-RED Dashboard

Node-RED provides a live monitoring interface for temperature, humidity, atmospheric pressure and alert status.

<p align="center">
  <img src="docs/images/Dashboard.png" width="90%" alt="Node-RED live environmental monitoring dashboard">
</p>

<p align="center">
  <b>Figure 3: Real-time monitoring dashboard developed using Node-RED.</b>
</p>

### 2.4 Historical Data Visualization using Grafana

Grafana provides time-series visualization of sensor readings stored in InfluxDB, allowing historical monitoring of environmental parameters.

<p align="center">
  <img src="docs/images/grafana.png" width="90%" alt="Grafana historical sensor monitoring dashboard">
</p>

<p align="center">
  <b>Figure 4: Grafana dashboard displaying historical temperature, humidity and pressure readings.</b>
</p>

---

## 🚀 3. Key Features

### Fire Detection and Local Safety

- Real-time flame detection using a digital flame sensor.
- Automatic buzzer activation through a relay.
- Independent local alarm operation.
- Flame detection debounce and hysteresis.
- Touch-based buzzer silencing for two minutes.
- Automatic alarm re-arming.

### Environmental Monitoring

- Temperature and humidity measurement using DHT11.
- Atmospheric pressure measurement using BMP280.
- Local sensor readings displayed on the TFT.
- Periodic transmission of sensor data through MQTT.

### IoT Communication

- MQTT 3.1.1 communication using Eclipse Mosquitto.
- JSON-based sensor data transmission.
- Automatic Wi-Fi reconnection.
- MQTT automatic reconnection.
- Device online/offline detection using Last Will.
- Immediate publishing when alert levels change.

### Remote Monitoring

- Telegram fire alert notifications.
- Gateway offline and recovery notifications.
- Node-RED live monitoring dashboard.
- InfluxDB historical sensor storage.
- Grafana time-series visualization.

### Embedded Software

- ESP-IDF development framework.
- FreeRTOS multitasking architecture.
- Independent safety, sensor, network and display tasks.
- Mutex-based protection of shared sensor data.
- Priority-based task scheduling.

---

## 🏗️ 4. System Architecture

The complete system consists of four major functional layers.

1. **Hardware and Sensor Layer:** Collects environmental data and detects flame conditions.
2. **Local Safety Layer:** Processes flame detection and controls the relay and buzzer.
3. **Communication Layer:** Transfers sensor readings and gateway status through MQTT over Wi-Fi.
4. **IoT Monitoring Layer:** Processes messages, stores sensor readings, displays dashboards and sends Telegram notifications.

### System Block Diagram

```mermaid
flowchart TD
    A[DHT11 Sensor]
    B[BMP280 Sensor]
    C[Flame Sensor]
    D[TTP223 Touch Sensor]

    E[ESP32 DevKit V1]

    F[FreeRTOS Tasks]
    G[Local Safety Logic]
    H[Relay and Buzzer]
    I[ST7735 TFT Display]

    J[Wi-Fi and MQTT]
    K[Mosquitto Broker]

    L[Node-RED]
    M[Telegram Notifications]
    N[InfluxDB]
    O[Grafana Dashboard]
    P[Live Dashboard]

    A --> E
    B --> E
    C --> E
    D --> E

    E --> F
    F --> G
    G --> H
    F --> I
    F --> J

    J --> K
    K --> L

    L --> M
    L --> N
    L --> P
    N --> O
```

**Important:** Flame detection and local buzzer control are performed directly by the ESP32. Network connectivity is used for remote monitoring, data storage and notifications, not for the primary local alarm operation.

---

## ⚙️ 5. Hardware Components

| Component | Function |
|---|---|
| DOIT ESP32 DevKit V1 | Main microcontroller |
| DHT11 | Temperature and humidity measurement |
| BMP280 | Atmospheric pressure measurement |
| Flame Sensor Module | Flame detection |
| ST7735 TFT Display | Local data visualization |
| TTP223 Touch Module | Temporary buzzer silencing |
| 1-Channel Relay Module | Buzzer switching |
| Active 5V Buzzer | Audible fire alert |
| Breadboard and Jumper Wires | Hardware interfacing |

### GPIO Pin Configuration

| Component | Pin | ESP32 GPIO |
|---|---|---|
| DHT11 | DATA | GPIO 4 |
| BMP280 | SDA | GPIO 21 |
| BMP280 | SCL | GPIO 22 |
| ST7735 | CS | GPIO 5 |
| ST7735 | RST | GPIO 17 |
| ST7735 | DC | GPIO 16 |
| ST7735 | MOSI | GPIO 23 |
| ST7735 | SCK | GPIO 18 |
| Flame Sensor | DO | GPIO 27 |
| TTP223 | OUT | GPIO 32 |
| Relay | IN | GPIO 25 |

The sensors, TFT and touch module use 3.3V power. The relay module and buzzer use the appropriate 5V supply. All circuit grounds are connected together.

---

## 💻 6. Software and Technologies

| Category | Technology |
|---|---|
| Microcontroller | ESP32 |
| Programming Language | Embedded C |
| Framework | ESP-IDF |
| Real-Time Operating System | FreeRTOS |
| Development Environment | VS Code |
| Build System | PlatformIO |
| Wireless Communication | Wi-Fi 2.4 GHz |
| Messaging Protocol | MQTT 3.1.1 |
| MQTT Broker | Eclipse Mosquitto |
| IoT Processing | Node-RED |
| Database | InfluxDB 2 |
| Visualization | Grafana |
| Notifications | Telegram Bot API |
| Sensor Communication | I2C, Digital GPIO |
| Display Communication | SPI |
| Server Deployment | Docker Compose |

---

## 🔄 7. FreeRTOS Firmware Architecture

The firmware uses multiple FreeRTOS tasks to separate safety operations from sensor acquisition, networking and display updates.

| Task | Priority | Execution Period | Responsibility |
|---|---:|---|---|
| Safety | 5 | 200 ms | Flame detection, alarm logic and relay control |
| Sensors | 4 | 2 seconds | DHT11 and BMP280 readings |
| Network | 3 | 200 ms | Wi-Fi supervision and MQTT communication |
| Display | 2 | 500 ms | TFT display updates |

### Safety Task

- Reads the flame sensor.
- Applies debounce and hysteresis.
- Determines the current alert level.
- Controls the relay and buzzer.
- Handles temporary buzzer silencing.

### Sensor Task

- Reads temperature and humidity from DHT11.
- Reads atmospheric pressure from BMP280.
- Updates shared sensor data.

### Network Task

- Supervises Wi-Fi connectivity.
- Manages MQTT communication.
- Publishes sensor readings periodically.
- Publishes alert changes immediately.

### Display Task

- Updates the local TFT screen.
- Displays sensor readings.
- Displays current alert and connectivity information.

A FreeRTOS mutex protects shared sensor data to maintain consistency between tasks.

The safety task receives the highest priority to ensure that network operations do not interfere with local alarm processing.

---

## 📡 8. MQTT Communication

MQTT provides communication between the ESP32 gateway and the backend monitoring platform.

### MQTT Topics

| Topic | Direction | Purpose |
|---|---|---|
| `gateway/room1/readings` | ESP32 → Broker | Sensor readings and alert information |
| `gateway/room1/status` | ESP32 → Broker | Gateway online/offline status |

### Example MQTT JSON Payload

```json
{
  "temp": 27.4,
  "hum": 54.0,
  "pressure": 1012.0,
  "flame": 0,
  "level": 0,
  "silenced": 0,
  "rssi": -60
}
```

### MQTT Configuration

| Parameter | Configuration |
|---|---|
| Protocol | MQTT 3.1.1 |
| Transport | TCP |
| Port | 1883 |
| Readings QoS | 0 |
| Status QoS | 1 |
| Keepalive | 15 seconds |
| Readings Interval | 5 seconds |
| Status | Retained |
| Last Will | Offline status |

### MQTT Last Will Mechanism

The Last Will feature detects unexpected gateway disconnection.

1. The ESP32 publishes `online` after connecting.
2. The broker monitors the client connection.
3. If the ESP32 disconnects unexpectedly, the broker publishes the retained `offline` status.
4. Node-RED processes the status and sends a Telegram notification.
5. When connectivity is restored, the gateway publishes its online status.

---

## 🚨 9. Alert Management System

The firmware implements three alert levels.

| Alert Level | Condition | Buzzer | Notification |
|---|---|---|---|
| 0 – OK | Normal conditions | OFF | Cleared notification after an alert |
| 1 – WARNING | Temperature above 35°C | OFF | Warning notification |
| 2 – CRITICAL | Confirmed flame detection | ON unless silenced | Immediate fire notification |
| OFFLINE | Gateway disconnection | Local safety logic continues | Offline notification |

### Flame Detection Logic

- The flame sensor is checked every 200 ms.
- Flame detection must be confirmed across two consecutive readings.
- The alarm clears after the flame has been absent for five seconds.
- The touch module temporarily silences the buzzer for two minutes.
- The alert remains active while the buzzer is silenced.
- The buzzer automatically re-arms after the silence period.

### Telegram Notifications

The system supports the following notification events:

- Fire detection.
- Temperature warning.
- Gateway offline.
- Gateway back online.
- Alert cleared.

---

## 📊 10. IoT Monitoring and Data Storage

### Node-RED

Node-RED receives and processes MQTT messages from the ESP32.

Its responsibilities include:

- Receiving sensor readings.
- Processing alert conditions.
- Updating dashboard widgets.
- Sending Telegram notifications.
- Writing measurements to InfluxDB.
- Monitoring gateway connectivity.

### InfluxDB

InfluxDB 2 stores sensor readings in a time-series database.

It supports historical analysis of:

- Temperature.
- Humidity.
- Atmospheric pressure.
- Recorded sensor and system parameters.

### Grafana

Grafana connects to InfluxDB to visualize historical sensor data.

The monitoring dashboard provides:

- Temperature history.
- Humidity history.
- Pressure history.
- Alert status monitoring.
- Time-range-based data analysis.

---

## 🛠️ 11. Installation and Setup

### Prerequisites

- Visual Studio Code.
- PlatformIO extension.
- ESP32 DevKit V1.
- Docker Desktop.
- Node-RED.
- InfluxDB 2.
- Grafana.
- Telegram account.

### Step 1: Clone the Repository

```bash
git clone https://github.com/abhi98323/ESP32-Fire-Gateway-and-monitoring-system-using-IOT.git

cd ESP32-Fire-Gateway-and-monitoring-system-using-IOT
```

### Step 2: Configure Firmware

1. Open the project in VS Code.
2. Install the PlatformIO extension.
3. Configure Wi-Fi credentials and MQTT server details.
4. Create your local `src/secrets.h` using `src/secrets.h.example` as a template, if provided.
5. Check GPIO assignments in `src/config.h`.
6. Select the ESP32 development board.
7. Build and upload the firmware using PlatformIO.
8. Open the serial monitor at 115200 baud.

**Security:** Do not upload actual Wi-Fi passwords, Telegram bot tokens or private credentials to GitHub.

### Step 3: Start the Server

Open a terminal inside the server directory.

```bash
cd server
docker compose up -d
```

Check running containers:

```bash
docker compose ps
```

### Server Services

| Service | Purpose | Default Port |
|---|---|---:|
| Mosquitto | MQTT broker | 1883 |
| Node-RED | Message processing and dashboard | 1880 |
| InfluxDB | Time-series database | 8086 |
| Grafana | Data visualization | 3000 |

### Step 4: Configure Node-RED

1. Open `http://localhost:1880`.
2. Install the required packages:
   - `node-red-dashboard`
   - `node-red-contrib-telegrambot`
   - `node-red-contrib-influxdb`
3. Import `node-red/flows.json`.
4. Configure the MQTT broker connection.
5. Configure your Telegram bot token and chat ID.
6. Configure InfluxDB credentials.
7. Deploy the flow.

### Step 5: Configure Grafana

1. Open `http://localhost:3000`.
2. Add an InfluxDB data source.
3. Select Flux as the query language.
4. Configure the InfluxDB URL, organization and bucket.
5. Configure a read-access token.
6. Create dashboard panels for temperature, humidity, pressure and alert status.

### Example Flux Query

```sql
from(bucket: "sensors")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) =>
      r._measurement == "readings" and
      r._field == "temp"
  )
```

---

## 🧪 12. Testing and Validation

The following functional tests can be performed on the prototype.

| Test Case | Expected Behaviour |
|---|---|
| Normal environmental conditions | Normal sensor readings displayed |
| Flame sensor activation | Local buzzer activates |
| Flame detected with Wi-Fi disconnected | Local alarm continues operating |
| Touch sensor activated | Buzzer is temporarily silenced |
| Flame condition cleared | Alert returns to normal after configured delay |
| MQTT connection established | Sensor readings reach Node-RED |
| Gateway disconnected | Offline status is detected |
| Gateway reconnects | Online status is restored |
| Telegram integration | Notifications are delivered |
| InfluxDB integration | Historical readings are stored |
| Grafana integration | Historical graphs are displayed |

---

## 📁 13. Repository Structure

```text
ESP32-Fire-Gateway-and-monitoring-system-using-IOT/
│
├── docs/
│   └── images/
│       ├── wiring.jpeg
│       ├── telegram.jpeg
│       ├── Dashboard.png
│       └── grafana.png
│
├── include/
├── lib/
│
├── node-red/
│   └── flows.json
│
├── server/
│   ├── docker-compose.yml
│   └── mosquitto/
│       └── config/
│           └── mosquitto.conf
│
├── src/
│   ├── main.c
│   ├── config.h
│   ├── secrets.h.example
│   ├── dht11.c
│   ├── dht11.h
│   ├── bmp280.c
│   ├── bmp280.h
│   ├── st7735.c
│   └── st7735.h
│
├── test/
├── .gitignore
├── CMakeLists.txt
├── platformio.ini
├── sdkconfig.defaults
├── LICENSE
└── README.md
```

---

## 🔮 14. Future Enhancements

- MQTT authentication and TLS encryption.
- OTA firmware updates.
- Offline sensor-data buffering.
- Additional smoke and gas sensors.
- Battery backup and power-failure notifications.
- Improved sensor calibration.
- Enhanced dashboard analytics.
- Multi-room monitoring support.
- Mobile application integration.

---

## 🎯 15. Applications

- IoT-based fire monitoring prototypes.
- Smart home safety monitoring.
- Laboratory environmental monitoring.
- Small-scale industrial monitoring.
- Remote sensor monitoring systems.
- Embedded systems and IoT education.
- MQTT-based distributed monitoring applications.

---

## 🏁 16. Conclusion

The ESP32 Fire Safety Gateway demonstrates the integration of embedded systems, real-time operating systems, wireless communication and IoT-based monitoring.

By combining local flame detection with MQTT communication, Node-RED processing, InfluxDB storage, Grafana visualization and Telegram notifications, the project provides an integrated prototype for environmental monitoring and remote fire-alert management.

The FreeRTOS-based architecture separates safety, sensor acquisition, networking and display operations into independent tasks while maintaining local alarm functionality independently of network connectivity.

---

## 👨‍💻 17. Developer

**Abhishek Shete**

GitHub: [@abhi98323](https://github.com/abhi98323)

Project Repository: [ESP32 Fire Safety Gateway and IoT Monitoring System](https://github.com/abhi98323/ESP32-Fire-Gateway-and-monitoring-system-using-IOT)

---

## 📜 18. License

This project is licensed under the **MIT License**.

See the [LICENSE](LICENSE) file for details.

---

<p align="center">
  <b>ESP32 Fire Safety Gateway and IoT Monitoring System</b><br>
  Developed using Embedded C, ESP-IDF, FreeRTOS and IoT technologies.
</p>
