#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

// ---------- Pin ----------
const int PIN_DHT = 15, PIN_LDR = 34, PIN_PIR = 27, PIN_RELAY = 26, PIN_LED = 25;

// ---------- WiFi & MQTT ----------
const char* WIFI_SSID   = "Wokwi-GUEST";
const char* WIFI_PASS   = "";
const char* MQTT_HOST   = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;
// Broker publik: ganti awalan ini agar unik untuk kelompok kalian
const char* TOPIC_DATA  = "tim1/kelas/data";
const char* TOPIC_CMD   = "tim1/kelas/cmd";

// ---------- Ambang batas (sesuaikan dengan kesepakatan tim) ----------
const float SUHU_KIPAS = 28.0;                 // kipas menyala di atas ini (C)
const float LUX_GELAP  = 200.0;                // lampu menyala di bawah ini
const float SUHU_MIN = 22.8, SUHU_MAX = 25.8;  // rentang nyaman
const float RH_MAX = 70.0;
const unsigned long TAHAN_GERAK = 30000;       // dianggap masih ada orang (ms)
const unsigned long INTERVAL = 5000;           // periode kirim data (ms)

DHT dht(PIN_DHT, DHT22);
WiFiClient net;
PubSubClient mqtt(net);

bool lampu = false, kipas = false;
bool autoLampu = true, autoKipas = true;
bool pernahGerak = false;
unsigned long gerakTerakhir = 0, kirimTerakhir = 0, cobaMqtt = 0;

float bacaLux() {
  int adc = constrain(analogRead(PIN_LDR), 1, 4094);
  float v = adc / 4095.0 * 3.3;
  float r = 2000.0 * v / (1.0 - v / 3.3);
  return pow(50e3 * pow(10, 0.7) / r, 1.0 / 0.7);  // rumus LDR Wokwi
}

void aturOutput() {
  digitalWrite(PIN_LED, lampu);
  digitalWrite(PIN_RELAY, kipas);
}

void terimaPerintah(char* topic, byte* payload, unsigned int len) {
  String cmd;
  for (unsigned int i = 0; i < len; i++) cmd += (char)payload[i];
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "AUTO")           { autoLampu = autoKipas = true; }
  else if (cmd == "LAMPU_ON")  { autoLampu = false; lampu = true; }
  else if (cmd == "LAMPU_OFF") { autoLampu = false; lampu = false; }
  else if (cmd == "KIPAS_ON")  { autoKipas = false; kipas = true; }
  else if (cmd == "KIPAS_OFF") { autoKipas = false; kipas = false; }
  aturOutput();
  Serial.println("Perintah: " + cmd);
}

void jagaKoneksi() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (cobaMqtt != 0 && millis() - cobaMqtt < 3000) return;
  cobaMqtt = millis();

  String id = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX) + String(random(0xffff), HEX);
  if (mqtt.connect(id.c_str(), TOPIC_STATUS, 1, true, "offline")) {
    mqtt.publish(TOPIC_STATUS, "online", true);
    mqtt.subscribe(TOPIC_CMD);
    Serial.println("MQTT terhubung");
  } else {
    Serial.printf("MQTT gagal, rc=%d\n", mqtt.state());
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  aturOutput();
  dht.begin();

  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
  Serial.println(" terhubung");

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
   mqtt.setKeepAlive(120);
  mqtt.setCallback(terimaPerintah);
  mqtt.setBufferSize(384);
}

void loop() {
  jagaKoneksi();
  mqtt.loop();

  if (digitalRead(PIN_PIR)) {
    gerakTerakhir = millis();
    pernahGerak = true;
  }
  bool adaOrang = pernahGerak && millis() - gerakTerakhir < TAHAN_GERAK;

  if (millis() - kirimTerakhir < INTERVAL) return;
  kirimTerakhir = millis();

  float suhu = dht.readTemperature();
  float rh = dht.readHumidity();
  float lux = bacaLux();
  bool dhtOk = !isnan(suhu) && !isnan(rh);

  if (autoLampu) lampu = adaOrang && lux < LUX_GELAP;
  if (autoKipas) kipas = adaOrang && dhtOk && suhu > SUHU_KIPAS;
  aturOutput();

  JsonDocument doc;
  if (dhtOk) {
    doc["suhu"] = suhu;
    doc["kelembapan"] = rh;
    doc["nyaman"] = suhu >= SUHU_MIN && suhu <= SUHU_MAX && rh <= RH_MAX;
  }
  doc["lux"] = round(lux);
  doc["ada_orang"] = adaOrang;
  doc["lampu"] = lampu;
  doc["kipas"] = kipas;
  doc["auto_lampu"] = autoLampu;
  doc["auto_kipas"] = autoKipas;

  char buf[384];
  serializeJson(doc, buf);
  Serial.println(buf);
  if (mqtt.connected()) mqtt.publish(TOPIC_DATA, buf);
}

