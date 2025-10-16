# ESP32 + DHT11 → HTTP POST (JSON)

Acest proiect citește **temperatura** și **umiditatea** de la un senzor **DHT11** conectat la **ESP32**
și trimite datele ca **JSON** prin HTTP POST către un server (ex: Flask).

> 🔒 Logica originală a codului a fost păstrată — am adăugat doar comentarii și acest README.

## Hardware

- **ESP32** (DevKitC sau similar)
- **DHT11** pe pinul **GPIO 4** (configurabil prin `#define DHT_PIN GPIO_NUM_4`)
- Alimentare 3.3V, rezistență de pull-up între `Vcc` și `Data` (dacă modulul DHT nu o include)

## Software (Arduino IDE)

1. Placă: **ESP32** (instalează boards manager: Espressif Systems)
2. Biblioteci:
   - `DHT sensor library` (Adafruit)
   - `Adafruit Unified Sensor`
3. Configurează în cod SSID/PASS și URL-ul serverului:
   ```cpp
   #define WIFI_SSID "WiFiName"
   #define WIFI_PASS "WiFiPass"
   #define HTTP_URL  "http://<server>:5000/add"
   ```
4. Compilează & upload.

## Alternative: PlatformIO

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps =
  adafruit/DHT sensor library
  adafruit/Adafruit Unified Sensor
```

## Protocol HTTP

- **Endpoint**: `POST /add`
- **Headers**: `Content-Type: application/json`
- **Body**:
  ```json
  {"temperature": 21.7, "humidity": 42.5}
  ```

## Server Flask pentru test (inclus)

Rulează un server local care acceptă datele și le salvează în CSV:

```bash
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
python server.py
```

## Securitate & bune practici

- Nu comita date sensibile (SSID/parole). Folosește `secrets.h` (inclus într-un `.gitignore`).
- Folosește HTTPS și validează certificatul în producție.
- Rate limiting / backoff dacă serverul răspunde cu erori.

## Licență

MIT — modifică după preferință.
