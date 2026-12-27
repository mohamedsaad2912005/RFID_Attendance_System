// attendance.ino - RFID attendance firmware (credentials removed)
#include <SPI.h>
#include <MFRC522.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pins and display
#define RST_PIN D3
#define SS_PIN  D4
#define BUZZER  D8
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
MFRC522 mfrc522(SS_PIN, RST_PIN);

// Network
#define WIFI_SSID     "YOUR_SSID"
#define WIFI_PASSWORD "YOUR_PASSWORD"
String sheet_url = "https://script.google.com/macros/s/YOUR_DEPLOYMENT_ID/exec?name=";

void sendToGoogleSheets(String name);

// Show up to two lines on the OLED
void showMessage(String line1, String line2 = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println(line1);
  if (line2 != "") {
    display.setCursor(0, 35);
    display.println(line2);
  }
  display.display();
}

void setup() {
  Serial.begin(9600);
  Wire.begin(D2, D1);  // SDA, SCL
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  showMessage("Initializing...");
  delay(1000);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  showMessage("Connecting WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  showMessage("WiFi Connected!");
  delay(1000);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
  SPI.begin();
  mfrc522.PCD_Init();
  showMessage("Ready!", "Scan your Card...");
}

void loop() {
  static String lastScreen = "";
  if (lastScreen != "SCAN") {
    showMessage("Scan your Card");
    lastScreen = "SCAN";
  }
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  // Format the UID as hexadecimal text
  String uid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(mfrc522.uid.uidByte[i], HEX);
    if (i != mfrc522.uid.size - 1) uid += " ";
  }
  uid.toUpperCase();
  Serial.print("Scanned UID: ");
  Serial.println(uid);

  // Registered cards
  String name = "";
  if (uid == "1A 79 BD E1") name = "Ahmed";
  else if (uid == "47 33 87 25") name = "Yousef";
  else if (uid == "41 C5 C8 06") name = "Mohamed";

  if (name != "") {
    digitalWrite(BUZZER, HIGH);
    delay(100);
    digitalWrite(BUZZER, LOW);
    showMessage(name, "Please wait...");
    lastScreen = "";
    sendToGoogleSheets(name);
  } else {
    showMessage("Unknown Card", "Access Denied");
    for (int i = 0; i < 3; i++) {
      digitalWrite(BUZZER, HIGH);
      delay(150);
      digitalWrite(BUZZER, LOW);
      delay(150);
    }
    lastScreen = "";
  }
  delay(1500);
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void sendToGoogleSheets(String name) {
  if (WiFi.status() != WL_CONNECTED) {
    showMessage("WiFi Disconnected");
    return;
  }
  std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
  client->setInsecure();  // certificate is not verified
  String url = sheet_url + name;
  Serial.println("Requesting: " + url);
  HTTPClient https;
  https.setTimeout(15000);
  https.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  if (!https.begin(*client, url)) {
    Serial.println("Unable to connect");
    showMessage("Connection Failed");
    return;
  }
  int httpCode = https.GET();
  Serial.print("HTTP Code: ");
  Serial.println(httpCode);
  if (httpCode > 0) {
    String payload = https.getString();
    payload.trim();
    payload.toUpperCase();
    Serial.println("Payload: " + payload);
    if (payload.indexOf("IN") >= 0) showMessage(name, "Checked IN - Thanks!");
    else if (payload.indexOf("OUT") >= 0) showMessage(name, "Checked OUT - Thanks!");
    else showMessage(name, "Recorded - Thanks!");
  } else {
    Serial.printf("HTTP Error: %s\n", https.errorToString(httpCode).c_str());
    showMessage("HTTP Error", String(httpCode));
  }
  https.end();
}
