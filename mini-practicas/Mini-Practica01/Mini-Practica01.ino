/*
 * Mini Práctica 01
 *
 * La variable "espera" determina la mitad del tiempo de un periodo, es decir
 *                        T = 2*espera
 * Pues "espera" establece el tiempo de encendido y apagado
 *  _____       _____
 * |     |     |
 * |     |_____|
 * <--- T -----> (ms)
 * 
 * Como f = 1/T (Hz) entonces f = 1/(2*espera * 10^-3) 
 *
 * La frecuencia encontrada es f = 1/(2 * 12* 10^-3) = X Hz
 *
 */

#define led1 14 
const int espera = 12;  //Variable a modificar hasta encontrar el valor que hace imperceptible el parpadeo del led

void setup() {
  pinMode(led1, OUTPUT);
}

void loop() {
  digitalWrite(led1, HIGH);
  delay(espera); 

  digitalWrite(led1, LOW);
  delay(espera);
}
