# Hoja de ruta

## v1.x: panel OLED (actual)

- [x] Menú de 12 páginas con navegación desde la web
- [x] Lectura de Venus OS por MQTT con keepalive
- [x] Batería, solar, consumo, temperaturas y depósitos
- [x] Estado de los relés Dingtian (luces, frigorífico, tomas, inversor)
- [x] Aviso de datos caducados (más de 2 min sin MQTT)
- [ ] Confirmar el prefijo de los topics Dingtian (ver [topics-mqtt.md](topics-mqtt.md))
- [ ] Calibrar los depósitos de limpias y grises en Venus OS
- [ ] Botones físicos para navegar por el menú

## v2.0: panel ESP32 + TFT 2.8" táctil

- [ ] Elegir la placa: ESP32-2432S028R o shield de 2.8" + ESP32 (ver [hardware.md](hardware.md))
- [ ] Probar la pantalla y el táctil con ESPHome
- [ ] Interfaz con LVGL: páginas táctiles con los mismos datos que la v1
- [ ] Encender y apagar relés Dingtian desde el táctil (topics `in/rN`)
- [ ] **Tiempo según la ubicación:** tomar la posición del GPS (de Venus OS o del rastreador [gps-camper-ruhavik](../esphome/gps-camper-ruhavik.yaml) publicándola por MQTT) y pedir la previsión a [Open-Meteo](https://open-meteo.com/) (gratis y sin clave)
- [ ] Iconos del tiempo, temperatura exterior y previsión para las próximas horas

## Más adelante

- [ ] **Alarma StarLine:** estado (armada, alerta) mediante su API o con entradas del Dingtian
- [ ] Seguridad: llevar los PIR de ESP-NOW a MQTT para verlos en el panel y en Venus OS
- [ ] Calefacción: integrar el control y la temperatura
- [ ] Trampillas: control de los 6 motores
- [ ] Avisos: depósito de grises lleno, batería baja…
