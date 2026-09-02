/*
  Sánchez Victoria Leslie Paola - 320170513
  Villa Briseño Fabián - 310349941
*/
/*
 * Mini Practica 04
 *
* Encender los 5 LEDs de la placa según la cantidad de luz detectada por la fotorresistencia.
*
 * El LDR obtiene una lectura entre 0 y 4096.
 * Mayor Luz -> Menor resistencia -> Menor lectura ADC
 * Menor Luz -> Mayor resistencia -> Mayor lectura ADC
 *
 * Requerimos 4096/6 para los siguientes casos:
 *
 * [0,682]       -> Resistencia baja, todos los LEDs apagados
 * (682,1365]    -> 1 LED encendido
 * (1365,2048]   -> 2 LEDs encendidos
 * (2048,2730]   -> 3 LEDs encendidos
 * (2730,3413]   -> 4 LEDs encendidos
 * (3413,4096]   -> Resistencia alta, todos los LEDs encendidos
 */

// Pin donde está conectado el LDR
#define PinADC 34 

// Pines donde están conectados los LEDs
#define led1 14
#define led2 27
#define led3 26
#define led4 25
#define led5 33

// Arreglo que contiene los pines de los LEDs
const int leds[5] = {led1,led2,led3,led4,led5};

/**
 * @brief Configura los pines utilizados por el LDR y los LEDs.
 *
 * El pin del LDR se configura como entrada para poder realizar
 * lecturas analógicas. Los cinco pines correspondientes a los
 * LEDs se configuran como salidas.
 */
void setup() {

  // Configurar el pin del LDR como entrada
  pinMode(PinADC, INPUT);  

  // Configurar los 5 pines de los LEDs como salidas
  for (int i = 0; i < 5 ; i++) {
    pinMode(leds[i], OUTPUT);
  }
}


/**
 * @brief Determina cuántos LEDs deben permanecer encendidos.
 *
 * Obtiene el promedio de 1000 lecturas del LDR y utiliza
 * diferentes rangos de valores para determinar la cantidad
 * de LEDs que deben encenderse.
 *
 * Mientras mayor sea la lectura del ADC, mayor será la
 * cantidad de LEDs encendidos.
 */
void loop() {

  // Obtener el promedio de 1000 lecturas del LDR.
  int prom = media(1000, PinADC);   
 
  // Determinar cuántos LEDs deben estar encendidos dependiendo del valor obtenido del LDR.
  if(prom > 3413){ 
    encenderLeds(5);
  }else if (prom > 2730){
    encenderLeds(4);
  }else if(prom > 2048){
    encenderLeds(3);
  }else if(prom > 1365){
    encenderLeds(2);
  }else if(prom > 682){
    encenderLeds(1);
  }else{ 
    encenderLeds(0);
  }
}


/**
 * @brief Enciende una cantidad determinada de LEDs.
 *
 * Los primeros LEDs del arreglo se encienden y los restantes
 * se apagan de acuerdo con el valor recibido.
 *
 * @param i Cantidad de LEDs que deben permanecer encendidos.
 */
void encenderLeds(int i){
  for(int j = 0; j < 5; j++){
    digitalWrite(leds[j], (j < i) ? HIGH : LOW);
  }
}


/**
 * @brief Calcula el promedio de varias lecturas analógicas.
 *
 * Realiza una cantidad determinada de lecturas del pin
 * analógico, suma los valores obtenidos y calcula su promedio.
 *
 * @param data_number Cantidad de lecturas que se realizarán.
 * @param pin Pin analógico donde está conectado el LDR.
 *
 * @return El promedio de las lecturas analógicas obtenidas.
 */
int media(int data_number, int pin) {
  int value = 0;
  for (int i = 0; i < data_number; i++) {
    value += analogRead(pin); 
  }
  value /= data_number; 
  return value; 
}
