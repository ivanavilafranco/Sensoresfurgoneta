# Sensores furgoneta · Panel camper

Paneles y sensores para mi furgoneta camper. Muestran en una pantalla los datos de la instalación Victron (batería, solar, consumo), las temperaturas, el nivel de los depósitos de agua y el estado de los relés. Todo se lee por **MQTT** desde una **Raspberry Pi 4 con Venus OS**.

> Estado actual: **v1.0, panel OLED funcionando** (ESP8266 + OLED 128x64 con ESPHome).
> Siguiente paso: **panel v2 con ESP32 y pantalla TFT táctil de 2.8"**, con el tiempo según la posición GPS. Ver la [hoja de ruta](docs/roadmap.md).

## Cómo encaja todo

```mermaid
flowchart LR
    subgraph Victron
        MPPT[MPPT solar]
        BAT[Batería / monitor]
        TANK[Sensores depósitos]
        TEMP[Sensores temperatura]
    end
    MPPT & BAT & TANK & TEMP --> PI[Raspberry Pi 4<br/>Venus OS]
    DT[Dingtian DT-R016<br/>16 relés] <-->|MQTT| PI
    PI <-->|MQTT| P1[Panel v1<br/>ESP8266 + OLED]
    PI <-.->|MQTT| P2[Panel v2<br/>ESP32 + TFT 2.8''<br/>en desarrollo]
    ROUTER[Router Cudy 4G] --- PI
    ROUTER -.->|internet| METEO[Previsión del tiempo]
    P2 -.-> METEO
```

Encontrarás el detalle en [docs/arquitectura.md](docs/arquitectura.md).

## Contenido del repositorio

| Ruta | Qué es |
|---|---|
| [esphome/panel-oled-esp8266.yaml](esphome/panel-oled-esp8266.yaml) | **Panel actual.** NodeMCU ESP8266 con OLED, 12 páginas de menú y datos por MQTT |
| [esphome/prueba-esp32-oled.yaml](esphome/prueba-esp32-oled.yaml) | Prueba de la placa ESP32 DevKit V1 + OLED 0.96" (reloj, red, sistema) |
| [esphome/gps-camper-ruhavik.yaml](esphome/gps-camper-ruhavik.yaml) | Rastreador GPS en ESP32-C3 + OLED, con envío a Ruhavik ([include/ruhavik.h](esphome/include/ruhavik.h)) |
| [esphome/gps-camper-oled-demo.yaml](esphome/gps-camper-oled-demo.yaml) | Prueba del GPS con datos simulados |
| [esphome/alarma-camper.yaml](esphome/alarma-camper.yaml) | Alarma en ESP32-C3: puertas, inclinación, PIR, humo, gas y pánico |
| [esphome/trampillas-servo.yaml](esphome/trampillas-servo.yaml) | Trampilla con servo por MQTT (ESP8266 + OLED) |
| [esphome/camara-camper.yaml](esphome/camara-camper.yaml) | Cámara ESP32-CAM con streaming |
| [esphome/sensor-ambiente-dht-ds18b20.yaml](esphome/sensor-ambiente-dht-ds18b20.yaml) | Temperatura y humedad (DHT11 + DS18B20) por MQTT |
| [esphome/secrets.yaml.example](esphome/secrets.yaml.example) | Plantilla de claves. Cópiala como `secrets.yaml` |
| [esphome/historico/](esphome/historico/) | Versiones anteriores del panel, solo como referencia |
| [arduino/espnow-legacy/](arduino/espnow-legacy/) | Primera versión: sketches Arduino con ESP-NOW (DHT11, PIR + buzzer, pantalla) |
| [docs/](docs/) | Arquitectura, topics MQTT, hardware y hoja de ruta |
| [CHANGELOG.md](CHANGELOG.md) | Evolución del proyecto por versiones |

## Puesta en marcha del panel

1. Instala [ESPHome](https://esphome.io/guides/installing_esphome).
2. Copia `esphome/secrets.yaml.example` como `esphome/secrets.yaml` y rellena tu WiFi.
3. En `panel-oled-esp8266.yaml`, ajusta las sustituciones del principio:
   - `broker_ip` y `broker_port`: la Raspberry con Venus OS.
   - `portal_venus`: el ID del portal VRM (Venus OS → Ajustes → VRM online portal).
   - `dingtian`: el ID de cliente MQTT del módulo de relés.
4. Compila y flashea con `esphome run esphome/panel-oled-esp8266.yaml`.

El panel tiene una web en `http://<ip-del-panel>` con botones para cambiar de página y para probar la conexión con el broker.

## Proyectos relacionados

- [Dingtian-16relay-Venus-OS-Raspberry-Pi-](https://github.com/ivanavilafranco/Dingtian-16relay-Venus-OS-Raspberry-Pi-): integración de los 16 relés con Venus OS.
- [Venus-Os-rasberry-pi-4](https://github.com/ivanavilafranco/Venus-Os-rasberry-pi-4): guía de RemoteGPIO en Venus OS.
- [modulorelesvitron](https://github.com/ivanavilafranco/modulorelesvitron): botones físicos y módulo de 8 relés.
