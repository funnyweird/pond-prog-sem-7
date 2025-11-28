#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "iPhone de Ana Julia";
const char* WIFI_PASS = "anajuliaa";

#define UBIDOTS_TOKEN "BBUS-6upylZL23ck1J5koAw5c1EhnccX19b"
#define MQTT_SERVER "industrial.api.ubidots.com"
#define MQTT_PORT 1883

#define DEVICE_LABEL "esp32_iot"
#define VARIABLE_LABEL "rssi"

WiFiClient ubidotsWifi;
PubSubClient client(ubidotsWifi);

void connectWiFi() {
  Serial.print("Conectando ao WiFi ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println();
  Serial.println("WiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  while (!client.connected()) {
    Serial.print("Conectando ao MQTT Ubidots... ");

    if (client.connect("esp32client", UBIDOTS_TOKEN, "")) {
      Serial.println("Conectado!");
    } else {
      Serial.print("Falhou, rc=");
      Serial.print(client.state());
      Serial.println(" Tentando em 3s...");
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  connectWiFi();

  client.setServer(MQTT_SERVER, MQTT_PORT);
  connectMQTT();
}

void publishUbidots(String variable, float value) {
  char payload[100];
  char topic[150];

  sprintf(topic, "/v1.6/devices/%s/%s", DEVICE_LABEL, variable.c_str());

  sprintf(payload, "{\"value\": %.2f}", value);

  client.publish(topic, payload);
}

void loop() {
  if (!client.connected()) {
    connectMQTT();
  }

  client.loop();

  long rssi = WiFi.RSSI();

  Serial.print("RSSI = ");
  Serial.print(rssi);
  Serial.println(" dBm");

  publishUbidots(VARIABLE_LABEL, rssi);

  delay(1000);
}
