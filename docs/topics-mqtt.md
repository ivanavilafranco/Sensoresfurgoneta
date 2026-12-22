# Topics MQTT

Topics que usa el panel v1 ([panel-oled-esp8266.yaml](../esphome/panel-oled-esp8266.yaml)).
`<portal>` es el ID del portal VRM (sustitución `portal_venus`).

## Venus OS (lectura)

Los mensajes llegan en JSON con la forma `{"value": 12.85}`.

| Dato | Topic | Unidad | Página |
|---|---|---|---|
| Tensión batería | `N/<portal>/system/0/Dc/Battery/Voltage` | V | Energía |
| Estado de carga | `N/<portal>/battery/289/Soc` | % | Energía |
| Potencia solar | `N/<portal>/solarcharger/288/Yield/Power` | W | Energía |
| Consumo DC | `N/<portal>/system/0/Dc/System/Power` | W | Consumo |
| Corriente batería | `N/<portal>/system/0/Dc/Battery/Current` | A | Consumo |
| Temperatura ambiente | `N/<portal>/temperature/102/Temperature` | °C | Ambiente |
| Humedad ambiente | `N/<portal>/temperature/102/Humidity` | % | Ambiente |
| Temperatura asiento doble | `N/<portal>/temperature/101/Temperature` | °C | Ambiente |
| Depósito aguas limpias | `N/<portal>/tank/23/Level` | % | Agua |
| Depósito aguas grises | `N/<portal>/tank/22/Level` | % | Agua |

> Los números (289, 288, 102, 101, 23, 22) son las *device instance* de cada equipo en Venus OS. Si se añade o cambia un equipo, pueden cambiar. Se consultan con `mosquitto_sub -v -t 'N/#'`.

## Venus OS (escritura)

| Acción | Topic | Payload | Frecuencia |
|---|---|---|---|
| Keepalive | `R/<portal>/keepalive` | vacío | cada 30 s |

## Dingtian DT-R016 (estado de los relés)

Los mensajes llegan como texto `ON` u `OFF`. `<dingtian>` es la sustitución `dingtian` (`relay66743`).

| Relé | Uso | Topic | Página |
|---|---|---|---|
| r1 | Luz salón | `/<dingtian>/out/r1` | Luces |
| r2 | Luz salón cama | `/<dingtian>/out/r2` | Luces |
| r3 | Luz exterior lateral | `/<dingtian>/out/r3` | Luces |
| r4 | Luz exterior atrás | `/<dingtian>/out/r4` | Luces |
| r6 | Frigorífico | `/<dingtian>/out/r6` | Energía relé |
| r10 | Tomas USB | `/<dingtian>/out/r10` | Energía relé |
| r11 | Tomas 12V | `/<dingtian>/out/r11` | Energía relé |
| r16 | Inversor | `/<dingtian>/out/r16` | Energía relé |

> ⚠️ **Por confirmar:** el repositorio [Dingtian](https://github.com/ivanavilafranco/Dingtian-16relay-Venus-OS-Raspberry-Pi-) documenta los topics como `/dingtian/relay66743/out/rN`, con el prefijo `/dingtian/`, pero el panel se suscribe a `/relay66743/out/rN`. Hay que comprobar cuál publica de verdad el módulo:
> ```bash
> mosquitto_sub -h <ip-raspberry> -p 1884 -v -t '#' | grep out/r
> ```
