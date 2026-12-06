
#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>

// ---------------- WIFI ----------------
#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// ---------------- FIREBASE ----------------
#define API_KEY "YOUR_FIREBASE_API_KEY"
#define DATABASE_URL "YOUR_FIREBASE_DATABASE_URL"

#define USER_EMAIL "YOUR_FIREBASE_EMAIL"
#define USER_PASSWORD "YOUR_FIREBASE_PASSWORD"

// ---------------- OBJECTS ----------------
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long lastUpload = 0;

void connectWiFi() {
  Serial.println("\n[1] Connecting to WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - start < 20000) {
    Serial.print(".");
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[OK] WIFI CONNECTED!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal Strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("\n[ERROR] WIFI CONNECTION FAILED!");
    Serial.print("WiFi status: ");
    Serial.println(WiFi.status());
  }
}

void setupFirebase() {
  Serial.println("\n[2] Configuring Firebase...");

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  config.token_status_callback = tokenStatusCallback;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("[OK] Firebase initialized.");
  Serial.println("[3] Waiting for Firebase authentication...");
}

void uploadTestData() {
  if (!Firebase.ready()) {
    Serial.println("[WAIT] Firebase is not ready yet.");
    return;
  }

  Serial.println("\n[4] Uploading test data...");

  FirebaseJson json;

  json.set("status", "ESP32 Connected");
  json.set("device", "ESP32 Dev Module");
  json.set("testValue", 123);
  json.set("uptimeSeconds", millis() / 1000);

  if (Firebase.RTDB.setJSON(
        &fbdo,
        "/connection_test",
        &json)) {

    Serial.println("[SUCCESS] FIREBASE DATA UPLOADED!");
    Serial.print("Firebase path: ");
    Serial.println(fbdo.dataPath());

  } else {
    Serial.println("[ERROR] FIREBASE UPLOAD FAILED!");
    Serial.print("Reason: ");
    Serial.println(fbdo.errorReason());
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n================================");
  Serial.println(" CATTLEGUARD CONNECTION TEST");
  Serial.println("================================");

  connectWiFi();

  if (WiFi.status() == WL_CONNECTED) {
    setupFirebase();
  }
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[ERROR] WiFi disconnected. Reconnecting...");
    connectWiFi();
    return;
  }

  if (Firebase.ready()) {
    if (millis() - lastUpload >= 10000) {
      lastUpload = millis();
      uploadTestData();
    }
  } else {
    static unsigned long lastMessage = 0;

    if (millis() - lastMessage >= 3000) {
      lastMessage = millis();
      Serial.println("[WAIT] Authenticating with Firebase...");
    }
  }

  delay(100);
}
