# 🔥 ESP32 Fire Safety Gateway and IoT Monitoring System

An IoT-based fire detection and environmental monitoring system developed using **ESP32, ESP-IDF, FreeRTOS and MQTT**. The system detects flames, monitors environmental parameters, activates a local buzzer alarm and sends remote notifications through Telegram.

It integrates embedded hardware with a self-hosted IoT monitoring platform consisting of **Eclipse Mosquitto, Node-RED, InfluxDB and Grafana**.

The primary safety mechanism operates locally on the ESP32, ensuring that flame detection and buzzer activation do not depend on Wi-Fi or server connectivity.

> **Safety Notice:** This project is an educational prototype and is not a certified fire alarm system. It must not replace certified smoke detectors or approved fire protection equipment.

---

## 1. Project Overview

The ESP32 Fire Safety Gateway provides real-time fire detection and environmental monitoring through an integrated hardware and software platform.

The system continuously monitors:

- Temperature
- Relative humidity
- Atmospheric pressure
- Flame detection
- Gateway connectivity
- Overall alert status

When a flame is detected, the ESP32 activates a buzzer through a relay. Simultaneously, the system communicates with the MQTT broker to provide remote monitoring and Telegram notifications.

## 2. Project Demonstration

### Hardware Implementation

The complete prototype integrates the ESP32 controller, environmental sensors, flame sensor, touch module, relay and buzzer.

\<p align="center">   \<img src="docs/images/wiring.jpeg" width="350" alt="ESP32 Fire Safety Gateway hardware and wiring implementation"> \</p>

\<p align="center">\<b>Figure 1: Hardware implementation and sensor interfacing\</b>\</p>

### Telegram Notifications

The system sends remote notifications when important events occur, including flame detection, gateway disconnection, recovery and alert clearance.

\<p align="center">
&#x20; \<img src="docs/images/telegram.jpeg" width="300" alt="Telegram fire safety notifications">
\</p>

\<p align="center">\<b>Figure 2: Telegram-based remote alert notifications\</b>\</p>

### Real-Time IoT Monitoring

The system provides live sensor monitoring through the Node-RED dashboard.

\<p align="center">
&#x20; \<img src="docs/images/Dashboard.png" width="90%" alt="Node-RED real-time monitoring dashboard">
\</p>

\<p align="center">\<b>Figure 3: Node-RED live monitoring dashboard\</b>\</p>

### Historical Data Visualization

Grafana provides historical sensor data visualization through time-series graphs, helping monitor environmental changes over time.

\<p align="center">
&#x20; \<img src="docs/images/grafana.png" width="90%" alt="Grafana historical monitoring dashboard">
\</p>

\<p align="center">\<b>Figure 4: Grafana historical sensor monitoring\</b>\</p>

---

## 3. Key Features

### Fire Detection and Local Safety

- Continuous flame detection using a digital flame sensor.
- Automatic buzzer activation through a relay.
- Local alarm operation independent of Wi-Fi and server availability.
- Flame detection debounce and hysteresis to reduce false triggering.
- Touch-based buzzer silencing for two minutes while the alert remains active.

### Environmental Monitoring

- Temperature and humidity monitoring using DHT11.
- Atmospheric pressure measurement using BMP280.
- Real-time sensor readings displayed on the TFT.
- Periodic sensor data transmission through MQTT.

### IoT Communication

- MQTT-based communication using Eclipse Mosquitto.
- JSON-formatted sensor data.
- Automatic MQTT reconnection.
- Device online/offline monitoring using MQTT Last Will.
- Periodic sensor publishing and immediate publishing when alert levels change.

### Remote Monitoring and Notifications

- Telegram notifications for fire alerts.
- Gateway offline and recovery notifications.
- Node-RED real-time dashboard.
- InfluxDB historical data storage.
- Grafana time-series visualization.

### Embedded Software Architecture

- ESP-IDF framework with FreeRTOS.
- Independent tasks for safety, sensors, networking and display.
- Mutex-based protection of shared sensor data.
- Priority-based task scheduling.

---

## 4. System Architecture

The system is divided into four major functional layers.

1. **Hardware and Sensor Layer:** ESP32 interfaces with DHT11, BMP280, flame sensor, touch sensor, TFT display and relay.
2. **Local Safety Layer:** Processes flame detection and controls the buzzer independently of network connectivity.
3. **Communication Layer:** Transfers sensor readings and gateway status using MQTT over Wi-Fi.
4. **IoT Monitoring Layer:** Node-RED processes incoming messages, InfluxDB stores sensor history, Grafana visualizes data and Telegram delivers notifications.

### System Block Diagram

```mermaid
flowchart TD
    A[DHT11 Sensor]
    B[BMP280 Sensor]
    C[Flame Sensor]
    D[TTP223 Touch Sensor]

    E[ESP32 DevKit V1]

    F[Local Safety Logic]
    G[Relay and Buzzer]
    H[ST7735 TFT Display]

    I[Wi-Fi and MQTT]
    J[Mosquitto Broker]

    K[Node-RED]
    L[Telegram Notifications]
    M[InfluxDB]
    N[Grafana Dashboard]

    A --> E
    B --> E
    C --> E
    D --> E

    E --> F
    F --> G
    E --> H
    E --> I

    I --> J
    J --> K
    K --> L
    K --> M
    M --> N
```

**Important:** Flame detection and local buzzer control are performed directly by the ESP32. Remote monitoring and notifications are additional features and are not required for the primary local alarm operation.

---

## 5. Technologies and Protocols

| Category                   | Technology           |
| -------------------------- | -------------------- |
| Microcontroller            | DOIT ESP32 DevKit V1 |
| Programming Language       | Embedded C           |
| Framework                  | ESP-IDF              |
| Real-Time Operating System | FreeRTOS             |
| Development Environment    | VS Code, PlatformIO  |
| Wireless Communication     | Wi-Fi 2.4 GHz        |
| Messaging Protocol         | MQTT 3.1.1           |
| MQTT Broker                | Eclipse Mosquitto    |
| IoT Flow Processing        | Node-RED             |
| Database                   | InfluxDB 2           |
| Data Visualization         | Grafana              |
| Notifications              | Telegram Bot API     |
| Display Communication      | SPI                  |
| Sensor Communication       | I2C, Digital GPIO    |
| Server Deployment          | Docker Compose       |

---

## 6. Hardware Components

| Component           | Function                             |
| ------------------- | ------------------------------------ |
| ESP32 DevKit V1     | Main microcontroller                 |
| DHT11               | Temperature and humidity measurement |
| BMP280              | Atmospheric pressure measurement     |
| Flame Sensor        | Flame detection                      |
| ST7735 TFT Display  | Local sensor data visualization      |
| TTP223 Touch Module | Temporary buzzer silencing           |
| 1-Channel Relay     | Buzzer switching                     |
| Active 5V Buzzer    | Audible fire alert                   |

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

The sensors, TFT and touch module use 3.3V power. The relay module and buzzer use the appropriate 5V supply. All circuit grounds are connected together.

---

## 7. Firmware Architecture – FreeRTOS

The firmware uses FreeRTOS to separate the major operations into independent tasks.

| Task         | Priority | Execution Period | Responsibility                                           |
| ------------ | -------: | ---------------- | -------------------------------------------------------- |
| Safety Task  |        5 | 200 ms           | Flame detection, debounce, hysteresis and buzzer control |
| Sensor Task  |        4 | 2 seconds        | DHT11 and BMP280 readings                                |
| Network Task |        3 | 200 ms           | Wi-Fi supervision and MQTT communication                 |
| Display Task |        2 | 500 ms           | TFT screen updates                                       |

### Task Responsibilities

**Safety Task**

- Reads the flame sensor.
- Applies debounce and hysteresis.
- Determines the current alert level.
- Controls the relay and buzzer.
- Handles temporary buzzer silencing.

**Sensor Task**

- Acquires temperature and humidity from DHT11.
- Reads atmospheric pressure from BMP280.
- Updates shared sensor data.

**Network Task**

- Manages Wi-Fi connectivity.
- Starts and supervises MQTT communication.
- Publishes sensor readings.
- Handles network recovery.

**Display Task**

- Updates sensor values on the TFT.
- Displays the current alert status.
- Displays system connectivity information.

A FreeRTOS mutex protects shared sensor data. The safety task receives the highest priority so that network delays do not interfere with local alarm processing.

---

## 8. Fire Alert and Monitoring Logic

The system implements three alert levels.

| Alert Level  | Condition                 | Buzzer             | Notification                                      |
| ------------ | ------------------------- | ------------------ | ------------------------------------------------- |
| 0 – OK       | Normal conditions         | OFF                | Cleared notification when returning from an alert |
| 1 – WARNING  | Temperature above 35°C    | OFF                | Warning notification                              |
| 2 – CRITICAL | Confirmed flame detection | ON unless silenced | Immediate fire notification                       |

### Flame Detection Logic

- The flame sensor is checked every 200 ms.
- Flame detection must be confirmed across two consecutive readings.
- The alarm clears after the flame has been absent for five seconds.
- The buzzer can be temporarily silenced using the touch module.
- The alert remains active even when the buzzer is silenced.

### Gateway Connectivity Monitoring

The MQTT Last Will mechanism is used to identify unexpected gateway disconnection.

- The ESP32 publishes an online status after connecting.
- The broker publishes the retained offline status if the gateway unexpectedly disconnects.
- Node-RED processes the status and sends a Telegram notification.
- A recovery notification is sent when the gateway reconnects.

---

## 9. MQTT Communication

MQTT is used for communication between the ESP32 gateway and the server.

### MQTT Topics

| MQTT Topic               | Direction      | Purpose                               |
| ------------------------ | -------------- | ------------------------------------- |
| `gateway/room1/readings` | ESP32 → Broker | Sensor readings and alert information |
| `gateway/room1/status`   | ESP32 → Broker | Gateway online/offline status         |

### Sample JSON Payload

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

| Parameter         | Configuration  |
| ----------------- | -------------- |
| Protocol          | MQTT 3.1.1     |
| Transport         | TCP            |
| Port              | 1883           |
| Readings QoS      | 0              |
| Status QoS        | 1              |
| Keepalive         | 15 seconds     |
| Readings Interval | 5 seconds      |
| Status            | Retained       |
| Last Will         | Offline status |

---

## 10. Server Architecture and Deployment

The backend monitoring platform runs using Docker Compose.

| Service   | Purpose                           | Default Port |
| --------- | --------------------------------- | -----------: |
| Mosquitto | MQTT message broker               |         1883 |
| Node-RED  | Message processing and dashboards |         1880 |
| InfluxDB  | Time-series database              |         8086 |
| Grafana   | Historical data visualization     |         3000 |

### Data Flow

1. ESP32 reads environmental sensor values.
2. ESP32 publishes JSON data through MQTT.
3. Mosquitto receives the published messages.
4. Node-RED processes the incoming sensor readings.
5. Node-RED sends notifications through Telegram.
6. Sensor data is stored in InfluxDB.
7. Grafana retrieves historical data and displays time-series graphs.

---

## 11. Getting Started

### Prerequisites

- Visual Studio Code
- PlatformIO extension
- ESP32 DevKit V1
- Docker Desktop
- Node-RED
- Telegram account

### Step 1: Clone the Repository

```bash
git clone https://github.com/abhi98323/ESP32-Fire-Gateway-and-monitoring-system-using-IOT.git

cd ESP32-Fire-Gateway-and-monitoring-system-using-IOT
```

### Step 2: Configure Firmware

1. Open the project in Visual Studio Code.
2. Install the PlatformIO extension.
3. Create `src/secrets.h` using `src/secrets.h.example` as a reference.
4. Configure your Wi-Fi credentials and MQTT server IP address.
5. Check the GPIO configuration in `src/config.h`.
6. Build and upload the firmware using PlatformIO.

**Important:** Do not upload your actual Wi-Fi password, Telegram token or other private credentials to GitHub.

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

### Step 4: Configure Node-RED

1. Open `http://localhost:1880`.
2. Install the required Node-RED packages:
   - `node-red-dashboard`
   - `node-red-contrib-telegrambot`
   - `node-red-contrib-influxdb`
3. Import the flow from `node-red/flows.json`.
4. Configure your Telegram bot token and chat ID.
5. Configure the InfluxDB connection.
6. Deploy the flow.

### Step 5: Configure Grafana

1. Open `http://localhost:3000`.
2. Add an InfluxDB data source.
3. Select Flux as the query language.
4. Configure the InfluxDB URL, organization, bucket and read token.
5. Create dashboard panels for temperature, humidity, pressure and alert status.

Example Flux query:

```sql
from(bucket: "sensors")
  |> range(start: v.timeRangeStart, stop: v.timeRangeStop)
  |> filter(fn: (r) =>
      r._measurement == "readings" and
      r._field == "temp"
  )
```

---

## 12. Repository Structure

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
├── include/
├── lib/
├── test/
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
├── platformio.ini
├── CMakeLists.txt
├── sdkconfig.defaults
├── LICENSE
└── README.md
```

---

## 13. Limitations and Future Improvements

### Current Limitations

- MQTT communication is configured for a trusted local network and does not currently use TLS.
- Sensor readings may be lost when the MQTT broker is unavailable because offline buffering is not implemented.
- DHT11 has limited measurement accuracy.
- The flame sensor is a prototype-grade detection module.
- Telegram notifications depend on internet connectivity.

### Future Enhancements

- MQTT authentication and TLS encryption.
- OTA firmware updates.
- Local sensor-data buffering during network failures.
- Integration of additional environmental sensors.
- Improved fault detection and gateway diagnostics.
- Mobile application integration.
- Enhanced historical analytics and reporting.

---

## 14. Applications

- IoT-based fire monitoring prototypes.
- Smart home safety monitoring.
- Laboratory environmental monitoring.
- Small-scale industrial monitoring.
- Remote sensor monitoring systems.
- Educational embedded systems and IoT projects.

---

## 15. Conclusion

The ESP32 Fire Safety Gateway demonstrates the integration of embedded systems, real-time operating systems, wireless communication and IoT-based monitoring.

By combining local flame detection with MQTT communication, Node-RED processing, InfluxDB storage, Grafana visualization and Telegram notifications, the project provides a complete prototype for real-time environmental monitoring and remote fire-alert management.

The use of FreeRTOS allows independent execution of safety, sensing, networking and display operations, while maintaining local alarm functionality even when network connectivity is unavailable.

---

## 16. License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.

---

**Developed by:** Abhishek Shete

**GitHub:** [@abhi98323](https://github.com/abhi98323)

**Repository:** [ESP32 Fire Gateway and Monitoring System using IoT](https://github.com/abhi98323/ESP32-Fire-Gateway-and-monitoring-system-using-IOT)

