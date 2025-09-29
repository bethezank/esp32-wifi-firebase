// ESP32 
#include <WiFi.h>                

// ESP8266
// AVision_ESP8266 - A-Vision Software
// https://arduino.a-vision.solutions/projecten/
// #include <ESP8266WiFi.h>

// Firebase ESP32
// Firebase Arduino Client Library for for Arduino devices - mobizt
// https://github.com/mobizt/Firebase-ESP-Clientv
// version 4.4.17
#include <Firebase_ESP_Client.h>

// Built-in library
#include <time.h>

// =================== Config ===================
// Wifi
#define WIFI_SSID "xxx"
#define WIFI_PASSWORD "xxx"

// Firebase
// URL ต้องมี "/" ปิดท้ายด้วย เช่น https://xxxx.firebasedatabase.app/
#define FIREBASE_PROJECT_URL "xxx"

// เอาจากหน้าจอ Project Settings
#define API_KEY "xxx"

// เปิดใช้งาน Authentication และเลือก Signin Method = Email/Password
#define USER_EMAIL "xxx"
#define USER_PASSWORD "xxx"

FirebaseData fbData;
FirebaseAuth auth;
FirebaseConfig config;

// Timezone
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 7 * 3600; // ไทย GMT+7
const int daylightOffset_sec = 0;

// =================== Function ===================
// Connect Wifi
void connectWiFi() {
  Serial.print("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WiFi connected!");
}

// Setup Time
void setupTime() {
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

// Get Timestamp
String getTimestamp() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "0000-00-00 00:00:00"; // fallback
  }
  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buffer);
}

// Setup Firebase
void setupFirebase() {
  config.api_key = API_KEY;
  config.database_url = FIREBASE_PROJECT_URL;

  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

// =================== Setup App ===================
void setup() {
  // Config serial begin
  Serial.begin(115200);

  // Run fuction (one time)
  connectWiFi();
  setupTime();
  setupFirebase();

  // Seed for random
  randomSeed(analogRead(0));
}

// =================== Loop App ===================
void loop() {
  // Random data
  int temp = random(20, 61);          // ค่า temp ระหว่าง 20-60
  bool isDetect = random(0, 2);       // 0 = false, 1 = true
  String timestamp = getTimestamp();  // อ่านเวลาปัจจุบัน

  // Create payload
  FirebaseJson json;
  json.set("temp", temp);
  json.set("isDetect", isDetect);
  json.set("timestamp", timestamp);

  // Sent payload to Firebase
  if (Firebase.RTDB.pushJSON(&fbData, "/data", &json)) {
    Serial.print("[OK]: Data sent: temp=");
    Serial.print(temp);
    Serial.print(", isDetect=");
    Serial.print(isDetect);
    Serial.print(", timestamp=");
    Serial.println(timestamp);
  } else {
    Serial.print("[Error]: Failed to send data. Reason: ");
    Serial.println(fbData.errorReason());
  }

  delay(5000);
}
