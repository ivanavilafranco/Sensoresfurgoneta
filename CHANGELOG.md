# Cambios

Formato basado en [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/). Las versiones se marcan con tags de git.

## [Sin publicar]

### Añadido
- `prueba-esp32-oled.yaml`: prueba de la ESP32 DevKit V1 (WROOM-32, CH340) con OLED 0.96" en GPIO21/22.
- Proyectos ESPHome que estaban solo en local (`C:\esphome`): rastreador GPS con Ruhavik, prueba de GPS en modo demo, alarma, trampilla con servo, cámara ESP32-CAM y sensor DHT11 + DS18B20. Las claves pasan a `!secret`.

### Pendiente
- Panel v2 con ESP32 y pantalla TFT de 2.8". Ver la [hoja de ruta](docs/roadmap.md).

## [1.0.0] - 2026-12-22 · Panel OLED

### Añadido
- README, documentación en `docs/` (arquitectura, topics MQTT, hardware, hoja de ruta) y este CHANGELOG.
- `.gitignore` y la plantilla `esphome/secrets.yaml.example`.

### Cambiado
- Repositorio reorganizado en `esphome/` y `arduino/espnow-legacy/`, conservando el historial.
- Los archivos ESPHome tienen ahora extensión `.yaml`.

### Seguridad
- Se quitan de la versión histórica del panel el SSID y la clave del punto de acceso, que estaban en claro.

## [0.2.0] - 2026-10-20 · ESPHome

### Añadido
- Panel ESPHome en NodeMCU ESP8266 con OLED: menú de 12 páginas, datos de Venus OS por MQTT y estado de los relés Dingtian.

## [0.1.0] - 2026-01-28 · ESP-NOW

### Añadido
- Sketches Arduino con ESP-NOW: sensor DHT11, PIR con buzzer (uno y dos tonos) y pantalla principal OLED.
