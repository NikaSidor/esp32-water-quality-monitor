# Integration Examples

This document provides practical examples for integrating the ESP32 Water Quality Monitor with various platforms and services.

## 📊 Home Assistant

### Basic Sensor Configuration

Add to `configuration.yaml`:

```yaml
mqtt:
  sensor:
    # pH Sensor
    - name: "Water pH"
      state_topic: "water_monitor/ph"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "pH"
      device_class: ph
      state_class: measurement
      icon: mdi:ph
      
    # Temperature Sensor
    - name: "Water Temperature"
      state_topic: "water_monitor/temperature"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "°C"
      device_class: temperature
      state_class: measurement
      
    # ORP Sensor
    - name: "Water ORP"
      state_topic: "water_monitor/orp"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "mV"
      state_class: measurement
      icon: mdi:water-check
      
    # TDS Sensor
    - name: "Water TDS"
      state_topic: "water_monitor/tds"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "ppm"
      state_class: measurement
      icon: mdi:water-opacity
      
    # EC Sensor
    - name: "Water EC"
      state_topic: "water_monitor/ec"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "μS/cm"
      state_class: measurement
      icon: mdi:water-sync
      
    # Salinity Sensor
    - name: "Water Salinity"
      state_topic: "water_monitor/salt"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "ppt"
      state_class: measurement
      icon: mdi:shaker
```

### Advanced: Create Lovelace Dashboard

```yaml
type: vertical-stack
cards:
  - type: entities
    title: 🌊 Water Quality Monitor
    entities:
      - entity: sensor.water_ph
        name: pH Level
      - entity: sensor.water_temperature
        name: Temperature
      - entity: sensor.water_orp
        name: ORP
      - entity: sensor.water_tds
        name: Total Dissolved Solids
      - entity: sensor.water_ec
        name: Conductivity
      - entity: sensor.water_salinity
        name: Salinity
        
  - type: history-graph
    title: pH History (24h)
    hours_to_show: 24
    entities:
      - entity: sensor.water_ph
        
  - type: gauge
    entity: sensor.water_ph
    min: 0
    max: 14
    needle: true
    severity:
      green: 7
      yellow: 6
      red: 5
```

### Automations

#### Alert: pH Out of Range
```yaml
automation:
  - alias: "Alert: Pool pH Out of Range"
    trigger:
      - platform: numeric_state
        entity_id: sensor.water_ph
        below: 7.0
      - platform: numeric_state
        entity_id: sensor.water_ph
        above: 7.8
    action:
      - service: notify.mobile_app
        data:
          title: "⚠️ Pool Alert"
          message: "pH is {{ states('sensor.water_ph') }} - needs adjustment!"
          
  - alias: "Alert: High Temperature"
    trigger:
      platform: numeric_state
      entity_id: sensor.water_temperature
      above: 30
    action:
      - service: notify.telegram
        data:
          message: "Pool temperature is too high: {{ states('sensor.water_temperature') }}°C"
```

## 🔴 Node-RED

### Basic Flow: MQTT to Dashboard

```json
[
    {
        "id": "mqtt_in",
        "type": "mqtt in",
        "topic": "water_monitor/#",
        "qos": "1",
        "broker": "mqtt_broker",
        "x": 120,
        "y": 100
    },
    {
        "id": "json_parse",
        "type": "json",
        "x": 280,
        "y": 100
    },
    {
        "id": "switch_sensor",
        "type": "switch",
        "property": "payload.sensor",
        "rules": [
            {"t": "eq", "v": "ph"},
            {"t": "eq", "v": "temperature"},
            {"t": "eq", "v": "orp"},
            {"t": "eq", "v": "tds"},
            {"t": "eq", "v": "ec"},
            {"t": "eq", "v": "salinity"}
        ],
        "x": 420,
        "y": 100
    },
    {
        "id": "dashboard_ph",
        "type": "ui_gauge",
        "group": "water_quality",
        "name": "pH",
        "min": 0,
        "max": 14,
        "x": 600,
        "y": 60
    },
    {
        "id": "dashboard_temp",
        "type": "ui_chart",
        "group": "water_quality",
        "name": "Temperature",
        "x": 600,
        "y": 100
    }
]
```

### Advanced: Data Logging to InfluxDB

```javascript
// Function node: Format for InfluxDB
msg.payload = [{
    measurement: "water_quality",
    fields: {
        value: msg.payload.value
    },
    tags: {
        sensor: msg.payload.sensor,
        unit: msg.payload.unit,
        device_id: msg.payload.device_id
    },
    timestamp: msg.payload.timestamp * 1000000000  // Convert to nanoseconds
}];
return msg;
```

### Email Alert Flow

```javascript
// Function node: Check pH range
var ph = msg.payload.value;
if (ph < 7.0 || ph > 7.8) {
    msg.payload = {
        to: "admin@example.com",
        subject: "Pool pH Alert",
        text: `Pool pH is ${ph}, which is outside the safe range (7.0-7.8)`
    };
    return msg;
}
return null;
```

## 📈 InfluxDB + Grafana

### InfluxDB Setup

#### Create Database
```bash
influx
> CREATE DATABASE water_quality
> USE water_quality
> SHOW MEASUREMENTS
```

#### Node-RED to InfluxDB
```json
[
    {
        "id": "influx_out",
        "type": "influxdb out",
        "influxdb": "influx_db",
        "name": "Water Quality DB",
        "measurement": "water_quality",
        "precision": "s",
        "retentionPolicy": "",
        "x": 600,
        "y": 200
    }
]
```

### Grafana Dashboard

#### Data Source Configuration
```
Type: InfluxDB
URL: http://localhost:8086
Database: water_quality
User: admin
Password: admin
```

#### Panel: pH Time Series
```sql
SELECT mean("value") 
FROM "water_quality" 
WHERE ("sensor" = 'ph') 
AND $timeFilter 
GROUP BY time($__interval) fill(linear)
```

#### Panel: Multi-Sensor Table
```sql
SELECT last("value") as "value", "sensor", "unit"
FROM "water_quality"
WHERE $timeFilter
GROUP BY "sensor"
```

## 🐍 Python Integration

### Simple MQTT Subscriber

```python
import paho.mqtt.client as mqtt
import json
from datetime import datetime

def on_connect(client, userdata, flags, rc):
    print(f"Connected with result code {rc}")
    client.subscribe("water_monitor/#")

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    timestamp = datetime.fromtimestamp(data['timestamp'])
    
    print(f"[{timestamp}] {data['sensor']}: {data['value']} {data['unit']}")
    
    # Example: Store to database, send alert, etc.
    if data['sensor'] == 'ph':
        check_ph_level(data['value'])

def check_ph_level(ph):
    if ph < 7.0 or ph > 7.8:
        print(f"⚠️ WARNING: pH is {ph} - Out of safe range!")
        # Send email, SMS, push notification, etc.

client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

client.username_pw_set("mqtt_user", "mqtt_password")
client.connect("192.168.1.100", 1883, 60)

client.loop_forever()
```

### Data Logger to CSV

```python
import paho.mqtt.client as mqtt
import json
import csv
from datetime import datetime

csv_file = open('water_quality_log.csv', 'a', newline='')
csv_writer = csv.writer(csv_file)

# Write header if file is empty
if csv_file.tell() == 0:
    csv_writer.writerow(['Timestamp', 'Sensor', 'Value', 'Unit'])

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    timestamp = datetime.fromtimestamp(data['timestamp'])
    
    csv_writer.writerow([
        timestamp.isoformat(),
        data['sensor'],
        data['value'],
        data['unit']
    ])
    csv_file.flush()

client = mqtt.Client()
client.on_message = on_message
client.username_pw_set("mqtt_user", "mqtt_password")
client.connect("192.168.1.100", 1883, 60)
client.subscribe("water_monitor/#")
client.loop_forever()
```

### REST API Wrapper

```python
from flask import Flask, jsonify
import requests

app = Flask(__name__)

ESP32_IP = "192.168.1.100"

@app.route('/api/status')
def get_status():
    """Get current water quality status"""
    response = requests.get(f'http://{ESP32_IP}/status')
    return jsonify(response.json())

@app.route('/api/sensors')
def get_sensors():
    """Get all sensor readings"""
    response = requests.get(f'http://{ESP32_IP}/status')
    data = response.json()
    return jsonify(data['sensors'])

@app.route('/api/sensor/<sensor_name>')
def get_sensor(sensor_name):
    """Get specific sensor reading"""
    response = requests.get(f'http://{ESP32_IP}/status')
    data = response.json()
    
    if sensor_name in data['sensors']:
        return jsonify({
            'sensor': sensor_name,
            'value': data['sensors'][sensor_name]
        })
    return jsonify({'error': 'Sensor not found'}), 404

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)
```

## 📱 Mobile App Integration

### MQTT Dashboard (Android/iOS)

#### Topic Configuration
```
Topic: water_monitor/ph
Type: Gauge
Min: 0
Max: 14
Color: Green (7-7.8), Yellow (6-7), Red (other)

Topic: water_monitor/temperature
Type: Line Chart
Duration: 24 hours
Color: Blue
```

### Telegram Bot

```python
import paho.mqtt.client as mqtt
import json
from telegram import Bot
from telegram.ext import Updater, CommandHandler

bot = Bot(token='YOUR_TELEGRAM_BOT_TOKEN')
CHAT_ID = 'YOUR_CHAT_ID'

last_values = {}

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    sensor = data['sensor']
    value = data['value']
    unit = data['unit']
    
    last_values[sensor] = {'value': value, 'unit': unit}
    
    # Alert if pH is out of range
    if sensor == 'ph' and (value < 7.0 or value > 7.8):
        bot.send_message(
            chat_id=CHAT_ID,
            text=f"⚠️ pH Alert: {value} {unit}"
        )

def status_command(update, context):
    """Handler for /status command"""
    status_text = "🌊 Water Quality Status:\n\n"
    for sensor, data in last_values.items():
        status_text += f"{sensor}: {data['value']} {data['unit']}\n"
    
    update.message.reply_text(status_text)

# MQTT Client
mqtt_client = mqtt.Client()
mqtt_client.on_message = on_message
mqtt_client.connect("192.168.1.100", 1883, 60)
mqtt_client.subscribe("water_monitor/#")
mqtt_client.loop_start()

# Telegram Bot
updater = Updater(token='YOUR_TELEGRAM_BOT_TOKEN', use_context=True)
updater.dispatcher.add_handler(CommandHandler('status', status_command))
updater.start_polling()
```

## 🔔 Alert Systems

### Twilio SMS Alerts

```python
from twilio.rest import Client
import paho.mqtt.client as mqtt
import json

# Twilio credentials
TWILIO_SID = 'your_account_sid'
TWILIO_AUTH = 'your_auth_token'
TWILIO_FROM = '+1234567890'
ALERT_TO = '+0987654321'

twilio_client = Client(TWILIO_SID, TWILIO_AUTH)

def send_sms_alert(message):
    twilio_client.messages.create(
        body=message,
        from_=TWILIO_FROM,
        to=ALERT_TO
    )

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    
    if data['sensor'] == 'ph':
        ph = data['value']
        if ph < 6.5 or ph > 8.0:
            send_sms_alert(f"ALERT: Pool pH is {ph}")

mqtt_client = mqtt.Client()
mqtt_client.on_message = on_message
mqtt_client.connect("192.168.1.100", 1883)
mqtt_client.subscribe("water_monitor/#")
mqtt_client.loop_forever()
```

### Email Alerts

```python
import smtplib
from email.mime.text import MIMEText
import paho.mqtt.client as mqtt
import json

def send_email(subject, body):
    msg = MIMEText(body)
    msg['Subject'] = subject
    msg['From'] = 'alerts@example.com'
    msg['To'] = 'admin@example.com'
    
    with smtplib.SMTP('smtp.gmail.com', 587) as server:
        server.starttls()
        server.login('your_email@gmail.com', 'your_app_password')
        server.send_message(msg)

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    
    # Multiple conditions
    alerts = []
    
    if data['sensor'] == 'ph':
        if data['value'] < 7.0:
            alerts.append(f"pH too low: {data['value']}")
        elif data['value'] > 7.8:
            alerts.append(f"pH too high: {data['value']}")
    
    if data['sensor'] == 'temperature':
        if data['value'] > 30:
            alerts.append(f"Temperature too high: {data['value']}°C")
    
    if alerts:
        send_email(
            "Water Quality Alert",
            "\n".join(alerts)
        )

mqtt_client = mqtt.Client()
mqtt_client.on_message = on_message
mqtt_client.connect("192.168.1.100", 1883)
mqtt_client.subscribe("water_monitor/#")
mqtt_client.loop_forever()
```

## 📊 Data Visualization

### Matplotlib Real-time Plot

```python
import matplotlib.pyplot as plt
import matplotlib.animation as animation
from collections import deque
import paho.mqtt.client as mqtt
import json
from datetime import datetime

# Data storage (last 100 points)
times = deque(maxlen=100)
ph_values = deque(maxlen=100)
temp_values = deque(maxlen=100)

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    timestamp = datetime.fromtimestamp(data['timestamp'])
    
    times.append(timestamp)
    
    if data['sensor'] == 'ph':
        ph_values.append(data['value'])
    elif data['sensor'] == 'temperature':
        temp_values.append(data['value'])

# MQTT Client
mqtt_client = mqtt.Client()
mqtt_client.on_message = on_message
mqtt_client.connect("192.168.1.100", 1883)
mqtt_client.subscribe("water_monitor/#")
mqtt_client.loop_start()

# Plot
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 8))

def animate(i):
    ax1.clear()
    ax2.clear()
    
    if len(times) > 0:
        ax1.plot(times, ph_values, 'b-')
        ax1.set_ylabel('pH')
        ax1.set_title('pH Level Over Time')
        ax1.grid(True)
        
        ax2.plot(times, temp_values, 'r-')
        ax2.set_ylabel('Temperature (°C)')
        ax2.set_title('Temperature Over Time')
        ax2.grid(True)

ani = animation.FuncAnimation(fig, animate, interval=1000)
plt.tight_layout()
plt.show()
```

## 🔗 Webhook Integration

### HTTP POST to External Service

```python
import paho.mqtt.client as mqtt
import json
import requests

WEBHOOK_URL = "https://your-service.com/webhook"

def on_message(client, userdata, msg):
    data = json.loads(msg.payload.decode())
    
    # Forward to webhook
    response = requests.post(WEBHOOK_URL, json=data)
    
    if response.status_code == 200:
        print(f"Data sent: {data['sensor']} = {data['value']}")
    else:
        print(f"Error sending data: {response.status_code}")

mqtt_client = mqtt.Client()
mqtt_client.on_message = on_message
mqtt_client.connect("192.168.1.100", 1883)
mqtt_client.subscribe("water_monitor/#")
mqtt_client.loop_forever()
```

---

These examples should cover most common integration scenarios. Modify them according to your specific needs!

