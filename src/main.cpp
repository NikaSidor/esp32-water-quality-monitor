/**
 * ESP32 Water Quality Monitor - WQM-359 8-in-1
 * 
 * Мониторинг параметров качества воды (pH, ORP, TDS, EC, Соленость, Температура)
 * с передачей данных на MQTT брокер через WiFi
 * 
 * Аппаратура: ESP32
 * Датчики: pH, ORP, TDS, EC, Соленость, Температура
 * Связь: WiFi, MQTT, UART (для датчиков)
 * 
 * Автор: Система мониторинга качества воды
 * Дата: 2026-01-01
 */

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <SPIFFS.h>
#include <WiFiManager.h>
#include <ArduinoOTA.h>
#include <WebServer.h>
#include <time.h>

// ============================================================================
// КОНСТАНТЫ КОНФИГУРАЦИИ
// ============================================================================

// Конфигурация WiFi (резервный вариант, если WiFiManager не сработает)
#define WIFI_SSID "YourWiFiSSID"
#define WIFI_PASSWORD "YourWiFiPassword"
#define WIFI_RECONNECT_INTERVAL 5000  // мс

// Конфигурация MQTT
#define MQTT_BROKER "192.168.1.100"
#define MQTT_PORT 1883
#define MQTT_USER "mqtt_user"
#define MQTT_PASSWORD "mqtt_password"
#define MQTT_CLIENT_ID "ESP32_WaterMonitor"
#define MQTT_BASE_TOPIC "water_monitor"
#define MQTT_RECONNECT_INTERVAL 5000  // мс

// MQTT топики
#define TOPIC_PH "water_monitor/ph"
#define TOPIC_ORP "water_monitor/orp"
#define TOPIC_TDS "water_monitor/tds"
#define TOPIC_EC "water_monitor/ec"
#define TOPIC_SALT "water_monitor/salt"
#define TOPIC_TEMP "water_monitor/temperature"
#define TOPIC_STATUS "water_monitor/status"

// Конфигурация датчиков
#define UART_SENSOR_RX 16  // Пин RX для UART связи с датчиками
#define UART_SENSOR_TX 17  // Пин TX для UART связи с датчиками
#define UART_BAUD_RATE 9600

// Аналоговые пины (если используются аналоговые датчики)
#define PIN_PH_SENSOR 34
#define PIN_ORP_SENSOR 35
#define PIN_TDS_SENSOR 32
#define PIN_EC_SENSOR 33
#define PIN_SALT_SENSOR 25
#define PIN_TEMP_SENSOR 26

// Конфигурация сбора данных
#define SENSOR_READ_INTERVAL 5000   // Чтение датчиков каждые 5 секунд
#define MQTT_PUBLISH_INTERVAL 30000 // Публикация в MQTT каждые 30 секунд
#define AVERAGING_SAMPLES 5         // Количество сэмплов для усреднения
#define SENSOR_TIMEOUT 3000         // Таймаут чтения датчика в мс

// Значения калибровки (настройте в соответствии с калибровкой ваших датчиков)
#define PH_CALIBRATION_OFFSET 0.0
#define PH_CALIBRATION_SLOPE 1.0
#define ORP_CALIBRATION_OFFSET 0.0
#define TDS_CALIBRATION_FACTOR 0.5
#define EC_CALIBRATION_FACTOR 1.0

// Конфигурация веб-сервера
#define WEB_SERVER_PORT 80

// Конфигурация NTP для временных меток
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET_SEC 0
#define DAYLIGHT_OFFSET_SEC 0

// ============================================================================
// ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// ============================================================================

// Объекты WiFi и сети
WiFiClient espClient;
PubSubClient mqttClient(espClient);
WebServer webServer(WEB_SERVER_PORT);

// Структура данных датчиков
struct SensorData {
    float ph;
    float orp;        // Окислительно-восстановительный потенциал (мВ)
    float tds;        // Общее содержание растворенных веществ (ppm)
    float ec;         // Электропроводность (μS/см)
    float salinity;   // Соленость (ppt)
    float temperature; // Температура (°C)
    unsigned long timestamp;
    bool valid;
};

// Текущие показания датчиков
SensorData currentData;

// Буферы для усреднения
float phBuffer[AVERAGING_SAMPLES];
float orpBuffer[AVERAGING_SAMPLES];
float tdsBuffer[AVERAGING_SAMPLES];
float ecBuffer[AVERAGING_SAMPLES];
float saltBuffer[AVERAGING_SAMPLES];
float tempBuffer[AVERAGING_SAMPLES];
int bufferIndex = 0;
bool buffersInitialized = false;

// Переменные времени
unsigned long lastSensorRead = 0;
unsigned long lastMqttPublish = 0;
unsigned long lastWifiCheck = 0;
unsigned long lastMqttCheck = 0;

// Хранилище конфигурации
struct Config {
    char mqttBroker[64];
    int mqttPort;
    char mqttUser[32];
    char mqttPassword[64];
    int publishInterval;
    bool enableOTA;
};

Config config;

// Флаги статуса
bool wifiConnected = false;
bool mqttConnected = false;
bool sensorsInitialized = false;

// ============================================================================
// ОБЪЯВЛЕНИЯ ФУНКЦИЙ
// ============================================================================

// Функции WiFi
void setupWiFi();
void checkWiFiConnection();
void reconnectWiFi();

// Функции MQTT
void setupMQTT();
void checkMQTTConnection();
void reconnectMQTT();
void publishSensorData(const char* topic, const char* sensorName, float value, const char* unit);
void mqttCallback(char* topic, byte* payload, unsigned int length);

// Функции датчиков
void initSensors();
float readPHSensor();
float readORPSensor();
float readTDSSensor();
float readECSensor();
float readSaltSensor();
float readTemperatureSensor();
void readAllSensors();
float calculateAverage(float* buffer, int size);
void addToBuffer(float* buffer, float value);

// Функции конфигурации
void loadConfig();
void saveConfig();
void resetConfig();

// Функции веб-сервера
void setupWebServer();
void handleRoot();
void handleConfig();
void handleSaveConfig();
void handleStatus();
void handleRestart();

// Функции OTA
void setupOTA();

// Вспомогательные функции
void setupTime();
unsigned long getUnixTimestamp();
void printSensorData();
void blinkLED(int times);

// ============================================================================
// ФУНКЦИЯ НАСТРОЙКИ
// ============================================================================

void setup() {
    // Инициализация Serial для отладки
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n\n=================================");
    Serial.println("ESP32 Water Quality Monitor");
    Serial.println("WQM-359 8-in-1 Sensor System");
    Serial.println("=================================\n");

    // Инициализация встроенного светодиода для индикации статуса
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, LOW);

    // Инициализация SPIFFS для хранения конфигурации
    if (!SPIFFS.begin(true)) {
        Serial.println("ОШИБКА: Не удалось смонтировать SPIFFS");
        blinkLED(5);
    } else {
        Serial.println("✓ SPIFFS успешно смонтирован");
    }

    // Загрузка конфигурации из SPIFFS
    loadConfig();

    // Инициализация подключения WiFi
    setupWiFi();

    // Инициализация синхронизации времени
    setupTime();

    // Инициализация MQTT клиента
    setupMQTT();

    // Инициализация датчиков
    initSensors();

    // Настройка веб-сервера для конфигурации
    setupWebServer();

    // Настройка OTA обновлений
    if (config.enableOTA) {
        setupOTA();
    }

    // Инициализация данных датчиков
    memset(&currentData, 0, sizeof(SensorData));
    currentData.valid = false;

    Serial.println("\n=================================");
    Serial.println("Инициализация завершена!");
    Serial.println("=================================\n");
    
    blinkLED(3);
}

// ============================================================================
// ГЛАВНЫЙ ЦИКЛ
// ============================================================================

void loop() {
    unsigned long currentMillis = millis();

    // Периодическая проверка статуса подключения WiFi
    if (currentMillis - lastWifiCheck >= WIFI_RECONNECT_INTERVAL) {
        lastWifiCheck = currentMillis;
        checkWiFiConnection();
    }

    // Периодическая проверка статуса подключения MQTT
    if (wifiConnected && currentMillis - lastMqttCheck >= MQTT_RECONNECT_INTERVAL) {
        lastMqttCheck = currentMillis;
        checkMQTTConnection();
    }

    // Обработка сообщений MQTT
    if (mqttConnected) {
        mqttClient.loop();
    }

    // Обработка OTA обновлений
    if (config.enableOTA) {
        ArduinoOTA.handle();
    }

    // Обработка запросов веб-сервера
    webServer.handleClient();

    // Чтение датчиков через регулярные интервалы
    if (currentMillis - lastSensorRead >= SENSOR_READ_INTERVAL) {
        lastSensorRead = currentMillis;
        readAllSensors();
        printSensorData();
    }

    // Публикация данных в MQTT через регулярные интервалы
    if (mqttConnected && currentMillis - lastMqttPublish >= config.publishInterval) {
        lastMqttPublish = currentMillis;
        
        if (currentData.valid) {
            Serial.println("\n>>> Публикация данных в MQTT...");
            
            publishSensorData(TOPIC_PH, "ph", currentData.ph, "pH");
            publishSensorData(TOPIC_ORP, "orp", currentData.orp, "mV");
            publishSensorData(TOPIC_TDS, "tds", currentData.tds, "ppm");
            publishSensorData(TOPIC_EC, "ec", currentData.ec, "μS/cm");
            publishSensorData(TOPIC_SALT, "salinity", currentData.salinity, "ppt");
            publishSensorData(TOPIC_TEMP, "temperature", currentData.temperature, "°C");
            
            Serial.println(">>> Данные успешно опубликованы\n");
            blinkLED(1);
        }
    }

    // Небольшая задержка для предотвращения сброса watchdog таймера
    delay(10);
}

// ============================================================================
// ФУНКЦИИ WIFI
// ============================================================================

/**
 * Инициализация подключения WiFi с использованием WiFiManager
 * Использует жестко заданные учетные данные, если WiFiManager не сработает
 */
void setupWiFi() {
    Serial.println(">>> Инициализация WiFi...");
    
    WiFi.mode(WIFI_STA);
    
    // Попытка использовать WiFiManager для простой настройки
    WiFiManager wm;
    
    // Раскомментируйте для сброса настроек WiFi при тестировании
    // wm.resetSettings();
    
    wm.setConfigPortalTimeout(180); // Таймаут 3 минуты
    
    // Попытка подключения с WiFiManager
    bool wmConnected = wm.autoConnect("WaterMonitor-AP", "waterquality");
    
    if (!wmConnected) {
        Serial.println("WiFiManager не сработал, используем жестко заданные учетные данные");
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        
        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 20) {
            delay(500);
            Serial.print(".");
            attempts++;
        }
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        wifiConnected = true;
        Serial.println("\n✓ WiFi успешно подключен!");
        Serial.print("IP адрес: ");
        Serial.println(WiFi.localIP());
        Serial.print("Сила сигнала: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
    } else {
        wifiConnected = false;
        Serial.println("\n✗ Не удалось подключиться к WiFi!");
    }
}

/**
 * Проверка статуса подключения WiFi
 */
void checkWiFiConnection() {
    if (WiFi.status() == WL_CONNECTED) {
        if (!wifiConnected) {
            wifiConnected = true;
            Serial.println("✓ WiFi переподключен");
        }
    } else {
        if (wifiConnected) {
            wifiConnected = false;
            Serial.println("✗ Подключение WiFi потеряно");
        }
        reconnectWiFi();
    }
}

/**
 * Попытка переподключения к WiFi
 */
void reconnectWiFi() {
    Serial.println(">>> Попытка переподключения к WiFi...");
    
    WiFi.disconnect();
    delay(100);
    WiFi.begin();
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 10) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        wifiConnected = true;
        Serial.println("\n✓ WiFi успешно переподключен!");
    }
}

// ============================================================================
// ФУНКЦИИ MQTT
// ============================================================================

/**
 * Инициализация MQTT клиента
 */
void setupMQTT() {
    Serial.println(">>> Инициализация MQTT клиента...");
    
    mqttClient.setServer(config.mqttBroker, config.mqttPort);
    mqttClient.setCallback(mqttCallback);
    mqttClient.setBufferSize(512); // Увеличение размера буфера для JSON сообщений
    
    Serial.printf("MQTT Брокер: %s:%d\n", config.mqttBroker, config.mqttPort);
}

/**
 * Проверка статуса подключения MQTT
 */
void checkMQTTConnection() {
    if (!mqttClient.connected()) {
        if (mqttConnected) {
            mqttConnected = false;
            Serial.println("✗ Подключение MQTT потеряно");
        }
        reconnectMQTT();
    } else {
        if (!mqttConnected) {
            mqttConnected = true;
        }
    }
}

/**
 * Попытка переподключения к MQTT брокеру
 */
void reconnectMQTT() {
    if (!wifiConnected) {
        return; // Невозможно подключиться к MQTT без WiFi
    }
    
    Serial.print(">>> Подключение к MQTT брокеру... ");
    
    // Попытка подключения
    if (mqttClient.connect(MQTT_CLIENT_ID, config.mqttUser, config.mqttPassword)) {
        mqttConnected = true;
        Serial.println("✓ Подключено!");
        
        // Публикация статуса онлайн
        mqttClient.publish(TOPIC_STATUS, "{\"status\":\"online\"}", true);
        
        // Подписка на топики управления при необходимости
        // mqttClient.subscribe("water_monitor/control/#");
        
    } else {
        mqttConnected = false;
        Serial.print("✗ Ошибка, код=");
        Serial.println(mqttClient.state());
    }
}

/**
 * Публикация данных датчика в MQTT топик
 * 
 * @param topic MQTT топик для публикации
 * @param sensorName Имя датчика
 * @param value Значение датчика
 * @param unit Единица измерения
 */
void publishSensorData(const char* topic, const char* sensorName, float value, const char* unit) {
    if (!mqttConnected) {
        return;
    }
    
    // Создание JSON документа
    StaticJsonDocument<256> doc;
    doc["timestamp"] = getUnixTimestamp();
    doc["sensor"] = sensorName;
    doc["value"] = round(value * 100) / 100.0; // Округление до 2 знаков после запятой
    doc["unit"] = unit;
    doc["device_id"] = MQTT_CLIENT_ID;
    
    // Сериализация JSON в строку
    char jsonBuffer[256];
    serializeJson(doc, jsonBuffer);
    
    // Публикация с QoS 1 и флагом retain
    bool success = mqttClient.publish(topic, jsonBuffer, true);
    
    if (success) {
        Serial.printf("  ✓ %s: %.2f %s\n", sensorName, value, unit);
    } else {
        Serial.printf("  ✗ Не удалось опубликовать %s\n", sensorName);
    }
}

/**
 * MQTT callback для полученных сообщений
 * 
 * @param topic Топик полученного сообщения
 * @param payload Полезная нагрузка сообщения
 * @param length Длина полезной нагрузки
 */
void mqttCallback(char* topic, byte* payload, unsigned int length) {
    Serial.print(">>> Получено сообщение [");
    Serial.print(topic);
    Serial.print("]: ");
    
    for (unsigned int i = 0; i < length; i++) {
        Serial.print((char)payload[i]);
    }
    Serial.println();
    
    // Разбор и обработка команд здесь при необходимости
}

// ============================================================================
// ФУНКЦИИ ДАТЧИКОВ
// ============================================================================

/**
 * Инициализация всех датчиков
 */
void initSensors() {
    Serial.println(">>> Инициализация датчиков...");
    
    // Инициализация UART для связи с датчиками (если используются UART датчики)
    Serial2.begin(UART_BAUD_RATE, SERIAL_8N1, UART_SENSOR_RX, UART_SENSOR_TX);
    Serial.println("  ✓ UART инициализирован для связи с датчиками");
    
    // Настройка аналоговых пинов для чтения (если используются аналоговые датчики)
    pinMode(PIN_PH_SENSOR, INPUT);
    pinMode(PIN_ORP_SENSOR, INPUT);
    pinMode(PIN_TDS_SENSOR, INPUT);
    pinMode(PIN_EC_SENSOR, INPUT);
    pinMode(PIN_SALT_SENSOR, INPUT);
    pinMode(PIN_TEMP_SENSOR, INPUT);
    
    Serial.println("  ✓ Аналоговые пины датчиков настроены");
    
    // Инициализация буферов для усреднения
    for (int i = 0; i < AVERAGING_SAMPLES; i++) {
        phBuffer[i] = 7.0;    // Нейтральный pH
        orpBuffer[i] = 0.0;
        tdsBuffer[i] = 0.0;
        ecBuffer[i] = 0.0;
        saltBuffer[i] = 0.0;
        tempBuffer[i] = 25.0; // Комнатная температура
    }
    
    sensorsInitialized = true;
    Serial.println("✓ Датчики успешно инициализированы");
}

/**
 * Чтение датчика pH
 * 
 * @return Значение pH (0-14)
 */
float readPHSensor() {
    // Чтение аналогового значения с датчика pH
    int rawValue = analogRead(PIN_PH_SENSOR);
    
    // Преобразование в напряжение (ESP32 ADC: 0-4095 = 0-3.3В)
    float voltage = rawValue * (3.3 / 4095.0);
    
    // Преобразование напряжения в pH (типично: 2.5В = pH 7, 0.18В на единицу pH)
    // Настройте формулу в соответствии с калибровкой вашего датчика
    float ph = 7.0 + ((2.5 - voltage) / 0.18);
    
    // Применение калибровки
    ph = (ph * PH_CALIBRATION_SLOPE) + PH_CALIBRATION_OFFSET;
    
    // Ограничение до допустимого диапазона pH
    ph = constrain(ph, 0.0, 14.0);
    
    return ph;
}

/**
 * Чтение датчика ORP (окислительно-восстановительный потенциал)
 * 
 * @return Значение ORP в мВ
 */
float readORPSensor() {
    // Чтение аналогового значения с датчика ORP
    int rawValue = analogRead(PIN_ORP_SENSOR);
    
    // Преобразование в напряжение
    float voltage = rawValue * (3.3 / 4095.0);
    
    // Преобразование напряжения в ORP в мВ (типичный диапазон: -2000 до +2000 мВ)
    // Настройте формулу в соответствии с вашим датчиком
    float orp = ((voltage - 1.65) / 1.65) * 2000.0;
    
    // Применение калибровки
    orp = orp + ORP_CALIBRATION_OFFSET;
    
    return orp;
}

/**
 * Чтение датчика TDS (общее содержание растворенных веществ)
 * 
 * @return Значение TDS в ppm
 */
float readTDSSensor() {
    // Чтение аналогового значения с датчика TDS
    int rawValue = analogRead(PIN_TDS_SENSOR);
    
    // Преобразование в напряжение
    float voltage = rawValue * (3.3 / 4095.0);
    
    // Температурная компенсация (упрощенная - используйте реальную температуру для лучшей точности)
    float temperature = currentData.temperature > 0 ? currentData.temperature : 25.0;
    float compensationCoefficient = 1.0 + 0.02 * (temperature - 25.0);
    
    // Преобразование напряжения в TDS в ppm
    // Типичная формула: TDS (ppm) = (133.42 * напряжение^3 - 255.86 * напряжение^2 + 857.39 * напряжение) * 0.5
    float tds = (133.42 * voltage * voltage * voltage - 255.86 * voltage * voltage + 857.39 * voltage) * TDS_CALIBRATION_FACTOR;
    tds = tds / compensationCoefficient;
    
    return max(0.0f, tds);
}

/**
 * Чтение датчика EC (электропроводность)
 * 
 * @return Значение EC в μS/см
 */
float readECSensor() {
    // Чтение аналогового значения с датчика EC
    int rawValue = analogRead(PIN_EC_SENSOR);
    
    // Преобразование в напряжение
    float voltage = rawValue * (3.3 / 4095.0);
    
    // Температурная компенсация
    float temperature = currentData.temperature > 0 ? currentData.temperature : 25.0;
    float compensationCoefficient = 1.0 + 0.019 * (temperature - 25.0);
    
    // Преобразование напряжения в EC в μS/см
    // EC связано с TDS: EC (μS/см) ≈ TDS (ppm) * 2
    float ec = ((133.42 * voltage * voltage * voltage - 255.86 * voltage * voltage + 857.39 * voltage) * 2.0);
    ec = (ec * EC_CALIBRATION_FACTOR) / compensationCoefficient;
    
    return max(0.0f, ec);
}

/**
 * Чтение датчика солености
 * 
 * @return Значение солености в ppt (частей на тысячу)
 */
float readSaltSensor() {
    // Чтение аналогового значения с датчика солености
    int rawValue = analogRead(PIN_SALT_SENSOR);
    
    // Преобразование в напряжение
    float voltage = rawValue * (3.3 / 4095.0);
    
    // Соленость может быть рассчитана из EC или TDS
    // Упрощенная формула: Соленость (ppt) = TDS (ppm) / 1000
    float ec = currentData.ec > 0 ? currentData.ec : readECSensor();
    float salinity = ec / 2000.0; // Приблизительное преобразование
    
    return max(0.0f, salinity);
}

/**
 * Чтение датчика температуры
 * 
 * @return Температура в °C
 */
float readTemperatureSensor() {
    // Чтение аналогового значения с датчика температуры
    int rawValue = analogRead(PIN_TEMP_SENSOR);
    
    // Преобразование в напряжение
    float voltage = rawValue * (3.3 / 4095.0);
    
    // Преобразование напряжения в температуру (зависит от типа датчика)
    // Пример для LM35: 10мВ на °C, поэтому: temp = напряжение * 100
    // Пример для NTC терморезистора: требует более сложных расчетов
    // Это упрощенное линейное преобразование - настройте для вашего датчика
    float temperature = voltage * 100.0; // Для датчика типа LM35
    
    // Ограничение до разумного диапазона
    temperature = constrain(temperature, -10.0, 100.0);
    
    return temperature;
}

/**
 * Чтение всех датчиков и обновление текущих данных усредненными значениями
 */
void readAllSensors() {
    if (!sensorsInitialized) {
        Serial.println("✗ Датчики не инициализированы");
        return;
    }
    
    // Сначала читаем температуру (нужна для компенсации)
    float temp = readTemperatureSensor();
    addToBuffer(tempBuffer, temp);
    currentData.temperature = calculateAverage(tempBuffer, AVERAGING_SAMPLES);
    
    // Читаем все остальные датчики
    float ph = readPHSensor();
    addToBuffer(phBuffer, ph);
    currentData.ph = calculateAverage(phBuffer, AVERAGING_SAMPLES);
    
    float orp = readORPSensor();
    addToBuffer(orpBuffer, orp);
    currentData.orp = calculateAverage(orpBuffer, AVERAGING_SAMPLES);
    
    float tds = readTDSSensor();
    addToBuffer(tdsBuffer, tds);
    currentData.tds = calculateAverage(tdsBuffer, AVERAGING_SAMPLES);
    
    float ec = readECSensor();
    addToBuffer(ecBuffer, ec);
    currentData.ec = calculateAverage(ecBuffer, AVERAGING_SAMPLES);
    
    float salt = readSaltSensor();
    addToBuffer(saltBuffer, salt);
    currentData.salinity = calculateAverage(saltBuffer, AVERAGING_SAMPLES);
    
    // Обновление временной метки
    currentData.timestamp = getUnixTimestamp();
    currentData.valid = true;
    
    // Отметка буферов как инициализированных после первого полного цикла
    if (bufferIndex >= AVERAGING_SAMPLES) {
        buffersInitialized = true;
    }
}

/**
 * Добавление значения в кольцевой буфер
 * 
 * @param buffer Указатель на массив буфера
 * @param value Значение для добавления
 */
void addToBuffer(float* buffer, float value) {
    buffer[bufferIndex % AVERAGING_SAMPLES] = value;
}

/**
 * Вычисление среднего значения буфера
 * 
 * @param buffer Указатель на массив буфера
 * @param size Размер буфера
 * @return Среднее значение
 */
float calculateAverage(float* buffer, int size) {
    float sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += buffer[i];
    }
    return sum / size;
}

// ============================================================================
// ФУНКЦИИ КОНФИГУРАЦИИ
// ============================================================================

/**
 * Загрузка конфигурации из SPIFFS
 */
void loadConfig() {
    Serial.println(">>> Загрузка конфигурации...");
    
    // Установка значений по умолчанию
    strcpy(config.mqttBroker, MQTT_BROKER);
    config.mqttPort = MQTT_PORT;
    strcpy(config.mqttUser, MQTT_USER);
    strcpy(config.mqttPassword, MQTT_PASSWORD);
    config.publishInterval = MQTT_PUBLISH_INTERVAL;
    config.enableOTA = true;
    
    // Попытка загрузки из файла
    File configFile = SPIFFS.open("/config.json", "r");
    if (!configFile) {
        Serial.println("  ! Файл конфигурации не найден, используем значения по умолчанию");
        return;
    }
    
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, configFile);
    configFile.close();
    
    if (error) {
        Serial.println("  ! Не удалось разобрать файл конфигурации, используем значения по умолчанию");
        return;
    }
    
    // Загрузка значений из JSON
    if (doc.containsKey("mqttBroker")) strcpy(config.mqttBroker, doc["mqttBroker"]);
    if (doc.containsKey("mqttPort")) config.mqttPort = doc["mqttPort"];
    if (doc.containsKey("mqttUser")) strcpy(config.mqttUser, doc["mqttUser"]);
    if (doc.containsKey("mqttPassword")) strcpy(config.mqttPassword, doc["mqttPassword"]);
    if (doc.containsKey("publishInterval")) config.publishInterval = doc["publishInterval"];
    if (doc.containsKey("enableOTA")) config.enableOTA = doc["enableOTA"];
    
    Serial.println("✓ Конфигурация успешно загружена");
}

/**
 * Сохранение конфигурации в SPIFFS
 */
void saveConfig() {
    Serial.println(">>> Сохранение конфигурации...");
    
    StaticJsonDocument<512> doc;
    doc["mqttBroker"] = config.mqttBroker;
    doc["mqttPort"] = config.mqttPort;
    doc["mqttUser"] = config.mqttUser;
    doc["mqttPassword"] = config.mqttPassword;
    doc["publishInterval"] = config.publishInterval;
    doc["enableOTA"] = config.enableOTA;
    
    File configFile = SPIFFS.open("/config.json", "w");
    if (!configFile) {
        Serial.println("✗ Не удалось открыть файл конфигурации для записи");
        return;
    }
    
    serializeJson(doc, configFile);
    configFile.close();
    
    Serial.println("✓ Конфигурация успешно сохранена");
}

/**
 * Сброс конфигурации к значениям по умолчанию
 */
void resetConfig() {
    Serial.println(">>> Сброс конфигурации к значениям по умолчанию...");
    SPIFFS.remove("/config.json");
    loadConfig();
}

// ============================================================================
// ФУНКЦИИ ВЕБ-СЕРВЕРА
// ============================================================================

/**
 * Настройка веб-сервера для конфигурации
 */
void setupWebServer() {
    Serial.println(">>> Запуск веб-сервера...");
    
    webServer.on("/", handleRoot);
    webServer.on("/config", handleConfig);
    webServer.on("/save", HTTP_POST, handleSaveConfig);
    webServer.on("/status", handleStatus);
    webServer.on("/restart", handleRestart);
    
    webServer.begin();
    Serial.printf("✓ Веб-сервер запущен на порту %d\n", WEB_SERVER_PORT);
}

/**
 * Обработка запроса главной страницы
 */
void handleRoot() {
    String html = "<!DOCTYPE html><html><head>";
    html += "<title>Water Quality Monitor</title>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>body{font-family:Arial;margin:20px;background:#f0f0f0}";
    html += ".container{max-width:800px;margin:0 auto;background:white;padding:20px;border-radius:10px;box-shadow:0 2px 5px rgba(0,0,0,0.1)}";
    html += "h1{color:#333;text-align:center}h2{color:#666;border-bottom:2px solid #4CAF50;padding-bottom:10px}";
    html += ".sensor-data{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:15px;margin:20px 0}";
    html += ".sensor-card{background:#f9f9f9;padding:15px;border-radius:5px;border-left:4px solid #4CAF50}";
    html += ".sensor-value{font-size:24px;font-weight:bold;color:#4CAF50}";
    html += ".sensor-label{color:#666;font-size:14px}";
    html += "button{background:#4CAF50;color:white;border:none;padding:10px 20px;border-radius:5px;cursor:pointer;margin:5px}";
    html += "button:hover{background:#45a049}";
    html += ".status{padding:10px;border-radius:5px;margin:10px 0}";
    html += ".online{background:#d4edda;color:#155724}.offline{background:#f8d7da;color:#721c24}";
    html += "</style></head><body>";
    html += "<div class='container'>";
    html += "<h1>🌊 Water Quality Monitor</h1>";
    html += "<h2>Current Readings</h2>";
    html += "<div class='sensor-data'>";
    html += "<div class='sensor-card'><div class='sensor-label'>pH</div><div class='sensor-value'>" + String(currentData.ph, 2) + "</div></div>";
    html += "<div class='sensor-card'><div class='sensor-label'>ORP (mV)</div><div class='sensor-value'>" + String(currentData.orp, 1) + "</div></div>";
    html += "<div class='sensor-card'><div class='sensor-label'>TDS (ppm)</div><div class='sensor-value'>" + String(currentData.tds, 1) + "</div></div>";
    html += "<div class='sensor-card'><div class='sensor-label'>EC (μS/cm)</div><div class='sensor-value'>" + String(currentData.ec, 1) + "</div></div>";
    html += "<div class='sensor-card'><div class='sensor-label'>Salinity (ppt)</div><div class='sensor-value'>" + String(currentData.salinity, 2) + "</div></div>";
    html += "<div class='sensor-card'><div class='sensor-label'>Temperature (°C)</div><div class='sensor-value'>" + String(currentData.temperature, 1) + "</div></div>";
    html += "</div>";
    html += "<h2>System Status</h2>";
    html += "<div class='status " + String(wifiConnected ? "online" : "offline") + "'>WiFi: " + String(wifiConnected ? "Connected" : "Disconnected") + "</div>";
    html += "<div class='status " + String(mqttConnected ? "online" : "offline") + "'>MQTT: " + String(mqttConnected ? "Connected" : "Disconnected") + "</div>";
    html += "<div style='text-align:center;margin-top:20px'>";
    html += "<button onclick=\"location.href='/config'\">Configuration</button>";
    html += "<button onclick=\"location.href='/status'\">Status JSON</button>";
    html += "<button onclick=\"if(confirm('Restart device?'))location.href='/restart'\">Restart</button>";
    html += "</div></div>";
    html += "<script>setTimeout(function(){location.reload()},5000)</script>"; // Автообновление каждые 5 секунд
    html += "</body></html>";
    
    webServer.send(200, "text/html", html);
}

/**
 * Обработка запроса страницы конфигурации
 */
void handleConfig() {
    String html = "<!DOCTYPE html><html><head>";
    html += "<title>Configuration</title>";
    html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    html += "<style>body{font-family:Arial;margin:20px;background:#f0f0f0}";
    html += ".container{max-width:600px;margin:0 auto;background:white;padding:20px;border-radius:10px}";
    html += "h1{color:#333;text-align:center}";
    html += "label{display:block;margin:10px 0 5px;color:#666}";
    html += "input{width:100%;padding:8px;margin-bottom:10px;border:1px solid #ddd;border-radius:4px;box-sizing:border-box}";
    html += "button{background:#4CAF50;color:white;border:none;padding:10px 20px;border-radius:5px;cursor:pointer;width:100%;margin-top:10px}";
    html += "</style></head><body>";
    html += "<div class='container'>";
    html += "<h1>⚙️ Configuration</h1>";
    html += "<form action='/save' method='POST'>";
    html += "<label>MQTT Broker:</label><input name='mqttBroker' value='" + String(config.mqttBroker) + "'>";
    html += "<label>MQTT Port:</label><input name='mqttPort' type='number' value='" + String(config.mqttPort) + "'>";
    html += "<label>MQTT User:</label><input name='mqttUser' value='" + String(config.mqttUser) + "'>";
    html += "<label>MQTT Password:</label><input name='mqttPassword' type='password' value='" + String(config.mqttPassword) + "'>";
    html += "<label>Publish Interval (ms):</label><input name='publishInterval' type='number' value='" + String(config.publishInterval) + "'>";
    html += "<button type='submit'>Save Configuration</button>";
    html += "</form>";
    html += "<button onclick=\"location.href='/'\">Back to Home</button>";
    html += "</div></body></html>";
    
    webServer.send(200, "text/html", html);
}

/**
 * Обработка запроса сохранения конфигурации
 */
void handleSaveConfig() {
    if (webServer.hasArg("mqttBroker")) strcpy(config.mqttBroker, webServer.arg("mqttBroker").c_str());
    if (webServer.hasArg("mqttPort")) config.mqttPort = webServer.arg("mqttPort").toInt();
    if (webServer.hasArg("mqttUser")) strcpy(config.mqttUser, webServer.arg("mqttUser").c_str());
    if (webServer.hasArg("mqttPassword")) strcpy(config.mqttPassword, webServer.arg("mqttPassword").c_str());
    if (webServer.hasArg("publishInterval")) config.publishInterval = webServer.arg("publishInterval").toInt();
    
    saveConfig();
    
    String html = "<!DOCTYPE html><html><head>";
    html += "<meta http-equiv='refresh' content='3;url=/'>";
    html += "<style>body{font-family:Arial;text-align:center;padding:50px;background:#f0f0f0}</style>";
    html += "</head><body><h1>✓ Конфигурация сохранена!</h1><p>Перенаправление...</p></body></html>";
    
    webServer.send(200, "text/html", html);
    
    // Переподключение MQTT с новыми настройками
    mqttClient.disconnect();
    setupMQTT();
}

/**
 * Обработка запроса статуса JSON
 */
void handleStatus() {
    StaticJsonDocument<512> doc;
    doc["wifi_connected"] = wifiConnected;
    doc["mqtt_connected"] = mqttConnected;
    doc["wifi_rssi"] = WiFi.RSSI();
    doc["ip_address"] = WiFi.localIP().toString();
    doc["uptime"] = millis() / 1000;
    doc["free_heap"] = ESP.getFreeHeap();
    
    JsonObject sensors = doc.createNestedObject("sensors");
    sensors["ph"] = currentData.ph;
    sensors["orp"] = currentData.orp;
    sensors["tds"] = currentData.tds;
    sensors["ec"] = currentData.ec;
    sensors["salinity"] = currentData.salinity;
    sensors["temperature"] = currentData.temperature;
    sensors["timestamp"] = currentData.timestamp;
    
    String json;
    serializeJson(doc, json);
    webServer.send(200, "application/json", json);
}

/**
 * Обработка запроса перезагрузки
 */
void handleRestart() {
    String html = "<!DOCTYPE html><html><head>";
    html += "<meta http-equiv='refresh' content='10;url=/'>";
    html += "<style>body{font-family:Arial;text-align:center;padding:50px;background:#f0f0f0}</style>";
    html += "</head><body><h1>🔄 Перезагрузка...</h1><p>Пожалуйста, подождите...</p></body></html>";
    
    webServer.send(200, "text/html", html);
    delay(1000);
    ESP.restart();
}

// ============================================================================
// ФУНКЦИИ OTA
// ============================================================================

/**
 * Настройка обновлений Over-The-Air (OTA)
 */
void setupOTA() {
    Serial.println(">>> Настройка OTA обновлений...");
    
    ArduinoOTA.setHostname("water-monitor");
    ArduinoOTA.setPassword("waterquality"); // Измените это!
    
    ArduinoOTA.onStart([]() {
        String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
        Serial.println(">>> OTA обновление начато: " + type);
        // Остановка MQTT во время обновления
        mqttClient.disconnect();
    });
    
    ArduinoOTA.onEnd([]() {
        Serial.println("\n>>> OTA обновление завершено!");
    });
    
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        Serial.printf("Прогресс: %u%%\r", (progress / (total / 100)));
    });
    
    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("✗ OTA Ошибка[%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("Ошибка аутентификации");
        else if (error == OTA_BEGIN_ERROR) Serial.println("Ошибка начала");
        else if (error == OTA_CONNECT_ERROR) Serial.println("Ошибка подключения");
        else if (error == OTA_RECEIVE_ERROR) Serial.println("Ошибка приема");
        else if (error == OTA_END_ERROR) Serial.println("Ошибка завершения");
    });
    
    ArduinoOTA.begin();
    Serial.println("✓ OTA обновления включены");
}

// ============================================================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
// ============================================================================

/**
 * Настройка синхронизации времени с NTP сервером
 */
void setupTime() {
    Serial.println(">>> Синхронизация времени с NTP сервером...");
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
    
    // Ожидание установки времени
    int attempts = 0;
    while (time(nullptr) < 100000 && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    Serial.println();
    
    if (time(nullptr) > 100000) {
        Serial.println("✓ Время синхронизировано");
    } else {
        Serial.println("✗ Не удалось синхронизировать время");
    }
}

/**
 * Получение текущей Unix временной метки
 * 
 * @return Текущая временная метка в секундах
 */
unsigned long getUnixTimestamp() {
    return time(nullptr);
}

/**
 * Вывод данных датчиков в Serial для отладки
 */
void printSensorData() {
    Serial.println("\n--- Показания датчиков ---");
    Serial.printf("pH:          %.2f\n", currentData.ph);
    Serial.printf("ORP:         %.1f мВ\n", currentData.orp);
    Serial.printf("TDS:         %.1f ppm\n", currentData.tds);
    Serial.printf("EC:          %.1f μS/см\n", currentData.ec);
    Serial.printf("Соленость:   %.2f ppt\n", currentData.salinity);
    Serial.printf("Температура: %.1f °C\n", currentData.temperature);
    Serial.printf("Временная метка: %lu\n", currentData.timestamp);
    Serial.println("--------------------------\n");
}

/**
 * Мигание встроенного светодиода
 * 
 * @param times Количество миганий
 */
void blinkLED(int times) {
    for (int i = 0; i < times; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(100);
        digitalWrite(LED_BUILTIN, LOW);
        delay(100);
    }
}

