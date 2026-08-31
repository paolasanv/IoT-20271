/*
* Mini Practica 04
* El LDR obtiene una lectura entre 0 y 4096.
* Mayor Luz -> Menor resistencia
* Menor Luz -> Mayor resistencia
*
* Requerimos 4096/6 para los siguientes casos:
*
* [0,682] -> Resistencia baja, todos los leds apagados
* (682,1365] -> 1 leds enciende 
* (1365,2048] -> 2 leds encienden 
* (2048,2730] -> 3 leds encienden 
* (2730,3413] -> 4 leds encienden 
* (3413,4096] -> Resistencia alta, todos los leds encendidos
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
  if(prom > 3413){ //Todos los leds apagados
    // encender 5 leds 
    encenderLeds(5);
  }else if (prom > 2730){
    // encender 4 leds
    encenderLeds(4);
  }else if(prom > 2048){
    // encender 3 led
    encenderLeds(3);
  }else if(prom > 1365){
    //encender 2 leds
    encenderLeds(2);
  }else if(prom > 682){
    //encender 1 led
    encenderLeds(1);
  }else{ // apagar todos los leds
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
