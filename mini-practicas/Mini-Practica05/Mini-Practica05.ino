/**
 * Mini Práctica 05
 *
 * Sánchez Victoria Leslie Paola - 320170513
 * Villa Briseño Fabián - 310349941
 *
 * Genera una señal senoidal normalizada entre 0 y 1 y la utiliza
 * para controlar simultáneamente una salida DAC y una salida PWM.
 */

// Pin de salida PWM
#define pinPWM 26

// Pin ADC para medir la señal PWM
#define pinADCPWM 13

// Pin de salida DAC
#define pinDAC 25

// Pin ADC para medir la señal DAC
#define pinADCDAC 12

// Frecuencia de la señal PWM en Hz
#define frequencyPWM 500

// Resolución del PWM en bits
#define resolutionPWM 8

// Retardo entre muestras 
const int timedelay = 10000;

// Valor máximo utilizado para la conversión de la señal al DAC
const int maxDAC = 255;

// Valor máximo utilizado para la conversión de la señal al PWM
const int maxPWM = 255;

/**
 * Inicializa la comunicación serial, los pines y el PWM
 */
void setup() {
  // Inicializa comunicación serial
  Serial.begin(115200);

  // Declara pines de entrada y salida
  pinMode(pinPWM, OUTPUT);
  pinMode(pinDAC, OUTPUT);
  pinMode(pinADCPWM, INPUT);
  pinMode(pinADCDAC, INPUT);

  // Configura el PWM
  ledcAttach(pinPWM, frequencyPWM, resolutionPWM);

  // Imprime los nombres de las señales
  Serial.println("DAC, PWM");
}

/**
 * Genera una señal senoidal y la aplica al DAC y PWM.
 *
 * Recorre un ciclo completo de la función seno desde 0 hasta 360
 * grados. La señal se desplaza y escala mediante:
 *
 *     0.5 * sen(x) + 0.5
 *
 * de manera que su rango queda comprendido entre 0 y 1.
 *
 * Al final la señal se escala al rango 0-255 y se escribe
 * en las salidas DAC y PWM. 
 */
void loop() {
  for (int i = 0; i <= 360; i++) {
    /*
     * Función seno original:
     *
     *        1 |   _
     *          |  / \
     *      0 --|-/---\----
     *          |      \
     *     -1 --|       \_/
     *
     * Función desplazada y escalada:
     *
     *     0.5 * sen(x) + 0.5
     *
     *        1 |   _
     *          |  / \
     *      0.5 |-/---\----
     *          |      \
     *        0 |_______\_/
     */

    // Genera una señal senoidal normalizada entre 0 y 1.
    float seno = 0.5 * sin(i * M_PI / 180.0) + 0.5;
    /*    
    Serial.print(", Min:"); Serial.print(0);   
    Serial.print(", Max:"); Serial.print(1);   
    Serial.print(",");
    Serial.print("seno:");
    Serial.print(seno);
    */

    // Convierte el rango 0-1 al rango 0-255.
    int valorDAC = seno * maxDAC;
    int valorPWM = seno * maxPWM;

    // Escribe las señales en las salidas analógicas.
    dacWrite(pinDAC, valorDAC);
    ledcWrite(pinPWM, valorPWM);

    // Lee y muestra la señal DAC mediante el ADC.
    Serial.print(",");
    Serial.print("DAC:");
    Serial.println(analogRead(pinADCDAC));

    // Lee y muestra la señal PWM mediante el ADC.
    Serial.print(",");
    Serial.print("PWM:");
    Serial.println(analogRead(pinADCPWM));

    // Espera antes de generar la siguiente muestra.
    delayMicroseconds(timedelay);
  }
}