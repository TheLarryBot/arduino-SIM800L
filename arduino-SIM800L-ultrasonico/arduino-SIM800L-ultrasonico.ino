#include <SoftwareSerial.h>

SoftwareSerial sim800(10, 11); // RX, TX

// Pines del HC-SR04
#define TRIG_PIN 6
#define ECHO_PIN 7

// Configuración
#define DISTANCIA_ALERTA 20        // cm
#define INTERVALO_SMS 60000        // 1 minuto en ms
#define NUMERO "+57"     // <- Cambia este número

unsigned long ultimoSMS = 0;
bool llamandoAhora = false;

void setup() {
  Serial.begin(9600);
  sim800.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Esperando red...");
  esperarRed();
  Serial.println("¡Listo! Monitoreando distancia...");
}

void loop() {
  float distancia = medirDistancia();

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // Llamada si se acerca demasiado
  if (distancia > 0 && distancia < DISTANCIA_ALERTA && !llamandoAhora) {
    Serial.println("¡ALERTA! Objeto cerca, llamando...");
    llamandoAhora = true;
    hacerLlamada(NUMERO);
    llamandoAhora = false;
  }

  // SMS cada 1 minuto
  if (millis() - ultimoSMS >= INTERVALO_SMS) {
    String mensaje = "Distancia actual: " + String(distancia) + " cm";
    if (distancia < DISTANCIA_ALERTA) {
      mensaje += " - ALERTA: objeto muy cerca!";
    }
    enviarSMS(NUMERO, mensaje);
    ultimoSMS = millis();
  }

  delay(500);
}

float medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duracion = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms
  if (duracion == 0) return -1; // sin lectura

  return duracion * 0.034 / 2;
}

void esperarRed() {
  while (true) {
    sim800.println("AT+CREG?");
    delay(1000);
    String resp = "";
    while (sim800.available()) resp += (char)sim800.read();
    Serial.println(resp);
    if (resp.indexOf(",1") != -1 || resp.indexOf(",5") != -1) {
      Serial.println("¡Red encontrada!");
      delay(1000);
      return;
    }
    Serial.println("Buscando red...");
    delay(2000);
  }
}

void hacerLlamada(String numero) {
  sim800.println("ATD" + numero + ";");
  delay(20000); // 20 segundos de llamada
  sim800.println("ATH");
  Serial.println("Llamada terminada");
  delay(5000); // Pausa antes de seguir
}

void enviarSMS(String numero, String mensaje) {
  sim800.println("AT+CMGF=1");
  delay(500);
  sim800.println("AT+CMGS=\"" + numero + "\"");
  delay(500);
  sim800.println(mensaje);
  delay(500);
  sim800.write(26); // Ctrl+Z
  delay(3000);
  Serial.println("SMS enviado: " + mensaje);
}