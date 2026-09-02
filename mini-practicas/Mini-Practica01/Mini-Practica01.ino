/*
  Sánchez Victoria Leslie Paola - 320170513
  Villa Briseño Fabián - 310349941
*/

/*
 * Mini Práctica 01
 *
 * Encontrar la frecuencia en donde el ojo del ser humano deja de percibir el parpadeo de un diodo LED en dos casos: en movimiento y fijo.
 *
 *
 * SOLUCIÓN:
 * La variable "espera" determina el tiempo que el LED permanece encendido y también el tiempo que permanece apagado.
 *
 * Por lo tanto, el periodo completo (T) está dado por:
 *
 *                    T = 2 * espera
 *
 * La señal generada por el LED es aproximadamente:
 *
 *       _______       _______
 *      |       |     |       |
 *      |       |_____|       |_____
 *
 *      <----- T ---->
 *
 * La frecuencia se calcula mediante:
 *
 *                    f = 1 / T
 *
 * Como "espera" está expresada en milisegundos, primero debemos
 * convertirla a segundos:
 *
 *                    T = 2 * espera * 10^-3
 *
 * Por lo tanto:
 *
 *                    f = 1 / (2 * espera * 10^-3)
 *
 * Para este ejercicio se encontraron los siguientes valores:
 *
 *   - Frecuencia fija:    f = 62.5 Hz (espera = 8 ms)
 *   - Frecuencia en movimiento: f = 500 Hz (espera = 1 ms)
 *
 */

// Pin del LED
#define led1 14
//Variable a modificar hasta encontrar el valor que hace imperceptible el parpadeo del led
const int espera = 1;

/**
 * @brief Inicializa el pin del LED como salida.
 */
void setup() {
  pinMode(led1, OUTPUT);
}

/**
 * @brief Genera una señal periódica mediante el LED.
 *
 * El LED se enciende y apaga.
 */
void loop() {
  digitalWrite(led1, HIGH);
  delay(espera);

  digitalWrite(led1, LOW);
  delay(espera);
}
