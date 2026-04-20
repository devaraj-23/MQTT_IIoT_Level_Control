#include <WiFi.h>
#include <PubSubClient.h>

// ================= SETTINGS =================
const char* ssid = "realme";
const char* password = "0987654321";
const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;
const char* inputTopic  = "water/input/level";   
const char* outputTopic = "water/output/level";  

WiFiClient espClient;
PubSubClient client(espClient);

// ================= PINS =================
#define IN1 40
#define IN2 41
#define ENA 42
#define TRIG_PIN 5
#define ECHO_PIN 18

// ================= CALIBRATION =================
float emptyDistance = 16.62;   
float fullDistance  = 2.976;   
float smoothedLevel = 0;

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 50; // Set to 50ms (0.05s) for physical stability

// ================= ROBUST SENSOR LOGIC =================
float getStableDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 15ms timeout is plenty for a small tank and prevents "hanging"
  long duration = pulseIn(ECHO_PIN, HIGH, 15000); 
  
  if (duration == 0) return -1;

  float dist = (duration * 0.0343) / 2.0;

  // Ignore impossible readings (out of tank bounds)
  if (dist > (emptyDistance + 5.0) || dist < (fullDistance - 1.0)) {
    return -1; 
  }
  return dist;
}

// ================= MQTT CALLBACK =================
void callback(char* topic, byte* payload, unsigned int length) {
  char msg[20];
  if (length > 19) length = 19; 
  memcpy(msg, payload, length);
  msg[length] = '\0';

  float percentage = atof(msg);
  percentage = constrain(percentage, 0, 100);
  int pwmValue = 100 + (int)((percentage * 155.0) / 100.0);
  ledcWrite(ENA, pwmValue);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting MQTT...");
    String clientId = "ESP32S3_Water_" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("CONNECTED");
      client.subscribe(outputTopic); 
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  ledcAttach(ENA, 5000, 8);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  client.setServer(mqttServer, mqttPort);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long currentTime = millis();
  
  if (currentTime - lastSendTime >= sendInterval) {
    lastSendTime = currentTime;

    float rawDist = getStableDistance();

    if (rawDist != -1) {
      // Calculate instant percentage
      float instantPct = (emptyDistance - rawDist) / (emptyDistance - fullDistance) * 100.0;
      instantPct = constrain(instantPct, 0, 100);

      // STRONG FILTER: 95% old value, 5% new value. 
      // This eliminates the "random jumps" completely.
      if (smoothedLevel == 0) smoothedLevel = instantPct;
      smoothedLevel = (smoothedLevel * 0.95) + (instantPct * 0.05);

      char msg[10];
      dtostrf(smoothedLevel, 4, 2, msg);

      client.publish(inputTopic, msg);

      Serial.print("Raw Dist: "); Serial.print(rawDist);
      Serial.print("cm | Smooth Level: "); Serial.println(msg);
    }
  }
}