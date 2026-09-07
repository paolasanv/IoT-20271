#define pinPWM 26
#define pinADCPWM 13

#define pinDAC 25
#define pinADCDAC 12

//Definir variables para PWM
#define frequencyPWM     500  //Frecuencia en Hz
#define resolutionPWM    8     //Bits de resolución, hasta 8

//Declaración de variables
const int timedelay = 10000; //delay microseconds

const int maxDAC = 255;
const int maxPWM = 255;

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

  //Imprime los nombres
  Serial.println("DAC, PWM");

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
    float sen =  0.5 * sin(i * M_PI / 180.0) + 0.5;
    /*    
    Serial.print(", Min:"); Serial.print(0);   
    Serial.print(", Max:"); Serial.print(1);   
    Serial.print(",");
    Serial.print("seno:");
    Serial.print(seno);
    */

    //Convierte el 0-1 de sen a 0-255
    //float seno_escalado = seno * 255;

    int valorDAC = seno * maxDAC;
    int valorPWM = sen * maxPWM;

    //Salidas analógicas
    dacWrite(pinDAC, valorDAC);
    ledcWrite(pinPWM, valorPWM);

    int lecturaDAC = analogRead(pinADCDAC);
    int lecturaPWM = analogRead(pinADCPWM);

    //Formato y lectura
    Serial.print(lecturaDAC);
    Serial.print(",");
    Serial.println(lecturaPWM); 

    delayMicroseconds(timedelay);
  }
  
}
