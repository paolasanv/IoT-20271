/*
  Sánchez Victoria Leslie Paola - 320170513
  Villa Briseño Fabián - 310349941
*/
/*
* Mini Práctica 03
* 
* Cada vez que se presione un botón de la placa, los LEDs se encenderán uno a uno en secuencia. 
* Si se superan las 5 pulsaciones, el ciclo se reiniciará automáticamente. 
* Al presionar el otro botón, todos los LEDs se apagarán y el ciclo se reiniciará. 
 */

// Definir pines de los LEDs
#define led1 14
#define led2 27
#define led3 26
#define led4 25
#define led5 33

// Definir los pines a utilizar
#define PinBotton_PullUp 4
#define PinBotton_PullDown 15

// Definir los LEDs en un arreglo
const int leds[5] = {led1, led2, led3, led4, led5};

/*
* Declarar las variables globales
*/
int count = 0;                    // Contador de pulsaciones
long timeCounter = 0;             // Variable auxiliar para "contar el tiempo"
const int timeThreshold = 250;    // Umbral para evitar doble pusación

// Variables para estado anterior
bool anteriorPullUp = HIGH;
bool anteriorPullDown = LOW;


/**
 * @brief Configura la comunicación serial y los pines utilizados.
 *
 * Configura los pines de los botones como entradas y los pines
 * correspondientes a los LEDs como salidas.
 *
 * Inicialmente, todos los LEDs se apagan y el contador de
 * pulsaciones comienza en cero.
 */
void setup() {

  // Inicializar la comunicación serial.
  Serial.begin(115200);

  // Configurar los pines de los botones como entradas.
  pinMode(PinBotton_PullUp, INPUT);
  pinMode(PinBotton_PullDown, INPUT);

  // Configurar los pines de los LEDs como salidas
  // e iniciar todos los LEDs apagados.
  for (int i = 0; i < 5 ; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
}


/**
 * @brief Detecta las pulsaciones de los botones y controla los LEDs.
 *
 * El botón conectado al pin Pull-Up permite encender los LEDs
 * de manera secuencial. Cada pulsación enciende el siguiente LED.
 *
 * Cuando los cinco LEDs están encendidos y se vuelve a presionar
 * el botón, el contador se reinicia y todos los LEDs se apagan.
 *
 * El botón conectado al pin Pull-Down permite apagar todos los LEDs
 * y reiniciar el contador.
 *
 * Se utiliza millis() junto con timeThreshold para evitar que una
 * misma pulsación sea detectada varias veces.
 */
void loop() {

  // Leer el estado actual de los dos botones.
  bool actualPullUp = digitalRead(PinBotton_PullUp);
  bool actualPullDown = digitalRead(PinBotton_PullDown);

  // Detectar una pulsación del botón Pull-Up
  if (anteriorPullUp == HIGH && actualPullUp == LOW && millis() > timeCounter + timeThreshold) {
    // Guardar el momento en que se detectó la pulsación
    timeCounter = millis();
    // Si todavía hay LEDs disponibles, encender el LED correspondiente a la posición actual del contador
    if (count < 5) {
      digitalWrite(leds[count], HIGH);
      count++;
    // Si ya se encendieron los cinco LEDs, reiniciar el contador y apagar todos los LEDs
    }else{ 
      count = 0;
      for (int i=0; i< 5; i++){
        digitalWrite(leds[i], LOW);
      }
    }

    // Imprimir el valor actual del contador.
    Serial.println(count); 
  }


  // Detectar una pulsación del botón Pull-Down
  if (anteriorPullDown == LOW && actualPullDown == HIGH && millis() > timeCounter + timeThreshold) {
    // Guardar el momento en que se detectó la pulsación
    timeCounter = millis();
    // Reiniciar el contador de LEDs
    count = 0;
    // Apagar todos los LEDs
    for (int i = 0; i < 5; i++){
      digitalWrite(leds[i], LOW);
    }
    // Imprimir el valor actual del contador.
    Serial.println(count);
  }

  // Actualizar los estados anteriores de los botones
  anteriorPullUp = actualPullUp;
  anteriorPullDown = actualPullDown;
}
