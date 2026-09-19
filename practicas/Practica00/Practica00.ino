/*
Práctica 00: Bluetooth

Establecer un sistema de comunicación Bluetooth entre un módulo ESP32 y un smartphone. 
Este sistema deberá permitir el control de LEDs y la transmisión de datos de temperatura 
y humedad desde el ESP32 hacia el smartphone.
*/

// ----------------------------------------------------
// SENSOR DHT11
// ----------------------------------------------------
#include "DHT.h"
#define DHTTYPE DHT11
#define DHTPIN 32
DHT dht(DHTPIN, DHTTYPE);

// ----------------------------------------------------
// LEDS Y BOTONES
// ----------------------------------------------------
int leds[5] = {14, 27, 26, 25, 33};
#define Boton_Temperatura 4
#define Boton_Humedad 15
bool estadoLED[5] = {false,false,false,false,false};

// ----------------------------------------------------
// BLUETOOTH
// ----------------------------------------------------
#include "BluetoothSerial.h"
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled!
#endif
BluetoothSerial BT;

// ----------------------------------------------------
// VARIABLES PARA BOTONES
// ----------------------------------------------------
long ultimoTiempoTemperatura = 0;
long ultimoTiempoHumedad = 0;
const long timeThreshold = 250;

void setup() {
  Serial.begin(115200);
  pinMode(Boton_Temperatura, INPUT_PULLUP);
  pinMode(Boton_Humedad, INPUT_PULLDOWN);
  for (int i = 0; i < 5; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
  BT.begin("ESP32_Practica00");
  Serial.println("Bluetooth listo");
  dht.begin();
}

void loop(){
	controlBluetooth();
	controlDHT();
}

void controlBluetooth() {
  while (BT.available()) {
    char dato = BT.read();

    // Ignorar Enter, salto de línea y espacios
    if (dato == '\r' || dato == '\n' || dato == ' ') {
      continue;
    }
  
    if (dato == '0') {
      for (int i = 0; i < 5; i++) {
        estadoLED[i] = false;
        digitalWrite(leds[i], LOW);
      }
      BT.println("Todos los LEDs apagados");

    }else if (dato >= '1' && dato <= '5') {
      int numero = dato - '0';
      
      BT.print("Numero recibido: ");
      BT.println(numero);

      for (int i = 0; i < numero; i++) {
        estadoLED[i] = !estadoLED[i];
        digitalWrite(leds[i], estadoLED[i] ? HIGH : LOW);
      }
    }else {
      BT.println("Error: solo se permiten los caracteres [0-5]");
    }
  }
}

void controlDHT() {
  long ahora = millis();

  if (digitalRead(Boton_Temperatura) == LOW && ahora - ultimoTiempoTemperatura >= timeThreshold){
    ultimoTiempoTemperatura = ahora;
    float temperatura = dht.readTemperature();
    if (isnan(temperatura)) {
      BT.println("Error al leer el sensor DHT11");
    }else{
      BT.print("Temperatura: ");
      BT.print(temperatura);
      BT.println(" °C");
    }
  }

  if (digitalRead(Boton_Humedad) == HIGH && ahora - ultimoTiempoHumedad >= timeThreshold) {
    ultimoTiempoHumedad = ahora;
    float humedad = dht.readHumidity();
    if (isnan(humedad)){
      BT.println("Error al leer el sensor DHT11");
    }else {
      BT.print("Humedad: ");
      BT.print(humedad);
      BT.println(" %");
    }
  }
}
