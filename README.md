# 🔥 ESP32 Fire Safety Gateway and IoT Monitoring System

**An IoT-Based Fire Detection, Environmental Monitoring and Remote Alert System using ESP32, ESP-IDF, FreeRTOS and MQTT.**




\


---

## 📌 1. Project Overview

The **ESP32 Fire Safety Gateway and IoT Monitoring System** is an embedded IoT-based safety and environmental monitoring project designed to detect potential fire conditions and monitor environmental parameters in real time.

The system uses an ESP32 microcontroller programmed in Embedded C using ESP-IDF and FreeRTOS. It interfaces with multiple sensors to detect flames and measure temperature, humidity and atmospheric pressure.

When a flame is detected, the ESP32 independently activates a local buzzer through a relay. Simultaneously, sensor readings and alert information are transmitted through MQTT to a self-hosted monitoring server.

The server uses Node-RED for processing, InfluxDB for historical data storage, Grafana for visualization and Telegram for remote notifications.

**An important design feature is that the primary local fire-alert mechanism operates independently of Wi-Fi and server connectivity.**

> ⚠️ **Safety Disclaimer:** This project is an educational prototype and is not a certified fire alarm. It must not replace certified smoke detectors, fire alarms or approved fire-protection systems.

---

## 📸 2. Project Demonstration

### 2.1 Hardware Implementation

The prototype integrates the ESP32 DevKit V1 with environmental sensors, a flame sensor, a TFT display, a touch sensor, a relay and a buzzer.

\<p align="center">   \<img src="docs/images/wiring.jpeg" width="420" alt="ESP32 Fire Safety Gateway hardware wiring"> \</p>

\<p align="center">   \<b>Figure 1:\</b> Complete hardware implementation and sensor interfacing. \</p>

### 2.2 Telegram Alert Notifications

Telegram provides remote notifications when the system detects a fire condition, when the gateway goes offline and when connectivity is restored.

\<p align="center">
&#x20; \<img src="docs/images/telegram.jpeg" width="290" alt="Telegram fire alert notifications">
\</p>

\<p align="center">
&#x20; \<b>Figure 2:\</b> Telegram notifications for fire detection, gateway offline and recovery events.
\</p>

### 2.3 Real-Time Node-RED Dashboard

Node-RED provides a live monitoring interface for environmental parameters and system status.

\<p align="center">
&#x20; \<img src="docs/images/Dashboard.png" width="850" alt="Node-RED real-time monitoring dashboard">
\</p>

\<p align="center">
&#x20; \<b>Figure 3:\</b> Live monitoring of temperature, humidity, pressure and alert status.
\</p>

### 2.4 Historical Monitoring using Grafana

Grafana visualizes historical sensor readings stored in InfluxDB. It provides time-series graphs to observe environmental changes and monitor system behavior.

\<p align="center">   \<img src="docs/images/grafana.png" width="850" alt="Grafana historical monitoring dashboard"> \</p>

\<p align="center">   \<b>Figure 4:\</b> Grafana dashboard showing historical temperature, humidity, pressure and alert status. \</p>

---

## 🚀 3. Key Features

- **Real-Time Flame Detection:** Detects flame conditions using a digital flame sensor.
- **Independent Local Alarm:** Activates a buzzer through a relay without depending on Wi-Fi, MQTT or the monitoring server.
- **Environmental Monitoring:** Measures temperature, humidity and atmospheric pressure.
- **Local TFT Display:** Displays live sensor readings and system conditions.
- **Touch-Based Alarm Silence:** Temporarily silences the buzzer for two minutes while keeping the alert active.
- **Three-Level Alert System:** Supports OK, WARNING and CRITICAL operating conditions.
- **Telegram Notifications:** Sends remote fire alerts and gateway connectivity notifications.
- **MQTT Communication:** Transfers sensor readings and device status to the server.
- **Gateway Offline Detection:** Uses MQTT Last Will functionality to detect unexpected disconnection.
- **Live Node-RED Dashboard:** Displays real-time environmental readings and alert conditions.
- **InfluxDB Storage:** Stores sensor readings for historical analysis.
- **Grafana Visualization:** Provides historical graphs and monitoring.
- **FreeRTOS Multitasking:** Separates safety, sensor, network and display operations into independent tasks.
- **Automatic Reconnection:** Handles Wi-Fi reconnection and MQTT reconnection.

---

## 🏗️ 4. System Architecture

The project is divided into four major layers.

1. **Hardware and Sensor Layer:** Collects environmental data and detects flame conditions.
2. **Local Safety Layer:** Processes flame detection and controls the relay and buzzer.
3. **Communication Layer:** Transfers sensor readings and gateway status through MQTT.
4. **Monitoring and Notification Layer:** Processes data, stores readings, displays dashboards and sends Telegram notifications.

### System Data Flow

```mermaid
flowchart TD
    A[Environmental Sensors] --> B[ESP32 Gateway]
    C[Flame Sensor] --> B
    D[Touch Sensor] --> B

    B --> E[FreeRTOS Tasks]

    E --> F[Local Safety Logic]
    F --> G[Relay and Buzzer]

    E --> H[Wi-Fi and MQTT]
    H --> I[Mosquitto Broker]

    I --> J[Node-RED]
    J --> K[Telegram Alerts]
    J --> L[InfluxDB]
    J --> M[Live Dashboard]

    L --> N[Grafana]
```

**Important:** The flame detection and local buzzer-control path remains on the ESP32. Remote monitoring and notification services are additional features and are not required for the primary local alarm operation.

---

## ⚙️ 5. Hardware Components

| Component                   | Function                             |
| --------------------------- | ------------------------------------ |
| DOIT ESP32 DevKit V1        | Main microcontroller                 |
| DHT11                       | Temperature and humidity measurement |
| BMP280                      | Atmospheric pressure measurement     |
| Flame Sensor Module         | Flame detection                      |
| ST7735 TFT Display          | Local data visualization             |
| TTP223 Touch Sensor         | Temporary alarm silence              |
| 1-Channel Relay Module      | Buzzer switching                     |
| Active 5V Buzzer            | Audible alert                        |
| Breadboard and Jumper Wires | Hardware connections                 |

### GPIO Pin Configuration

| Component    | Pin  | ESP32 GPIO |
| ------------ | ---- | ---------- |
| DHT11        | DATA | GPIO 4     |
| BMP280       | SDA  | GPIO 21    |
| BMP280       | SCL  | GPIO 22    |
| ST7735       | CS   | GPIO 5     |
| ST7735       | RST  | GPIO 17    |
| ST7735       | DC   | GPIO 16    |
| ST7735       | MOSI | GPIO 23    |
| ST7735       | SCK  | GPIO 18    |
| Flame Sensor | DO   | GPIO 27    |
| TTP223       | OUT  | GPIO 32    |
| Relay        | IN   | GPIO 25    |

All hardware connections must follow the appropriate voltage requirements. The ESP32 GPIO interface operates at 3.3V. Use a suitable relay module and common ground.

---

## 💻 6. Software and Technologies

| Category                   | Technology        |
| -------------------------- | ----------------- |
| Microcontroller            | ESP32             |
| Programming Language       | Embedded C        |
| Framework                  | ESP-IDF           |
| Real-Time Operating System | FreeRTOS          |
| Development Environment    | VS Code           |
| Build System               | PlatformIO        |
| Wireless Communication     | Wi-Fi 2.4 GHz     |
| Messaging Protocol         | MQTT 3.1.1        |
| MQTT Broker                | Eclipse Mosquitto |
| IoT Processing             | Node-RED          |
| Database                   | InfluxDB 2        |
| Data Visualization         | Grafana           |
| Remote Notifications       | Telegram Bot API  |
| Sensor Communication       | I2C, GPIO         |
| Display Communication      | SPI               |
| Server Deployment          | Docker Compose    |

---

## 🔄 7. FreeRTOS Firmware Architecture

The firmware uses multiple FreeRTOS tasks to separate safety operations from monitoring and communication.

| Task    | Priority | Execution Period | Responsibility                                        |
| ------- | -------: | ---------------- | ----------------------------------------------------- |
| Safety  |        5 | 200 ms           | Flame detection, alarm logic, relay and touch silence |
| Sensors |        4 | 2 seconds        | DHT11 and BMP280 readings                             |
| Network |        3 | 200 ms           | Wi-Fi management and MQTT communication               |
| Display |        2 | 500 ms           | TFT display updates                                   |

### Safety Task

- Reads the flame sensor.
- Applies debounce and hysteresis.
- Determines the alert level.
- Controls the buzzer relay.
- Handles temporary buzzer silence.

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
- Displays sensor values and alert conditions.

Shared sensor data is protected using a FreeRTOS mutex to maintain data consistency between tasks.

---

## 📡 8. MQTT Communication

The ESP32 communicates with the Mosquitto broker using MQTT.

### MQTT Topics

| Topic                    | Direction      | Purpose                                      |
| ------------------------ | -------------- | -------------------------------------------- |
| `gateway/room1/readings` | ESP32 → Broker | Environmental readings and alert information |
| `gateway/room1/status`   | ESP32 → Broker | Gateway online/offline status                |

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

- MQTT version: 3.1.1
- Transport: TCP
- Readings: QoS 0
- Device status: QoS 1, retained
- Keepalive: 15 seconds
- Periodic sensor publishing: 5 seconds
- Immediate publishing: On alert-level changes

The MQTT Last Will mechanism publishes an offline status if the gateway disconnects unexpectedly.

---

## 🚨 9. Alert Management System

The system implements three alert levels.

| Alert Level  | Condition                  | Local Buzzer                               | Notification                                       |
| ------------ | -------------------------- | ------------------------------------------ | -------------------------------------------------- |
| 0 – OK       | Normal operating condition | OFF                                        | Cleared notification when recovering from an alert |
| 1 – WARNING  | Temperature above 35°C     | OFF                                        | Warning notification                               |
| 2 – CRITICAL | Confirmed flame detection  | ON unless silenced                         | Immediate fire notification                        |
| OFFLINE      | Gateway disconnects        | Local safety logic continues independently | Offline notification                               |

### Flame Detection Logic

The flame detection mechanism uses debounce and hysteresis to reduce false triggering.

- Flame must be detected in two consecutive 200 ms readings to confirm an event.
- Flame must remain absent for 5 seconds before the alert clears.
- The touch sensor temporarily silences the buzzer for two minutes.
- The alert remains active during the silence period.

### Remote Notification System

Telegram notifications include:

- Fire detection alerts.
- Temperature warning alerts.
- Gateway offline notifications.
- Gateway recovery notifications.
- Alert-cleared notifications.

---

## 📊 10. Monitoring and Data Storage

### Node-RED

Node-RED receives MQTT messages and processes the incoming sensor information.

Its responsibilities include:

- Receiving ESP32 sensor readings.
- Processing alert conditions.
- Updating dashboard widgets.
- Sending Telegram notifications.
- Writing sensor measurements to InfluxDB.
- Monitoring gateway connectivity.

### InfluxDB

InfluxDB 2 stores historical sensor readings in a time-series database.

It supports historical analysis of temperature, humidity, pressure and other recorded parameters.

### Grafana

Grafana connects to InfluxDB and provides visual representations of stored data.

The dashboard supports:

- Temperature history.
- Humidity history.
- Atmospheric pressure history.
- Alert status monitoring.
- Time-range-based analysis.

---

## 🛠️ 11. Installation and Setup

### Requirements

- Visual Studio Code.
- PlatformIO IDE extension.
- ESP32 development board.
- Docker Desktop.
- Node-RED.
- InfluxDB 2.
- Grafana.
- Telegram bot.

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
7. Build and upload the firmware.

**Important:** Never upload real Wi-Fi passwords, Telegram tokens or other private credentials to GitHub.

### Step 3: Start the Server

Navigate to the server directory:

```bash
cd server
```

Start the services:

```bash
docker compose up -d
```

The server stack includes:

| Service        | Default Port |
| -------------- | -----------: |
| Mosquitto MQTT |         1883 |
| Node-RED       |         1880 |
| InfluxDB       |         8086 |
| Grafana        |         3000 |

### Step 4: Configure Node-RED

1. Open `http://localhost:1880`.
2. Import the flow from `node-red/flows.json`.
3. Configure the MQTT broker connection.
4. Configure the Telegram bot.
5. Configure InfluxDB credentials.
6. Deploy the flow.

### Step 5: Configure Grafana

1. Open `http://localhost:3000`.
2. Configure an InfluxDB data source.
3. Select Flux as the query language.
4. Enter the InfluxDB URL, organization and bucket.
5. Configure a read-access token.
6. Create dashboard panels for historical sensor data.

---

## 🧪 12. Testing and Validation

The following functional tests can be performed on the prototype.

| Test Case                                  | Expected Behaviour                                 |
| ------------------------------------------ | -------------------------------------------------- |
| Normal environmental conditions            | System displays normal readings                    |
| Flame sensor activation                    | Local buzzer activates                             |
| Flame detected while Wi-Fi is disconnected | Local alarm continues operating                    |
| Touch sensor activated                     | Buzzer is temporarily silenced                     |
| Flame condition cleared                    | Alert returns to normal after the configured delay |
| MQTT connection established                | Sensor readings reach Node-RED                     |
| Gateway disconnected                       | Offline status is detected                         |
| Gateway reconnects                         | Online status is restored                          |
| Telegram integration                       | Notifications are delivered                        |
| InfluxDB integration                       | Historical readings are stored                     |
| Grafana integration                        | Historical graphs are displayed                    |

Actual response times and measured performance should be added after conducting repeated hardware tests.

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

## ⚠️ 14. Limitations and Future Improvements

### Current Limitations

- MQTT communication is intended for a trusted local network and requires additional security for deployment outside it.
- Sensor readings may be lost while the MQTT broker is unavailable because offline buffering is not implemented.
- The DHT11 has limited measurement accuracy.
- The flame sensor is suitable for prototype-level detection, not certified fire protection.
- The system depends on suitable power supply and correct sensor interfacing.

### Future Improvements

- MQTT authentication and TLS encryption.
- OTA firmware updates.
- Offline sensor-data buffering.
- Additional smoke and gas sensors.
- Battery backup and power-failure notifications.
- Improved sensor calibration.
- Enhanced dashboard analytics.
- Multi-room monitoring support.

---

## 🎯 15. Applications

- Educational IoT and embedded-system projects.
- Prototype fire and environmental monitoring.
- Smart-room monitoring.
- Remote environmental data collection.
- Industrial IoT learning and experimentation.
- FreeRTOS-based multitasking demonstrations.
- MQTT-based distributed monitoring systems.

---

## 👨‍💻 16. Developer

**Abhishek Shete**

GitHub: [@abhi98323](https://github.com/abhi98323)

Project Repository: [ESP32 Fire Safety Gateway and IoT Monitoring System](https://github.com/abhi98323/ESP32-Fire-Gateway-and-monitoring-system-using-IOT)

---

## 📜 17. License

This project is licensed under the **MIT License**.

See the [LICENSE](LICENSE) file for details.

---

\<p align="center">
&#x20; \<b>ESP32 Fire Safety Gateway and IoT Monitoring System\</b>\<br>
&#x20; Built using Embedded C, ESP-IDF, FreeRTOS and IoT technologies.
\</p>
