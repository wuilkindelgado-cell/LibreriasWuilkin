#include "LibreriasWuilkin.h"

LibreriasWuilkin::LibreriasWuilkin()
: dht(DHTPIN, DHTTYPE), display(-1) {}

void LibreriasWuilkin::iniciar() {
    dht.begin();
    bmp.begin(0x76);
    display.begin(SH1106_SWITCHCAPVCC, 0x3C);
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
}

void LibreriasWuilkin::mostrarDatos() {
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    float p = bmp.readPressure() / 100.0F;

    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("Temp: "); display.print(t); display.println(" C");
    display.print("Humedad: "); display.print(h); display.println(" %");
    display.print("Presion: "); display.print(p); display.println(" hPa");
    display.display();
}
