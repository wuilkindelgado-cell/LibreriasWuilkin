#ifndef LIBRERIAS_WUILKIN_H
#define LIBRERIAS_WUILKIN_H

#include <DHT.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH1106.h>

#define DHTPIN 2
#define DHTTYPE DHT11

class LibreriasWuilkin {
public:
    LibreriasWuilkin();
    void iniciar();
    void mostrarDatos();
private:
    DHT dht;
    Adafruit_BMP280 bmp;
    Adafruit_SH1106 display;
};

#endif
