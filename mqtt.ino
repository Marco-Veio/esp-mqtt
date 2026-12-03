#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiManager.h>

const char *BROKER = "broker.hivemq.com";
const int PORT = 1883;
const char *TOPIC = "";
const int BUTTON_PIN = 4;

WiFiManager wm;
WiFiClient espClient;
PubSubClient mqtt(espClient);

void callback(char *topic, byte *payload, unsigned int length) {
  String leitura = "";
  for (int i = 0; i < length; i++) {
    leitura += (char)payload[i];
  }
  leitura.trim();
  Serial.println(leitura);

  if(leitura == "ligar") {
    digitalWrite(LED_BUILTIN, HIGH);
  }
  if(leitura == "desligar") {
    digitalWrite(LED_BUILTIN, LOW);
  }
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);
  
  Serial.begin(115200);
  Serial.println("Conectando WiFi...");
  
  bool connected = wm.autoConnect("ESP-Setup");
  
  if (!connected) {
    Serial.println("Falha ao conectar WiFi");
    ESP.restart();
  }

  Serial.println("WiFi conectado!");
  Serial.println(WiFi.localIP());

  mqtt.setServer(BROKER, PORT);
  mqtt.setCallback(callback);
}

void loop() {
  if(digitalRead(BUTTON_PIN)) {
    Serial.println("Resetando configurações de rede...");
    wm.resetSettings();
    delay(500);
    ESP.restart();
  }
  
  while (!mqtt.connected()) {
    Serial.println("Conectando MQTT...");
    String clientId = "ESP32-" + String(random(0xffff), HEX);
    
    if (mqtt.connect(clientId.c_str())) {
      mqtt.subscribe(TOPIC);
      Serial.println("Conectado ao MQTT!");
    } else {
      Serial.print("Conexão falhou!");
      delay(2000);
    }
  }
  
  mqtt.loop();
}
