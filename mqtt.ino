#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiManager.h>

const char *BROKER = "broker.hivemq.com";
const int PORT = 1883;
const char *TOPIC = "";

WiFiManager wm;
WiFiClient espClient;
PubSubClient mqtt(espClient);

void callback(char *topic, byte *payload, unsigned int length) {
  String leitura = "";
  for (int i = 0; i < length; i++) {
    leitura += (char)payload[i];
  }
  Serial.println(leitura);
}

void setup() {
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
  while (!client.connected()) {
    Serial.println("Conectando MQTT...");
    String clientId = "ESP32-" + String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      client.subscribe(TOPIC);
      Serial.println("Conectado ao MQTT!");
    } else {
      Serial.print("Conexão falhou!");
      delay(2000);
    }
  }
  
  client.loop();
}
