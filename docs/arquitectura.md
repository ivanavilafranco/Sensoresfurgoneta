# Arquitectura

## Idea general

La **Raspberry Pi 4 con Venus OS** es el centro del sistema. Recoge los datos de los equipos Victron y de los sensores y los publica por MQTT. Los paneles **solo leen y muestran**: no hablan directamente con los equipos.

Ventajas:
- Se puede añadir otro panel u otro sensor sin tocar los demás.
- Venus OS, la GUI v2 y el portal VRM ven los mismos datos.
- Si un panel falla, la instalación sigue funcionando.

## Componentes

| Componente | Función | Conexión |
|---|---|---|
| Raspberry Pi 4 + Venus OS (≥ 3.66) | Centro del sistema: Victron, D-Bus, broker MQTT | Red local de la furgoneta |
| Equipos Victron | Batería, MPPT solar, temperaturas, depósitos | VE.Direct / USB / BLE → Venus OS |
| Dingtian DT-R016 | 16 relés + 16 entradas (luces, frigorífico, tomas, inversor) | MQTT. Se integra en Venus OS con [external-devices](https://github.com/drtinaz/external-devices) |
| Panel v1 (ESP8266 + OLED) | Muestra datos y estado de los relés | WiFi + MQTT |
| Panel v2 (ESP32 + TFT 2.8") | En desarrollo. Ver la [hoja de ruta](roadmap.md) | WiFi + MQTT + internet |
| Router Cudy con SIM | WiFi e internet 4G en la furgoneta | — |
| Alarma StarLine | Seguridad del vehículo | Pendiente de integrar |

## Brokers MQTT

En la Raspberry hay dos brokers:

| Puerto | Broker | Uso |
|---|---|---|
| 1883 | Broker interno de Venus OS | Topics `N/<portal>/...` (lectura) y `R/`, `W/` (peticiones) |
| 1884 | Mosquitto propio (`listener 1884`, ver el repositorio Dingtian) | Dingtian y external-devices |

El panel usa un solo broker, configurado en `broker_ip` y `broker_port`. Según el comentario del YAML:
- **En casa:** un puente en el PC, `192.168.1.x:1884`.
- **En la furgoneta:** la IP de la Raspberry, normalmente en el puerto 1883.

## Keepalive de Venus OS

Venus OS **solo publica** los topics `N/...` si alguien envía un keepalive cada cierto tiempo. El panel lo hace cada 30 s:

```
topic:   R/<portal_venus>/keepalive
payload: (vacío)
```

Si el panel deja de recibir datos durante más de 2 minutos, muestra `!` en la cabecera y `CADUCADO` en las páginas de datos.

La lista completa de topics está en [topics-mqtt.md](topics-mqtt.md).
