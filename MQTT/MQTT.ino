#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

const char* ssid          = "Ama";
const char* wifi_password = "0621693541xczx";

const char* mqtt_server   = "43f5eafcadbf484e99a823d8eb8d8dcf.s1.eu.hivemq.cloud";
const int   mqtt_port     = 8883;
const char* mqtt_user     = "test";
const char* mqtt_password = "12345678";

WiFiClientSecure espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);

  // เชื่อม WiFi
  WiFi.begin(ssid, wifi_password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println(" Connected!");

  // ข้าม TLS verify (ง่ายสุด เหมาะสำหรับทดสอบ)
  espClient.setInsecure();
  String clientId = "ESP32-" + String(random(0xffff), HEX);


  // เชื่อม Broker
  client.setServer(mqtt_server, mqtt_port);
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_password)) {
      Serial.println(" Connected!");
    } else {
      Serial.print(" Failed, rc="); Serial.println(client.state());
      delay(3000);
    }
  }
  delay(5000);
  // ส่งข้อความ
  client.publish("esp32/test", "Hello from ESP32!");
  bool ok = client.publish("esp32/test", "Hello from ESP32!");

  if(ok){
      Serial.println("Publish OK");
  }else{
      Serial.println("Publish Failed");
  }
  Serial.println("Message sent!");
    Serial.print("MQTT State: ");
  Serial.println(client.state());
}
void reconnect() {
  while (!client.connected()) {
    Serial.println("Connecting MQTT...");

    String clientId = "ESP32-" + String(random(0xffff), HEX);

    if (client.connect(clientId.c_str(), mqtt_user, mqtt_password)) {
      Serial.println("Connected");
    } else {
      Serial.print("Failed ");
      Serial.println(client.state());
      delay(5000);
    }
  }
}
void loop() {
    if (!client.connected()) {
    reconnect();
  }

  client.loop();

}
