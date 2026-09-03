#define pinPWM 26
#define pinADCPWM 13

#define pinDAC 25
#define pinADCDAC 12

//Definir variables para PWM
#define frequencyPWM     500  //Frecuencia en Hz
#define resolutionPWM    8     //Bits de resolución, hasta 8

//Declaración de variables
const int timedelay = 10000; //delay microseconds
int pwm_min = 50;

void setup() {
  //Incializo comunicación serial
  Serial.begin(115200);

  //Declaro pines de entrada y salida
  pinMode(pinPWM, OUTPUT);
  pinMode(pinDAC, OUTPUT);
  pinMode(pinADCPWM, INPUT);
  pinMode(pinADCDAC, INPUT);

  //Configuración del PWM
  ledcAttach(pinPWM, frequencyPWM, resolutionPWM);
}

void loop() {
  for (int i = 0; i <= 360; i++) {
    /*
    * Funcion sen(x):
    *  1 |  _ 
    *    | / \
    * ---|/---\-----/- 0
    *    |     \   /
    *    |      \_/
    * Función 0.5*sen(x) + 0.5
    *  1 |  _ 
    *    | / \
    * 0.5|/   \     / 
    *    |     \   /
    *    |______\_/________ 0
    *    |
    */
    
    // A * sen(x) + B
    float seno =  0.5 * sin(i * M_PI / 180.0) + 0.5; 
    /*    
    Serial.print(", Min:"); Serial.print(0);   
    Serial.print(", Max:"); Serial.print(1);   
    Serial.print(",");
    Serial.print("seno:");
    Serial.print(seno);
    */

    float seno_escalado = seno * 255;

    dacWrite(pinDAC, seno_escalado);
    ledcWrite(pinPWM, seno_escalado);

    Serial.print(",");
    Serial.print("DAC:");
    Serial.println(analogRead(pinADCDAC));

    Serial.print(",");
    Serial.print("PWM:");
    Serial.println(analogRead(pinADCPWM));   
    delayMicroseconds(timedelay);
  }
  
}
