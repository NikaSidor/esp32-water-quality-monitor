# ESP32 Монитор качества воды - WQM-359 8-в-1

[![PlatformIO](https://img.shields.io/badge/PlatformIO-Ready-orange.svg)](https://platformio.org/)
[![ESP32](https://img.shields.io/badge/ESP32-Supported-green.svg)](https://www.espressif.com/en/products/socs/esp32)
[![License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Продвинутая система мониторинга качества воды с подключением WiFi и передачей данных по MQTT. Мониторит 6 критических параметров воды в реальном времени.

## 📊 Возможности

### Измерения датчиков
- **pH** - Кислотность/Щелочность (0-14 pH)
- **ORP** - Окислительно-восстановительный потенциал (-2000 до +2000 мВ)
- **TDS** - Общее содержание растворенных веществ (ppm)
- **EC** - Электропроводность (μS/см)
- **Соленость** - Концентрация соли (ppt)
- **Температура** - Температура воды (°C)

### Подключение
- ✅ WiFi с автоматическим переподключением
- ✅ WiFiManager для простой настройки (режим AP: `WaterMonitor-AP`)
- ✅ MQTT клиент с QoS 1 и флагами retain
- ✅ Настраиваемые параметры MQTT брокера

### Продвинутые функции
- 🌐 Веб-интерфейс для настройки и мониторинга
- 🔄 OTA (Over-The-Air) обновления прошивки
- 📈 Усреднение данных для снижения шума
- 🔧 Температурная компенсация для TDS/EC
- 💾 Хранение конфигурации в SPIFFS
- 🐛 Подробное логирование для отладки
- ⚡ Автоматическое переподключение для WiFi и MQTT
- 📡 RESTful JSON API для статуса

## 🔧 Требования к аппаратуре

### Основные компоненты
- **Плата разработки ESP32** (ESP32-WROOM-32, ESP32-DevKitC или аналогичная)
- **Датчик качества воды WQM-359 8-в-1** (или отдельные датчики)
- **Блок питания** (5В, минимум 1А)

### Подключение датчиков

#### Вариант 1: Аналоговые датчики (отдельные)
```
ESP32 Пин     Датчик         Описание
---------     ------         -----------
GPIO 34       Датчик pH      Аналоговый pH зонд
GPIO 35       Датчик ORP     Окислительно-восстановительный потенциал
GPIO 32       Датчик TDS     Общее содержание растворенных веществ
GPIO 33       Датчик EC      Электропроводность
GPIO 25       Датчик соли    Измерение солености
GPIO 26       Датчик темп.   Температурный зонд (LM35/NTC)
GND           Все GND        Общая земля
3.3V          Все VCC        Питание
```

#### Вариант 2: UART связь (модуль WQM-359)
```
ESP32 Пин     WQM-359        Описание
---------     -------        -----------
GPIO 16 (RX)  TX             UART передача в ESP32
GPIO 17 (TX)  RX             UART прием из ESP32
GND           GND            Общая земля
5V            VCC            Питание
```

### Конфигурация пинов
Отредактируйте эти константы в `main.cpp` в соответствии с вашей схемой:
```cpp
#define UART_SENSOR_RX 16
#define UART_SENSOR_TX 17
#define PIN_PH_SENSOR 34
#define PIN_ORP_SENSOR 35
// ... и т.д.
```

## 📥 Установка

### Метод 1: PlatformIO (Рекомендуется)

1. **Установите PlatformIO**
   - [PlatformIO IDE](https://platformio.org/platformio-ide) (расширение VS Code)
   - Или PlatformIO Core CLI: `pip install platformio`

2. **Клонируйте репозиторий**
   ```bash
   git clone https://github.com/yourusername/esp32-water-quality-monitor.git
   cd esp32-water-quality-monitor
   ```

3. **Откройте проект**
   ```bash
   pio project init
   ```

4. **Настройте порт загрузки**
   Отредактируйте `platformio.ini`:
   ```ini
   upload_port = COM3  ; Windows
   ; или
   upload_port = /dev/ttyUSB0  ; Linux/Mac
   ```

5. **Соберите и загрузите**
   ```bash
   pio run --target upload
   ```

6. **Мониторинг Serial вывода**
   ```bash
   pio device monitor
   ```

### Метод 2: Arduino IDE

1. **Установите поддержку платы ESP32**
   - Файл → Настройки → Дополнительные ссылки для Менеджера плат:
   - Добавьте: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Инструменты → Плата → Менеджер плат → Поиск "ESP32" → Установить

2. **Установите необходимые библиотеки**
   - Скетч → Подключить библиотеку → Управлять библиотеками
   - Установите:
     - WiFiManager от tzapu
     - PubSubClient от Nick O'Leary
     - ArduinoJson от Benoit Blanchon

3. **Откройте скетч**
   - Переименуйте `src/main.cpp` в `main.ino`
   - Откройте в Arduino IDE

4. **Настройте плату**
   - Инструменты → Плата → ESP32 Arduino → ESP32 Dev Module
   - Инструменты → Скорость загрузки → 921600
   - Инструменты → Размер Flash → 4MB
   - Инструменты → Схема разделов → Default 4MB with spiffs

5. **Загрузите**
   - Нажмите кнопку Загрузить

## ⚙️ Конфигурация

### Первоначальная настройка WiFi

1. **Включите ESP32**
2. **Подключитесь к WiFi AP** с именем `WaterMonitor-AP` (пароль: `waterquality`)
3. **Настройте WiFi** через captive portal
4. **Устройство перезагрузится** и подключится к вашей WiFi сети

### Конфигурация MQTT

#### Метод 1: Веб-интерфейс
1. Откройте браузер по адресу `http://[ESP32_IP]`
2. Нажмите кнопку "Configuration"
3. Введите настройки MQTT:
   - IP/hostname брокера
   - Порт (по умолчанию: 1883)
   - Имя пользователя
   - Пароль
   - Интервал публикации (мс)
4. Нажмите "Save Configuration"

#### Метод 2: В коде (перед загрузкой)
Отредактируйте в `main.cpp`:
```cpp
#define MQTT_BROKER "192.168.1.100"
#define MQTT_PORT 1883
#define MQTT_USER "mqtt_user"
#define MQTT_PASSWORD "mqtt_password"
```

### Калибровка датчиков

1. **Калибровка pH**
   - Используйте буферные растворы pH 4.0, 7.0 и 10.0
   - Настройте `PH_CALIBRATION_OFFSET` и `PH_CALIBRATION_SLOPE` в коде
   ```cpp
   #define PH_CALIBRATION_OFFSET 0.0  // Настройте на основе показаний pH 7
   #define PH_CALIBRATION_SLOPE 1.0   // Настройте на основе показаний pH 4/10
   ```

2. **Калибровка TDS/EC**
   - Используйте стандартный калибровочный раствор (1413 μS/см)
   - Настройте `TDS_CALIBRATION_FACTOR` и `EC_CALIBRATION_FACTOR`

3. **Калибровка ORP**
   - Используйте стандартный раствор ORP (обычно +200 мВ)
   - Настройте `ORP_CALIBRATION_OFFSET`

## 📡 MQTT топики

### Публикуемые топики

| Топик | Описание | Формат | Единица |
|-------|----------|--------|---------|
| `water_monitor/ph` | Уровень pH | JSON | pH |
| `water_monitor/orp` | Окислительно-восстановительный потенциал | JSON | мВ |
| `water_monitor/tds` | Общее содержание растворенных веществ | JSON | ppm |
| `water_monitor/ec` | Электропроводность | JSON | μS/см |
| `water_monitor/salt` | Соленость | JSON | ppt |
| `water_monitor/temperature` | Температура воды | JSON | °C |
| `water_monitor/status` | Статус устройства | JSON | - |

### Формат сообщений

```json
{
  "timestamp": 1735689720,
  "sensor": "ph",
  "value": 7.2,
  "unit": "pH",
  "device_id": "ESP32_WaterMonitor"
}
```

### Пример: Подписка с помощью mosquitto_sub

```bash
# Подписка на все топики
mosquitto_sub -h 192.168.1.100 -t "water_monitor/#" -u mqtt_user -P mqtt_password

# Подписка на конкретный датчик
mosquitto_sub -h 192.168.1.100 -t "water_monitor/ph" -u mqtt_user -P mqtt_password
```

## 🌐 Веб-интерфейс

Доступ к веб-интерфейсу: `http://[ESP32_IP]/`

### Доступные страницы

1. **Главная** (`/`)
   - Показания датчиков в реальном времени
   - Статус WiFi и MQTT
   - Автообновление каждые 5 секунд

2. **Конфигурация** (`/config`)
   - Настройки MQTT брокера
   - Интервал публикации
   - Сохранение конфигурации

3. **API статуса** (`/status`)
   - JSON endpoint для всех данных
   - Системная информация
   - Показания датчиков

4. **Перезагрузка** (`/restart`)
   - Удаленная перезагрузка устройства

### Пример использования API

```bash
# Получение JSON статуса
curl http://192.168.1.100/status

# Ответ:
{
  "wifi_connected": true,
  "mqtt_connected": true,
  "wifi_rssi": -45,
  "ip_address": "192.168.1.100",
  "uptime": 3600,
  "free_heap": 250000,
  "sensors": {
    "ph": 7.2,
    "orp": 350.5,
    "tds": 245.3,
    "ec": 490.6,
    "salinity": 0.25,
    "temperature": 24.8,
    "timestamp": 1735689720
  }
}
```

## 🔄 OTA обновления

### Включение OTA
OTA включено по умолчанию. Измените пароль в коде:
```cpp
ArduinoOTA.setPassword("waterquality"); // Измените это!
```

### Загрузка через OTA (PlatformIO)

1. **Найдите IP адрес ESP32** (проверьте serial monitor или роутер)

2. **Отредактируйте platformio.ini**
   ```ini
   [env:esp32dev_ota]
   upload_protocol = espota
   upload_port = 192.168.1.100
   upload_flags = 
       --auth=waterquality
   ```

3. **Загрузите**
   ```bash
   pio run -e esp32dev_ota --target upload
   ```

### Загрузка через OTA (Arduino IDE)
1. Инструменты → Порт → `water-monitor at 192.168.1.100`
2. Нажмите Загрузить

## 🐛 Решение проблем

### Проблемы подключения WiFi
```
Проблема: ESP32 не подключается к WiFi
Решения:
1. Проверьте SSID и пароль
2. Убедитесь что используется WiFi 2.4 ГГц (ESP32 не поддерживает 5 ГГц)
3. Сбросьте настройки WiFi: раскомментируйте wm.resetSettings() в коде
4. Проверьте силу сигнала WiFi
```

### Проблемы подключения MQTT
```
Проблема: Не удается подключиться к MQTT
Решения:
1. Проверьте IP и порт брокера
2. Проверьте имя пользователя и пароль
3. Протестируйте брокер: mosquitto_sub -h [broker] -t test
4. Проверьте настройки файрвола
5. Посмотрите коды ошибок в serial monitor
```

### Проблемы чтения датчиков
```
Проблема: Неправильные или нестабильные показания
Решения:
1. Откалибруйте датчики со стандартными растворами
2. Проверьте соединения проводов
3. Увеличьте AVERAGING_SAMPLES (по умолчанию: 5)
4. Проверьте питание датчиков (3.3В или 5В)
5. Проверьте на электромагнитные помехи
```

### Коды ошибок Serial Monitor
```
Коды ошибок MQTT:
-4 : MQTT_CONNECTION_TIMEOUT (Таймаут подключения)
-3 : MQTT_CONNECTION_LOST (Соединение потеряно)
-2 : MQTT_CONNECT_FAILED (Подключение не удалось)
-1 : MQTT_DISCONNECTED (Отключено)
 0 : MQTT_CONNECTED (Подключено)
 1 : MQTT_BAD_PROTOCOL (Неверный протокол)
 2 : MQTT_BAD_CLIENT_ID (Неверный ID клиента)
 3 : MQTT_UNAVAILABLE (Недоступен)
 4 : MQTT_BAD_CREDENTIALS (Неверные учетные данные)
 5 : MQTT_UNAUTHORIZED (Не авторизован)
```

## 📊 Примеры интеграции

### Home Assistant

Добавьте в `configuration.yaml`:
```yaml
mqtt:
  sensor:
    - name: "pH бассейна"
      state_topic: "water_monitor/ph"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "pH"
      
    - name: "Температура бассейна"
      state_topic: "water_monitor/temperature"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "°C"
      device_class: temperature
      
    - name: "TDS бассейна"
      state_topic: "water_monitor/tds"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "ppm"
```

### Node-RED

```json
[
    {
        "id": "mqtt_in",
        "type": "mqtt in",
        "topic": "water_monitor/#",
        "broker": "mqtt_broker"
    },
    {
        "id": "json_parse",
        "type": "json"
    },
    {
        "id": "debug",
        "type": "debug"
    }
]
```

### InfluxDB + Grafana

```javascript
// Node-RED поток в InfluxDB
msg.payload = [
    {
        measurement: "water_quality",
        fields: {
            ph: msg.payload.value
        },
        tags: {
            sensor: msg.payload.sensor,
            device: msg.payload.device_id
        },
        timestamp: msg.payload.timestamp * 1000000000
    }
];
return msg;
```

## 📝 Структура кода

```
esp32-water-quality-monitor/
├── src/
│   └── main.cpp              # Основной код прошивки
├── platformio.ini            # Конфигурация PlatformIO
├── README.md                 # Этот файл
├── CALIBRATION.md           # Руководство по калибровке датчиков
└── LICENSE                   # Лицензия MIT
```

## 🔧 Настройка

### Изменение интервала публикации
```cpp
#define MQTT_PUBLISH_INTERVAL 30000  // миллисекунды (30 секунд)
```

### Изменение интервала чтения датчиков
```cpp
#define SENSOR_READ_INTERVAL 5000  // миллисекунды (5 секунд)
```

### Изменение количества усреднений
```cpp
#define AVERAGING_SAMPLES 5  // Количество сэмплов для усреднения
```

### Изменение MQTT топиков
```cpp
#define MQTT_BASE_TOPIC "water_monitor"
// Топики будут: water_monitor/ph, water_monitor/orp, и т.д.
```

## 📈 Производительность

- **Время загрузки**: ~5-10 секунд
- **Подключение WiFi**: ~3-5 секунд
- **Подключение MQTT**: ~1-2 секунды
- **Чтение датчика**: ~100-500мс на датчик
- **Использование памяти**: ~150КБ RAM, ~800КБ Flash
- **Потребление энергии**: ~150-250мА @ 5В

## 🔒 Безопасность

- Измените пароль OTA по умолчанию
- Используйте надежные учетные данные MQTT
- Рассмотрите MQTT через TLS (требует изменений кода)
- Отключите веб-сервер в продакшене если не нужен
- Регулярно обновляйте прошивку

## 📄 Лицензия

Лицензия MIT - смотрите файл LICENSE для деталей

## 👥 Участие в разработке

Приветствуются вклады! Пожалуйста:
1. Сделайте форк репозитория
2. Создайте ветку функции
3. Зафиксируйте изменения
4. Отправьте в ветку
5. Создайте Pull Request

## 📞 Поддержка

- **Проблемы**: [GitHub Issues](https://github.com/yourusername/esp32-water-quality-monitor/issues)
- **Обсуждения**: [GitHub Discussions](https://github.com/yourusername/esp32-water-quality-monitor/discussions)

## 🙏 Благодарности

- Команда ESP32 Arduino Core
- Библиотека PubSubClient от Nick O'Leary
- WiFiManager от tzapu
- ArduinoJson от Benoit Blanchon

## 📚 Справочные материалы

- [Документация ESP32](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [Протокол MQTT](https://mqtt.org/)
- [Параметры качества воды](https://www.usgs.gov/mission-areas/water-resources/science/water-quality-information)

---

**Версия**: 1.0.0  
**Последнее обновление**: 2026-01-01  
**Протестировано с**: ESP32-WROOM-32, PlatformIO 6.x, Arduino Framework

