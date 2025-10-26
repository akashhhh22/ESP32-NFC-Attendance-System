#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

#define RST_PIN 22
#define SS_PIN 21
#define BUZZER 15

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
MFRC522::StatusCode status;

int blockNum = 4;
byte bufferLen = 18;
byte readBlockData[18];
String card_holder_name;

// ===== CONFIGURATION - UPDATE THESE VALUES =====
const String sheet_url = "YOUR_GOOGLE_APPS_SCRIPT_URL?name=";
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
// ===============================================

void setup() {
  Serial.begin(9600);
  Serial.println();
  
  // Initialize WiFi
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(200);
  }
  
  Serial.println("");
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println();
  
  // Initialize hardware
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Initialize RFID authentication key
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
  
  Serial.println("System ready. Scan RFID card...");
}

void loop() {
  // Check for new card
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }
  
  Serial.println();
  Serial.println(F("**Card Detected**"));
  
  // Print card UID
  Serial.print("Card UID:");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();
  
  // Read data from RFID card
  Serial.println(F("Reading data from RFID..."));
  bool readSuccess = ReadDataFromBlock(blockNum, readBlockData);
  
  if (readSuccess) {
    // Double beep for successful read
    beepBuzzer(150);
    delay(100);
    beepBuzzer(150);
    
    // Print the data read from block
    Serial.println();
    Serial.print(F("Data in RFID block "));
    Serial.print(blockNum);
    Serial.print(F(" --> "));
    for (int j = 0; j < 16; j++) {
      Serial.write(readBlockData[j]);
    }
    Serial.println();
    
    // Send data to Google Sheet if WiFi connected
    if (WiFi.status() == WL_CONNECTED) {
      sendToGoogleSheet();
    } else {
      Serial.println("WiFi not connected. Cannot send data.");
    }
    
  } else {
    // Single long beep for read failure
    beepBuzzer(500);
    Serial.println("Failed to read RFID data");
  }
  
  // Halt communication and prepare for next card
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  delay(2000);
}

bool ReadDataFromBlock(int blockNum, byte readBlockData[]) {
  // Authenticate
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockNum, &key, &(mfrc522.uid));
  
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed for Read: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  } else {
    Serial.println("Authentication success");
  }
  
  // Read data
  status = mfrc522.MIFARE_Read(blockNum, readBlockData, &bufferLen);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Reading failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  } else {
    Serial.println("Block was read successfully");
    return true;
  }
}

void sendToGoogleSheet() {
  WiFiClientSecure client;
  client.setInsecure();
  
  // Clean and prepare card holder name
  String cleanName = "";
  for (int i = 0; i < 16; i++) {
    if (readBlockData[i] != 0 && readBlockData[i] != 255) {
      cleanName += (char)readBlockData[i];
    }
  }
  cleanName.trim();
  
  // Build complete URL
  card_holder_name = sheet_url + cleanName;
  Serial.println("Sending to: " + card_holder_name);
  
  HTTPClient https;
  Serial.print(F("[HTTPS] begin...\n"));
  
  if (https.begin(client, card_holder_name)) {
    Serial.print(F("[HTTPS] GET...\n"));
    
    // Send HTTP GET request
    int httpCode = https.GET();
    
    if (httpCode > 0) {
      Serial.printf("[HTTPS] GET... code: %d\n", httpCode);
      if (httpCode == HTTP_CODE_OK) {
        String payload = https.getString();
        Serial.println("Response: " + payload);
        beepBuzzer(100);
      }
    } else {
      Serial.printf("[HTTPS] GET... failed, error: %s\n", https.errorToString(httpCode).c_str());
      beepBuzzer(1000);
    }
    https.end();
  } else {
    Serial.printf("[HTTPS] Unable to connect\n");
    beepBuzzer(1000);
  }
}

void beepBuzzer(int durationMs) {
  digitalWrite(BUZZER, HIGH);
  delay(durationMs);
  digitalWrite(BUZZER, LOW);
}
