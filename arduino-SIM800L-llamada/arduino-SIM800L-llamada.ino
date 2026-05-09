#include <SoftwareSerial.h>

SoftwareSerial sim800(10, 11);

void setup() {
  Serial.begin(9600);
  sim800.begin(9600);
  Serial.println("Esperando red...");
  esperarRed();
  hacerLlamada("+57");
}

void loop() {
  if (sim800.available()) {
    Serial.write(sim800.read());
  }
}

void esperarRed() {
  while (true) {
    sim800.println("AT+CREG?");
    delay(1000);
    String respuesta = "";
    while (sim800.available()) {
      respuesta += (char)sim800.read();
    }
    Serial.println(respuesta);
    if (respuesta.indexOf(",1") != -1 || respuesta.indexOf(",5") != -1) {
      Serial.println("¡Red encontrada!");
      delay(1000);
      return;
    }
    Serial.println("Buscando red...");
    delay(2000);
  }
}

void hacerLlamada(String numero) {
  Serial.println("Marcando...");
  sim800.println("ATD" + numero + ";");
  delay(20000);
  sim800.println("ATH");
  Serial.println("Llamada terminada");
}