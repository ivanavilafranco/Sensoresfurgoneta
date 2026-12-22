# Hardware

## Panel v1: NodeMCU ESP8266 con OLED integrada

| Elemento | Detalle |
|---|---|
| Placa | NodeMCU v2 (ESP8266), `board: nodemcuv2` |
| Pantalla | OLED SSD1306 128x64, I2C, dirección `0x3C` |
| SDA | D5 / GPIO14 |
| SCL | D6 / GPIO12 |
| Firmware | ESPHome ([panel-oled-esp8266.yaml](../esphome/panel-oled-esp8266.yaml)) |

> No conectes otros componentes a GPIO12 ni a GPIO14, salvo dispositivos I2C que puedan compartir el bus.

## Sensores con ESP-NOW (versión antigua)

Sketches Arduino en [arduino/espnow-legacy/](../arduino/espnow-legacy/). Los sensores envían datos por ESP-NOW a la pantalla principal, sin WiFi ni broker. Antes de compilar hay que poner en `macPrincipal[]` la MAC de la pantalla.

| Sketch | Placa | Pines |
|---|---|---|
| `sensorDHT11` | ESP8266 | DHT11 en D2 |
| `sensorPIRyBuzzer` | ESP8266 | PIR salón D6/GPIO12, PIR trasera D7/GPIO13, buzzer D5/GPIO14 (un solo tono) |
| `sensor2PIRy2sonidos` | ESP8266 | Mismos pines. Tono distinto según la zona: salón 2 kHz, trasera 3 kHz, ambas alternando |
| `pantallaPrincipal` | ESP8266 + OLED | Recibe los datos y muestra ALERTA SALÓN / TRASERA o temperatura y humedad |

## Centro del sistema y periféricos

| Elemento | Detalle |
|---|---|
| Raspberry Pi 4 | Venus OS ≥ 3.66, broker MQTT |
| Dingtian DT-R016 | 16 relés + 16 entradas, 12 V, IP `192.168.1.150` |
| Módulo de 8 relés 5 V optoacoplado | Botones físicos a GPIO de la Raspberry. Ver [modulorelesvitron](https://github.com/ivanavilafranco/modulorelesvitron) |
| Router Cudy con SIM | WiFi e internet 4G |
| Alarma StarLine | Pendiente de integrar |

## Panel v2 (en estudio)

- ESP32 con WiFi y BT + pantalla TFT de 2.8" (ILI9341, 320x240, táctil).
- Opción recomendada: placa **ESP32-2432S028R** ("Cheap Yellow Display"), que trae todo integrado.
- Si se usa un *shield* de Arduino UNO de 2.8", hay que confirmar el modelo: suelen ser de bus paralelo de 8 bits y ocupan muchos pines.
- Alimentación desde 12 V con un convertidor DC-DC a 5 V filtrado, para que no se reinicie al arrancar el motor.
