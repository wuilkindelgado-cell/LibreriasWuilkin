#include <LibreriasWuilkin.h>

// PINES
#define DHT_PIN 2
#define DHT_TYPE DHT11
#define OLED_MOSI 9
#define OLED_CLK 10
#define OLED_DC 11
#define OLED_CS 12
#define OLED_RST 13
#define MOTOR_PIN1 3
#define MOTOR_PIN2 4
#define MOTOR_PIN3 5
#define MOTOR_PIN4 6
#define GAS_PIN A0
#define EMERGENCY_BTN 7
#define LED 8

// OBJETOS
DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP280 bmp;
Adafruit_SH1106 display(OLED_MOSI, OLED_CLK, OLED_DC, OLED_RST, OLED_CS);

// VARIABLES GLOBALES
float temp = 0, hum = 0, pres = 0;
int gas = 0;
bool motorOn = false, emergency = false, timerActive = false;
byte alerts = 0; // bit0:temp, bit1:hum, bit2:gas, bit3:pres
int step = 0;
unsigned long lastSensor = 0, lastDisplay = 0, lastTimer = 0, lastMotor = 0, timerStart = 0;

// CONSTANTES
const int STEPS = 2048;
const unsigned long SENSOR_INT = 5000, DISPLAY_INT = 1000, TIMER_INT = 60000, TIMER_DUR = 10000, MOTOR_INT = 3600000;
const byte stepSeq[8][4] PROGMEM = {{1,0,0,0},{1,1,0,0},{0,1,0,0},{0,1,1,0},{0,0,1,0},{0,0,1,1},{0,0,0,1},{1,0,0,1}};

void setup() {
  Serial.begin(9600);
  pinMode(MOTOR_PIN1, OUTPUT);
  pinMode(MOTOR_PIN2, OUTPUT);
  pinMode(MOTOR_PIN3, OUTPUT);
  pinMode(MOTOR_PIN4, OUTPUT);
  pinMode(EMERGENCY_BTN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  
  dht.begin();
  if (!bmp.begin(0x76)) Serial.println(F("BMP280 error"));
  
  display.begin(SH1106_SWITCHCAPVCC);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println(F("INCUBADORA"));
  display.println(F("Iniciando..."));
  display.display();
  delay(2000);
  
  lastMotor = millis();
  Serial.println(F("Sistema OK"));
}

void loop() {
  checkButton();
  
  if (millis() - lastSensor >= SENSOR_INT) {
    readSensors();
    lastSensor = millis();
  }
  
  if (millis() - lastDisplay >= DISPLAY_INT) {
    updateDisplay();
    lastDisplay = millis();
  }
  
  if (millis() - lastTimer >= TIMER_INT) {
    timerActive = true;
    timerStart = millis();
    lastTimer = millis();
  }
  
  if (millis() - lastMotor >= MOTOR_INT && !emergency) {
    rotate();
    lastMotor = millis();
  }
  
  controlLED();
  if (timerActive && millis() - timerStart >= TIMER_DUR) timerActive = false;
  
  delay(100);
}

void readSensors() {
  temp = dht.readTemperature();
  hum = dht.readHumidity();
  pres = bmp.readPressure() / 100.0;
  gas = analogRead(GAS_PIN);
  
  if (isnan(temp) || isnan(hum)) temp = hum = 0;
  if (isnan(pres)) pres = 0;
  
  // Chequear alertas
  alerts = 0;
  if (temp < 37.5 || temp > 38.5) alerts |= 1;
  if (hum < 45 || hum > 55) alerts |= 2;
  if (gas > 300) alerts |= 4;
  if (pres < 1000 || pres > 1020) alerts |= 8;
}

void rotate() {
  motorOn = true;
  for (int i = 0; i < STEPS; i++) {
    if (emergency) break;
    stepMotor();
    delay(2);
  }
  motorOn = false;
}

void stepMotor() {
  byte idx = step % 8;
  digitalWrite(MOTOR_PIN1, pgm_read_byte(&stepSeq[idx][0]));
  digitalWrite(MOTOR_PIN2, pgm_read_byte(&stepSeq[idx][1]));
  digitalWrite(MOTOR_PIN3, pgm_read_byte(&stepSeq[idx][2]));
  digitalWrite(MOTOR_PIN4, pgm_read_byte(&stepSeq[idx][3]));
  step++;
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  
  if (timerActive) {
    unsigned long t = MOTOR_INT - (millis() - lastMotor);
    unsigned long m = t / 60000;
    unsigned long s = (t % 60000) / 1000;
    
    display.setTextSize(2);
    display.setCursor(0, 10);
    display.println(F("Proxima"));
    display.println(F("rotacion:"));
    display.setTextSize(3);
    display.setCursor(20, 40);
    display.print(m);
    display.print(F(":"));
    if (s < 10) display.print(F("0"));
    display.print(s);
  } else {
    display.setCursor(0, 0);
    display.println(F("INCUBADORA"));
    display.drawLine(0, 10, 128, 10, WHITE);
    
    display.setCursor(0, 15);
    display.print(F("T:"));
    display.print(temp, 1);
    display.print(F("C H:"));
    display.print(hum, 0);
    display.println(F("%"));
    
    display.setCursor(0, 25);
    display.print(F("P:"));
    display.print(pres, 1);
    display.print(F(" G:"));
    display.println(gas);
    
    display.setCursor(0, 35);
    display.println(motorOn ? F("Rotando...") : F("Motor parado"));
    
    display.setCursor(0, 45);
    if (alerts) {
      display.setTextColor(BLACK, WHITE);
      display.println(F("ALERTAS"));
      display.setTextColor(WHITE);
    } else {
      display.println(F("Todo OK"));
    }
    
    if (emergency) {
      display.setCursor(0, 55);
      display.setTextColor(BLACK, WHITE);
      display.println(F("EMERGENCIA"));
    }
  }
  
  display.display();
}

void checkButton() {
  if (digitalRead(EMERGENCY_BTN) == LOW) {
    delay(50);
    if (digitalRead(EMERGENCY_BTN) == LOW) {
      emergency = !emergency;
      if (emergency) {
        motorOn = false;
        digitalWrite(MOTOR_PIN1, LOW);
        digitalWrite(MOTOR_PIN2, LOW);
        digitalWrite(MOTOR_PIN3, LOW);
        digitalWrite(MOTOR_PIN4, LOW);
      }
      while(digitalRead(EMERGENCY_BTN) == LOW);
    }
  }
}

void controlLED() {
  if (alerts) digitalWrite(LED, millis() % 1000 < 500);
  else if (emergency) digitalWrite(LED, HIGH);
  else digitalWrite(LED, LOW);
}