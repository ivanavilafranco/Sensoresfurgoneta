#pragma once

#include <Arduino.h>
#include <TinyGPSPlus.h>
#include "esphome/core/log.h"
#include <fcntl.h>
#include <cerrno>
#include <unistd.h>
#include <lwip/netdb.h>
#include <lwip/sockets.h>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string_view>

namespace camper_ruhavik {

constexpr int sin_dato = INT32_MIN;
constexpr uint32_t vigencia_gps_ms = 5000;

struct Posicion {
  double latitud{NAN};
  double longitud{NAN};
  int velocidad{sin_dato};
  int altitud{sin_dato};
  int satelites{sin_dato};

  bool valida() const {
    return std::fabs(latitud) <= 90 && std::fabs(longitud) <= 180;
  }
};

constexpr Posicion posicion_demo{37.3891, -5.9845, 42, 25, 8};

inline Posicion leer_posicion(TinyGPSPlus &gps) {
  if (!gps.location.isValid() || gps.location.age() > vigencia_gps_ms) return {};

  Posicion posicion;
  posicion.latitud = gps.location.lat();
  posicion.longitud = gps.location.lng();
  if (gps.speed.isValid() && gps.speed.age() <= vigencia_gps_ms) {
    posicion.velocidad = static_cast<int>(gps.speed.kmph());
  }
  if (gps.altitude.isValid() && gps.altitude.age() <= vigencia_gps_ms) {
    posicion.altitud = static_cast<int>(gps.altitude.meters());
  }
  if (gps.satellites.isValid() && gps.satellites.age() <= vigencia_gps_ms) {
    posicion.satelites = static_cast<int>(gps.satellites.value());
  }
  return posicion;
}

constexpr size_t capacidad_login = 80;

struct Destino {
  const char *servidor;
  int puerto;
  const char *identificador;

  constexpr bool valido() const {
    const std::string_view host{servidor};
    const std::string_view id{identificador};
    return !host.empty() && host.find_first_of(" \t\r\n/") == std::string_view::npos &&
           puerto > 0 && puerto <= 65535 &&
           !id.empty() && id.size() + sizeof("#L#;NA\r\n") <= capacidad_login &&
           id.find_first_of(" \t;\r\n") == std::string_view::npos;
  }
};

enum class Estado {
  pendiente, enviando, confirmado, conexion, login, login_rechazado, datos, datos_rechazados, tarea
};
enum class Acuse { ausente, aceptado, rechazado };

static std::atomic<Estado> estado{Estado::pendiente};

struct Envio {
  Destino destino;
  char paquete[128];
};

static Envio pendiente{};

inline void coordenada(char *salida, size_t capacidad, double valor, bool latitud) {
  // Redondear antes de separar grados y minutos evita producir 60.0000 minutos.
  const long unidades = std::lround(std::fabs(valor) * 600000.0);
  const long grados = unidades / 600000;
  const long minutos = unidades % 600000;
  const char hemisferio = latitud ? (valor < 0 ? 'S' : 'N') : (valor < 0 ? 'W' : 'E');
  std::snprintf(salida, capacidad, "%0*ld%02ld.%04ld;%c",
                latitud ? 2 : 3, grados, minutos / 10000, minutos % 10000, hemisferio);
}

struct Conexion {
  int fd{-1};
  ~Conexion() { if (fd >= 0) close(fd); }
};

inline bool conectar(Conexion &conexion, const Envio &envio) {
  char puerto[6];
  std::snprintf(puerto, sizeof(puerto), "%u", static_cast<unsigned>(envio.destino.puerto));
  addrinfo opciones{};
  opciones.ai_family = AF_INET;
  opciones.ai_socktype = SOCK_STREAM;
  addrinfo *direccion = nullptr;
  if (getaddrinfo(envio.destino.servidor, puerto, &opciones, &direccion) != 0) return false;
  conexion.fd = socket(direccion->ai_family, direccion->ai_socktype, direccion->ai_protocol);
  const int fd = conexion.fd;
  const bool preparado = fd >= 0 && fcntl(fd, F_SETFL, O_NONBLOCK) == 0;
  const int resultado = preparado ? connect(fd, direccion->ai_addr, direccion->ai_addrlen) : -1;
  const bool esperando = preparado && resultado < 0 && errno == EINPROGRESS;
  freeaddrinfo(direccion);
  if (esperando) {
    fd_set salida;
    FD_ZERO(&salida);
    FD_SET(fd, &salida);
    timeval plazo{4, 0};
    int error = 0;
    socklen_t longitud = sizeof(error);
    if (select(fd + 1, nullptr, &salida, nullptr, &plazo) != 1 ||
        getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &longitud) != 0 || error != 0) return false;
  } else if (resultado != 0) {
    return false;
  }
  timeval plazo{4, 0};
  return fcntl(fd, F_SETFL, 0) == 0 &&
         setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &plazo, sizeof(plazo)) == 0 &&
         setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &plazo, sizeof(plazo)) == 0;
}

inline Acuse confirma(int fd, const char *esperado) {
  char respuesta[32];
  size_t usados = 0;
  const auto inicio = millis();
  while (usados < sizeof(respuesta) - 1 && millis() - inicio < 4000) {
    char byte;
    if (recv(fd, &byte, 1, 0) != 1) return Acuse::ausente;
    if (byte == '\n') {
      respuesta[usados] = '\0';
      if (std::strcmp(respuesta, esperado) == 0) return Acuse::aceptado;
      ESP_LOGW("ruhavik", "Respuesta del servidor: %s (se esperaba %s)", respuesta, esperado);
      return Acuse::rechazado;
    }
    if (byte != '\r') respuesta[usados++] = byte;
  }
  return Acuse::ausente;
}

inline bool escribe(int fd, const char *datos) {
  size_t restantes = std::strlen(datos);
  while (restantes > 0) {
    const auto enviados = send(fd, datos, restantes, 0);
    if (enviados <= 0) return false;
    datos += enviados;
    restantes -= enviados;
  }
  return true;
}

inline Estado transmite(const Envio &envio) {
  Conexion conexion;
  if (!conectar(conexion, envio)) return Estado::conexion;

  char login[capacidad_login];
  const int longitud = std::snprintf(login, sizeof(login), "#L#%s;NA\r\n", envio.destino.identificador);
  if (longitud < 0 || static_cast<size_t>(longitud) >= sizeof(login)) return Estado::login;
  if (!escribe(conexion.fd, login)) return Estado::login;
  const Acuse login_recibido = confirma(conexion.fd, "#AL#1");
  if (login_recibido != Acuse::aceptado) {
    return login_recibido == Acuse::rechazado ? Estado::login_rechazado : Estado::login;
  }
  if (!escribe(conexion.fd, envio.paquete)) return Estado::datos;
  const Acuse datos_recibidos = confirma(conexion.fd, "#ASD#1");
  if (datos_recibidos == Acuse::aceptado) return Estado::confirmado;
  return datos_recibidos == Acuse::rechazado ? Estado::datos_rechazados : Estado::datos;
}

inline void tarea_envio(void *) {
  estado.store(transmite(pendiente));
  vTaskDelete(nullptr);
}

inline void enviar(const Destino &destino, const Posicion &posicion) {
  if (estado.load() == Estado::enviando) return;

  char lat[20], lon[20];
  coordenada(lat, sizeof(lat), posicion.latitud, true);
  coordenada(lon, sizeof(lon), posicion.longitud, false);
  char vel[16], alt[16], sats[16];
  const auto campo = [](char *buf, int valor) {
    if (valor == sin_dato) std::strcpy(buf, "NA");
    else std::snprintf(buf, 16, "%d", valor);
  };
  campo(vel, posicion.velocidad);
  campo(alt, posicion.altitud);
  campo(sats, posicion.satelites);
  pendiente.destino = destino;
  // NA;NA hace que el servidor asigne su hora de recepción.
  std::snprintf(pendiente.paquete, sizeof(pendiente.paquete),
                "#SD#NA;NA;%s;%s;%s;NA;%s;%s\r\n", lat, lon, vel, alt, sats);
  estado.store(Estado::enviando);
  if (xTaskCreate(tarea_envio, "ruhavik", 6144, nullptr, 1, nullptr) != pdPASS) {
    estado.store(Estado::tarea);
  }
}

inline const char *mensaje() {
  switch (estado.load()) {
    case Estado::pendiente: return "Pendiente";
    case Estado::enviando: return "Enviando...";
    case Estado::confirmado: return "Ultimo envio OK";
    case Estado::conexion: return "Fallo de conexion";
    case Estado::login: return "Sin acuse login";
    case Estado::login_rechazado: return "Acceso rechazado";
    case Estado::datos: return "Sin acuse datos";
    case Estado::datos_rechazados: return "Datos rechazados";
    case Estado::tarea: return "Error interno";
  }
  return "Pendiente";
}

}  // namespace camper_ruhavik
