/*
 * Mini Práctica 03
 * Entradas digitales
 *
 */

// Defino pines 
#define led1 14
#define led2 27
#define led3 26
#define led4 25
#define led5 33

// Definir los pines a utilizar
#define PinBotton_PullUp 4
#define PinBotton_PullDown 15

// Defino los leds de uso en un arreglo de tamaño 5
const int leds[5] = {led1, led2, led3, led4, led5};

// Declarar las variables globales
int count = 0;                    // Contador de pulsaciones
long timeCounter = 0;             // Variable auxiliar para "contar el tiempo"
const int timeThreshold = 250;    // Umbral para evitar doble pusación

// Variables para estado anterior
bool anteriorPullUp = HIGH;
bool anteriorPullDown = LOW;

void setup() {
  // Inicializar la comunicación serial
  Serial.begin(115200);

  // Configurar el pin como entrada
  pinMode(PinBotton_PullUp, INPUT);
  pinMode(PinBotton_PullDown, INPUT);

  // Defino mis pines como salida dentro de un ciclo for
  for (int i = 0; i < 5 ; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
}

void loop() {

  // Variables para estado actual
  bool actualPullUp = digitalRead(PinBotton_PullUp);
  bool actualPullDown = digitalRead(PinBotton_PullDown);

  // Condicion para encender un pin
  if (anteriorPullUp == HIGH && actualPullUp == LOW && millis() > timeCounter + timeThreshold) {
    
    timeCounter = millis();

    if (count < 5) {
      digitalWrite(leds[count], HIGH);
      count++;
    }else{ // Reiniciar contador si se supera el 5
      count = 0;
      for (int i=0; i< 5; i++){
        digitalWrite(leds[i], LOW);
      }
    }

    Serial.println(count); 
  }

  // Condicion para apagar todos los pin
  if (anteriorPullDown == LOW && actualPullDown == HIGH && millis() > timeCounter + timeThreshold) {
    
    timeCounter = millis();
    count = 0;

    for (int i = 0; i < 5; i++){
      digitalWrite(leds[i], LOW);
    }

    Serial.println(count);
  }

  // Actualizo las variables para mantener las condiciones
  anteriorPullUp = actualPullUp;
  anteriorPullDown = actualPullDown;
}
