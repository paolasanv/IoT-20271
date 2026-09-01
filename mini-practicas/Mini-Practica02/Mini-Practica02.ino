/*
* Mini Práctica 02
*
* Encender y apagar los 5 leds de la placa en forma secuencial en ambas direcciones.
*/

#define led1 14
#define led2 27
#define led3 26
#define led4 25
#define led5 33
const int leds[5] = {led1,led2,led3,led4,led5};
int espera = 45;

void setup(){
  for (int i = 0; i < 5 ; i++) {
    pinMode(leds[i], OUTPUT);
  }
}

void loop(){
   for (int i = 0; i < 5; i++) {
    digitalWrite(leds[i], HIGH); //Mantener encendido
    delay(espera);
    digitalWrite(leds[i], LOW);  //Apagar
  }
  delay(200);
  for (int i = 4; i >= 0; i--) {
    digitalWrite(leds[i], HIGH); //Mantener apagado 
    delay(espera);
    digitalWrite(leds[i], LOW); //Encender
  }
  delay(200); 
}
