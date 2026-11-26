// Biblioteca para el Bot
#include "CTBot.h"

// Bibliotecas para el Modelo ML
#include "plant_model.h"      // Modelo exportado
#include <tflm_esp32.h>
#include <eloquent_tinyml.h>
#include "DHT.h"

// ---------------- Pines ----------------
#define pinLDR 34             // Fotorresistencia 
#define DHTPIN 32             // Sensor DHT
#define DHTTYPE DHT11

const int NUM_LEDS = 5;
const int pinesLED[NUM_LEDS] = {14, 27, 26, 25, 33};
bool estadoLED[NUM_LEDS]     = {false, false, false, false, false};

// ---------------- Modelo ML ----------------
#define NUM_OPS 5             // Tipos de capas distintas en el modelo
#define ARENA_SIZE 4096       // Tensor Arena
Eloquent::TF::Sequential<NUM_OPS, ARENA_SIZE> tf;

// ---------------- Objetos ----------------
DHT dht(DHTPIN, DHTTYPE);
CTBot myBot;

// ---------------- Variables de la alarma ----------------
bool alarmaActiva = false;     // true = alarma encendida
int umbralLuz = 2500;          // Umbral de la fotorresistencia (ADC 0-4095)
int lecturaLDR = 0;            // Última lectura de la fotorresistencia
int64_t idAlarma = 0;          // Chat al que se notifica 

// ---------------- Control de tiempo (no bloqueante) ----------------
unsigned long tUltimaLecturaSensor = 0;
const unsigned long INTERVALO_SENSOR = 200;         // Lee el ADC cada 200 ms
unsigned long tUltimaConsultaBot = 0;
const unsigned long INTERVALO_CONSULTA_BOT = 1000;  // Consulta Telegram cada 1 s
unsigned long tUltimaAlertaEnviada = 0;
const unsigned long INTERVALO_ALERTA = 10000;       // Máximo una alerta cada 10 s

// ---------------- Credenciales ----------------
const char* ssid = "INFINITUM6BDC"; // A modificar
const char* password = "3tsQtFVf2h";	   // A modificar
const char* token = "9173645881:AAFers-5RwDHfgmo8DIDz02Wj_Nn65nHTPQ";   // Token entregado por BotFather

// ==============
// SETUP
// ==============
void setup() {
  Serial.begin(115200);
  setup_bot();
  setup_ML();
}

void setup_bot() {
  Serial.println("Comenzando el Bot...");

  pinMode(pinLDR, INPUT);
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(pinesLED[i], OUTPUT);
    digitalWrite(pinesLED[i], LOW);
  }

  myBot.wifiConnect(ssid, password);
  myBot.setTelegramToken(token);
  delay(2000);

  // Confirmar el estado de la conexión
  if (myBot.testConnection())
    Serial.println("Conectado con el Bot");
  else
    Serial.println("Error en la conexión");
}

void setup_ML() {
  dht.begin();
  tf.setNumInputs(2);    // Temperatura y humedad
  tf.setNumOutputs(3);   // Óptimo, Advertencia, Peligro
  tf.resolver.AddFullyConnected();
  tf.resolver.AddSoftmax();
  tf.resolver.AddRelu();
  while (!tf.begin(plant_model).isOk()) {
    Serial.println("Fallo en inicialización de Tensores:");
    Serial.println(tf.exception.toString());
    delay(1000);
  }
  Serial.println("Inferencia lista: Modelo cargado correctamente.");
}

// ===================
// LOOP
// ===================
void loop() {
  unsigned long tiempoActual = millis();

  // ---------- LECTURA PERIÓDICA DE LA FOTORRESISTENCIA ----------
  if (tiempoActual - tUltimaLecturaSensor >= INTERVALO_SENSOR) {
    tUltimaLecturaSensor = tiempoActual;
    lecturaLDR = analogRead(pinLDR);
  }

  // ---------- GESTIÓN DE MENSAJES DE TELEGRAM ----------
  if (tiempoActual - tUltimaConsultaBot >= INTERVALO_CONSULTA_BOT) {
    tUltimaConsultaBot = tiempoActual;

    TBMessage msg;
    if (myBot.getNewMessage(msg) == CTBotMessageText) {
      String texto = msg.text;
      texto.trim();
      String textoMin = texto;
      textoMin.toLowerCase();
      int64_t chatId = msg.sender.id;

      if (textoMin == "/start") {
        bienvenida(msg);
      } else if (textoMin == "/estado") {
        estado(chatId);
      } else if (textoMin == "/datos") {
        temperatura_humedad(chatId);
      } else if (textoMin.startsWith("/umbral")) {
        // Uso: "/umbral" (para consulta) o "/umbral N" (N es el nuevo umbral)
        configurar_umbral(chatId, texto.substring(7));
      } else if (textoMin == "/alarma") {
        activar_alarma(chatId);
      } else if (textoMin == "/alto") {
        desactivar_alarma(chatId);
      } else if (textoMin == "/on" || texto == "6") {
        encendido_global(chatId);
      } else if (textoMin == "/off" || texto == "0") {
        apagado_global(chatId);
      } else if (esEntero(texto) && texto.toInt() >= 1 && texto.toInt() <= NUM_LEDS) {
        alternarLED(chatId, texto.toInt());  
      } else {
        dar_mensaje(chatId, "Comando no reconocido, intenta de nuevo.\nUsa /start para ver las opciones disponibles.");
      }
    }
  }

  // ---------- CONDICIÓN DE DISPARO POR UMBRAL ----------
  // Alarma activa + umbral superado + ya pasó el tiempo mínimo entre alertas
  if (alarmaActiva && (lecturaLDR > umbralLuz) && (idAlarma != 0)) {
    if (tiempoActual - tUltimaAlertaEnviada >= INTERVALO_ALERTA) {
      tUltimaAlertaEnviada = tiempoActual;
      dar_mensaje(idAlarma, "¡¡ALERTA!! El nivel de luz aumentó a: " + String(lecturaLDR) + " (el umbral es: " + String(umbralLuz) + ")");
    }
  }
}

// =============
// Funciones
// =============

// Envía el mensaje por Telegram y lo imprime en el monitor serial
void dar_mensaje(int64_t chatId, const String &texto) {
  myBot.sendMessage(chatId, texto);
  Serial.println(texto);
}

// Verifica que la cadena sea un entero 
bool esEntero(const String &s) {
  if (s.length() == 0) return false;
  for (unsigned int i = 0; i < s.length(); i++) {
    if (!isDigit(s[i])) return false;
  }
  return true;
}

// =================
// 1. BIENVENIDA
// =================
void bienvenida(const TBMessage &msg) {
  Serial.print("Nueva interacción de: ");
  Serial.println(msg.sender.username);

  String mensaje = "¡Hola, " + msg.sender.firstName + "!"
    + "\nSoy un sistema diseñado para revisar el estado de un invernadero con Inteligencia Artificial.\n\n"
    + "Opciones disponibles:\n"
    + "/estado - Diagnóstico con IA (Óptimo, Advertencia o Peligro)\n"
    + "/datos - Temperatura y humedad actuales\n"
    + "/umbral - Consultar el umbral de luz\n"
    + "/umbral N - Configurar el umbral (N entre 0 y 4095)\n"
    + "/alarma - Activar la alarma lumínica\n"
    + "/alto - Desactivar la alarma lumínica\n"
    + "1 al 5 - Encender/apagar el LED correspondiente\n"
    + "6 o /on - Encender todos los LEDs\n"
    + "0 o /off - Apagar todos los LEDs";
  dar_mensaje(msg.sender.id, mensaje);
}

// ==========================
// 2. MONITOREO DEL SISTEMA
// ==========================

// Diagnóstico con la red neuronal
void estado(int64_t chatId) {
  float t_real = dht.readTemperature();
  float h_real = dht.readHumidity();

  if (isnan(t_real) || isnan(h_real)) {
    dar_mensaje(chatId, "Error: el sensor DHT11 no responde.");
    return;
  }

  float input_data[2] = { t_real / 100.0f, h_real / 100.0f };

  if (!tf.predict(input_data).isOk()) {
    Serial.println("Error en Inferencia:");
    Serial.println(tf.exception.toString());
    dar_mensaje(chatId, "Error al ejecutar el modelo de IA.");
    return;
  }

  int clase = tf.classification;
  String diagnostico;
  switch (clase) {
    case 1:  diagnostico = "ÓPTIMO ;D"; break;
    case 2:  diagnostico = "ADVERTENCIA O.O"; break;
    default: diagnostico = "PELIGRO Dx"; break;
  }
  dar_mensaje(chatId, "Diagnóstico de la red neuronal: " + diagnostico + "\n Temperatura: " + String(t_real, 1) + " °C\n Humedad: " + String(h_real, 1) + " %");
}

// Monitoreo ambiental
void temperatura_humedad(int64_t chatId) {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    dar_mensaje(chatId, "Error: el sensor DHT11 no responde.");
    return;
  }

  dar_mensaje(chatId, "Temperatura: " + String(t, 1) + " °C\n Humedad: " + String(h, 1) + " %");
}

// ==============================
// 3. SISTEMA DE ALARMA LUMÍNICA
// ==============================

// "/umbral" muestra el valor actual; "/umbral N" lo configura
void configurar_umbral(int64_t chatId, String argumento) {
  argumento.trim();

  if (argumento.length() == 0) {
    dar_mensaje(chatId, "Umbral actual: " + String(umbralLuz) + "\nLectura actual de la fotorresistencia: " + String(lecturaLDR) + "\nPara cambiarlo envía: /umbral N (N entre 0 y 4095)");
    return;
  }

  if (!esEntero(argumento)) {
    dar_mensaje(chatId, "Valor no válido. Usa por ejemplo: /umbral 2000");
    return;
  }

  long nuevo = argumento.toInt();
  if (nuevo < 0 || nuevo > 4095) {
    dar_mensaje(chatId, "El umbral debe estar entre 0 y 4095.");
    return;
  }

  umbralLuz = (int)nuevo;
  dar_mensaje(chatId, "Umbral actualizado a: " + String(umbralLuz));
}

void activar_alarma(int64_t chatId) {
  alarmaActiva = true;
  idAlarma = chatId;   // Guarda el ID para notificaciones persistentes
  dar_mensaje(chatId, "Alarma activada. Notificando a este chat.\nUmbral actual: " + String(umbralLuz));
}

void desactivar_alarma(int64_t chatId) {
  alarmaActiva = false;
  idAlarma = 0;        // Limpia el destinatario de la alerta
  dar_mensaje(chatId, "Alarma desactivada.");
}

// ========================
// 4. CONTROL DE LEDS
// ========================

// Enciende o apaga todos los LEDs
void fijarTodosLEDs(bool encendido) {
  for (int i = 0; i < NUM_LEDS; i++) {
    estadoLED[i] = encendido;
    digitalWrite(pinesLED[i], encendido ? HIGH : LOW);
  }
}

void apagado_global(int64_t chatId) {
  fijarTodosLEDs(false);
  dar_mensaje(chatId, "Todos los LEDs apagados.");
}

void encendido_global(int64_t chatId) {
  fijarTodosLEDs(true);
  dar_mensaje(chatId, "Todos los LEDs encendidos.");
}

// Encender LED individual
void alternarLED(int64_t chatId, int n) {
  int i = n - 1;
  estadoLED[i] = !estadoLED[i];
  digitalWrite(pinesLED[i], estadoLED[i] ? HIGH : LOW);
  dar_mensaje(chatId, "LED " + String(n) + (estadoLED[i] ? " encendido." : " apagado."));
}
