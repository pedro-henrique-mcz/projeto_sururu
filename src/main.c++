#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Iphone de Anwar";
const char* password = "123456780";

String url_alvo = ""; 

const int intervalo = 10000;

void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao WiFi ");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
  Serial.print("Endereço IP do ESP32: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(url_alvo); 

    int httpCode = http.GET(); 

    if (httpCode > 0) {
      if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        Serial.println(payload);
      }
    } else {
      Serial.printf("[HTTP] Falha na requisição, erro: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
  }

  delay(intervalo);
}