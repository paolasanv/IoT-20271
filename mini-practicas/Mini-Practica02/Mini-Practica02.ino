/*
  Sánchez Victoria Leslie Paola - 320170513
  Villa Briseño Fabián - 310349941
*/
/*
 * Mini Práctica 02
 *
 * Encender y apagar los 5 LEDs de la placa de forma secuencial.
 *
 */

// Definición de los pines donde están conectados los LEDs
#define led1 14
#define led2 27
#define led3 26
#define led4 25
#define led5 33

// Arreglo que contiene los pines de los 5 LEDs.
const int leds[5] = {led1,led2,led3,led4,led5};

// Tiempo que permanece encendido cada LED, en milisegundos.
int espera = 45;


/**
 * @brief Configura los pines utilizados por los LEDs.
 *
 * Los cinco pines correspondientes a los LEDs se configuran
 * como salidas para poder controlar su estado.
 */
void setup(){
  for (int i = 0; i < 5 ; i++) {
    pinMode(leds[i], OUTPUT);
  }
}


/**
 * @brief Controla el encendido secuencial de los LEDs.
 *
 */
void loop(){

  // Primer recorrido: de LED 1 hacia LED 5.
  for (int i = 0; i < 5; i++) {
    // Encender el LED 
    digitalWrite(leds[i], HIGH); 

    // Esperar el tiempo definido 
    delay(espera);

    // Apagar el LED actual
    digitalWrite(leds[i], LOW);  
  }

  // Pausa 
  delay(200);

  // Segundo recorrido: de LED 5 hacia LED 1.
  for (int i = 4; i >= 0; i--) {
    // Encender el LED 
    digitalWrite(leds[i], HIGH); 

    // Esperar el tiempo definido 
    delay(espera);

    // Apagar el LED actual
    digitalWrite(leds[i], LOW); 
  }

  // Pausa 
  delay(200); 
}
