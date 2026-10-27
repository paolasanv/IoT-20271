/*
- Sirve la interfaz (index.html, style.css, script.js) desde SPIFFS por HTTP (puerto 80).
- Mantiene un WebSocket (puerto 81) con el navegador:
    ESP32 -> navegador : lecturas de potenciómetro, LDR y DHT11 (JSON, cada 500 ms)
    navegador -> ESP32 : comandos de texto para los LEDs
- Controla 5 LEDs:
    1 LED con brillo variable por PWM
    1 LED con brillo variable por DAC (salida analógica)
    3 LEDs con interruptor de encendido/apagado
       
Protocolo de comandos (texto plano, navegador -> ESP32):
    pwm:<0-255>          brillo del LED PWM
    dac:<0-255>          brillo del LED DAC
    led:<0-2>:<0|1>      apaga o enciende uno de los 3 LEDs de interruptor

Conexiones (resistencia de 220 Ω en serie con cada LED):
    DHT11 (dato)  -> GPIO 32
    LDR (divisor) -> GPIO 34   (solo entrada, ADC1)
    Potenciómetro -> GPIO 35   (solo entrada, ADC1)
    LED PWM       -> GPIO 33
    LED DAC       -> GPIO 25
    LED 1, 2, 3   -> GPIO 14, 26, 27

Subir la carpeta "data" a SPIFFS.
*/

//----------------------
// Bibliotecas
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <SPIFFS.h>
#include <DHT.h>

//----------------------
// Credenciales Red
const char* ssid = "INFINITUM6BDC";
const char* password = "3tsQtFVf2h";

//----------------------
// Sensores
#define DHTPIN 32
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const int ldrPin = 34;           // Fotorresistencia (divisor de voltaje)
const int potPin = 35;           // Potenciómetro

float temp = 0;                  // Última temperatura válida (°C)
float hum = 0;                   // Última humedad válida (%)
bool dhtOk = false;              // true cuando ya hubo al menos una lectura válida del DHT
float potVolt = 0;               // Voltaje del potenciómetro (0 - 3.3 V)
float ldrVolt = 0;               // Voltaje de la fotorresistencia (0 - 3.3 V)

unsigned long timeDHT = 0;       // Marca de tiempo de la última lectura del DHT
unsigned long timeSend = 0;      // Marca de tiempo del último envío al navegador

//----------------------
// Actuadores
const int ledPWMPin = 33;             // LED con PWM (led5)
const int ledDACPin = 25;             // LED con DAC (led4, GPIO 25 = DAC1)
const int ledPins[3] = {14, 27, 26};  // LEDs con interruptor (led1, led2, led3)
const int pwmFreq = 1000;             // Frecuencia del PWM en Hz
const int pwmResolution = 8;          // Resolución del PWM: 8 bits (0-255)

int pwmValue = 0;                // Brillo actual del LED PWM
int dacValue = 0;                // Brillo actual del LED DAC
int ledState[3] = {0, 0, 0};     // Estado actual de los 3 LEDs de interruptor

//----------------------
// Objetos Servidor
WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

//----------------------
// Función para leer y enviar archivos desde SPIFFS
bool handleFileRead(String path) {
  if (path.endsWith("/")) path += "index.html";

  String contentType = "text/plain";
  if (path.endsWith(".html")) contentType = "text/html";
  else if (path.endsWith(".css"))  contentType = "text/css";
  else if (path.endsWith(".js"))   contentType = "application/javascript";

  if (SPIFFS.exists(path)) {
    File file = SPIFFS.open(path, "r");
    server.streamFile(file, contentType);
    file.close();
    return true;
  }
  return false;
}

//----------------------
// Lectura promediada del ADC
// El ADC del ESP32 es ruidoso; promediar 16 muestras estabiliza el valor mostrado.
float readVoltage(int pin) {
  long suma = 0;
  for (int i = 0; i < 16; i++) suma += analogRead(pin);
  return (suma / 16.0) * (3.3 / 4095.0);
}

//----------------------
// Envía al navegador el estado actual de los LEDs
// Se manda a todos los clientes para que varias pestañas/dispositivos se mantengan sincronizados.
void broadcastState() {
  char buf[80];
  snprintf(buf, sizeof(buf), "{\"pwm\":%d,\"dac\":%d,\"leds\":[%d,%d,%d]}",
           pwmValue, dacValue, ledState[0], ledState[1], ledState[2]);
  webSocket.broadcastTXT(buf);
}

//----------------------
// Interpreta un comando recibido por WebSocket
void handleCommand(String msg) {
  int sep = msg.indexOf(':');
  if (sep < 0) return;                       // Formato inválido
  String cmd = msg.substring(0, sep);        // Parte antes de ':'  (pwm, dac o led)
  String arg = msg.substring(sep + 1);       // Parte después de ':'

  if (cmd == "pwm") {
    pwmValue = constrain(arg.toInt(), 0, 255);
    ledcWrite(ledPWMPin, pwmValue);          // Ciclo de trabajo del PWM
  }
  else if (cmd == "dac") {
    dacValue = constrain(arg.toInt(), 0, 255);
    dacWrite(ledDACPin, dacValue);           // Voltaje analógico: valor/255 * 3.3 V
  }
  else if (cmd == "led") {
    int sep2 = arg.indexOf(':');
    if (sep2 < 0) return;
    int idx = arg.substring(0, sep2).toInt();    // Número de LED (0, 1 o 2)
    int val = arg.substring(sep2 + 1).toInt();   // 0 = apagado, 1 = encendido
    if (idx < 0 || idx > 2) return;
    ledState[idx] = (val != 0) ? 1 : 0;
    digitalWrite(ledPins[idx], ledState[idx]);
  }
  else {
    return;                                  // Comando desconocido: no se hace nada
  }

  broadcastState();
}

//----------------------
// Manejador WebSocket
void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if (type == WStype_CONNECTED) {
    Serial.printf("[%u] Dashboard conectado\n", num);
    // Al conectarse, el navegador recibe el estado actual para que sus controles coincidan
    char buf[80];
    snprintf(buf, sizeof(buf), "{\"pwm\":%d,\"dac\":%d,\"leds\":[%d,%d,%d]}",
             pwmValue, dacValue, ledState[0], ledState[1], ledState[2]);
    webSocket.sendTXT(num, buf);
  }
  else if (type == WStype_TEXT) {
    String msg = "";
    for (size_t i = 0; i < length; i++) msg += (char)payload[i];
    handleCommand(msg);
  }
}

//----------------------
// Conexión WiFi
void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando a: ");
  Serial.println(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Entradas analógicas
  pinMode(ldrPin, INPUT);
  pinMode(potPin, INPUT);

  // LED con PWM: se asocia el pin con frecuencia y resolución
  ledcAttach(ledPWMPin, pwmFreq, pwmResolution);
  ledcWrite(ledPWMPin, 0);

  // LED con DAC: empieza apagado
  dacWrite(ledDACPin, 0);

  // LEDs de interruptor: salidas digitales apagadas
  for (int i = 0; i < 3; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  setup_wifi();

  if (!SPIFFS.begin(true)) {
    Serial.println("Error al montar SPIFFS");
    return;
  }

  // Manejador automático de archivos en SPIFFS
  server.onNotFound([]() {
    if (!handleFileRead(server.uri())) {
      server.send(404, "text/plain", "Archivo no encontrado");
    }
  });

  // Iniciar servidores
  server.begin();
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
}

void loop() {
  server.handleClient();   // Atiende peticiones HTTP
  webSocket.loop();        // Mantiene el WebSocket activo y recibe comandos

  // Lectura del DHT11 cada 2 segundos
  if (millis() - timeDHT > 2000) {
    timeDHT = millis();
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (isnan(h) || isnan(t)) {
      Serial.println("Error leyendo el DHT11");
    } else {
      hum = h;
      temp = t;
      dhtOk = true;
    }
  }

  // Lectura de potenciómetro y LDR y envío al navegador cada 500 ms
  if (millis() - timeSend > 500) {
    timeSend = millis();
    potVolt = readVoltage(potPin);
    ldrVolt = readVoltage(ldrPin);

    // JSON de ejemplo: {"t":25.0,"h":60.0,"pot":1.65,"ldr":0.80}
    // Si el DHT aún no tiene una lectura válida se manda null y la interfaz muestra "--"
    char buf[96];
    if (dhtOk) {
      snprintf(buf, sizeof(buf), "{\"t\":%.1f,\"h\":%.1f,\"pot\":%.2f,\"ldr\":%.2f}",
               temp, hum, potVolt, ldrVolt);
    } else {
      snprintf(buf, sizeof(buf), "{\"t\":null,\"h\":null,\"pot\":%.2f,\"ldr\":%.2f}",
               potVolt, ldrVolt);
    }
    webSocket.broadcastTXT(buf);
  }
}
