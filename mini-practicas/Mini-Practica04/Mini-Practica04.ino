/*
 * Mini Practica 04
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

#define PinADC 34 
#define led1 14
#define led2 27
#define led3 26
#define led4 25
#define led5 33

const int leds[5] = {led1,led2,led3,led4,led5};

void setup() {
  pinMode(PinADC, INPUT);   //Declaro al pin como entrada
  for (int i = 0; i < 5 ; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void loop() {
  int prom = media(1000, PinADC);   //Asigno a una variable el resultado de la función media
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

void encenderLeds(int i){
  for(int j = 0; j < 5; j++){
    digitalWrite(leds[j], (j < i) ? HIGH : LOW);
  }
}

int media(int data_number, int pin) {
  int value = 0;
  for (int i = 0; i < data_number; i++) {
    value += analogRead(pin); 
  }
  value /= data_number; 
  return value; 
}
