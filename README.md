# LibreriasWuilkin

Librería de Arduino que junta en una sola clase tres componentes que suelo usar juntos: sensor de temperatura y humedad **DHT11**, sensor de presión **BMP280** y pantalla **OLED SH1106**. Con dos llamadas ya tienes los sensores leyendo y los datos en pantalla.

## Uso

```cpp
#include <LibreriasWuilkin.h>

LibreriasWuilkin placa;

void setup() {
  placa.iniciar();        // arranca DHT11, BMP280 y la OLED
}

void loop() {
  placa.mostrarDatos();   // lee los sensores y los muestra en la OLED
  delay(2000);
}
```

Conexiones que espera la librería:

| Componente | Conexión |
|---|---|
| DHT11 | pin digital 2 |
| BMP280 | I2C, dirección `0x76` |
| OLED SH1106 | I2C, dirección `0x3C` |

## Instalar

1. Descarga el repo como ZIP.
2. Copia la carpeta `LibreriasWuilkin/` dentro de `Documentos/Arduino/libraries/`.
3. Instala también: `DHT sensor library`, `Adafruit BMP280`, `Adafruit GFX` y `Adafruit_SH1106`.

## Ejemplo: incubadora

`examples/Demo_Incubadora` controla una incubadora de huevos: mide temperatura, humedad, presión y gas (sensor MQ en A0), gira los huevos cada hora con un motor paso a paso 28BYJ-48, tiene botón de emergencia (pin 7) y LED de alarma (pin 8). Avisa si la temperatura sale de 37,5–38,5 °C, la humedad de 45–55 %, el gas pasa de 300 o la presión sale de 1000–1020 hPa.

Este ejemplo maneja los sensores directamente y usa la OLED por SPI (pines 9 a 13), no a través de la clase de la librería.

## Estructura

```
LibreriasWuilkin/
├── src/LibreriasWuilkin.h / .cpp   La clase
├── examples/Demo_Incubadora/       Ejemplo completo
└── library.properties              Datos para el Arduino IDE
```

**Tecnologías:** C++, Arduino, I2C, SPI.
