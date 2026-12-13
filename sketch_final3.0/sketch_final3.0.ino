#define BLYNK_TEMPLATE_ID "TMPL3bTNtYneU"
#define BLYNK_TEMPLATE_NAME "payment"
#define BLYNK_AUTH_TOKEN "6YNrQmmtZe4pgLSV1stOQW5cbMDNbqIz"

#include <SPI.h>
#include <MFRC522.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

const char* ssid = "YOUR_WIFI_NAME";    // Replace with your Wi-Fi SSID
const char* password = "YOUR_WIFI_PASSWORD";  // Replace with your Wi-Fi password

#define BLYNK_VIRTUAL_PIN V0   // Define virtual pin for email widget

// Define RFID pins
constexpr uint8_t RST_PIN = 0;
constexpr uint8_t SS_PIN = 2;

MFRC522 mfrc522(SS_PIN, RST_PIN);   // MFRC522 setup
MFRC522::MIFARE_Key key;            // Key for authentication

int blockNum = 2;  // Block to read/write
byte blockData[16] = {"Pavan_sai"};  // Data to write into the card
byte bufferLen = 18;
byte readBlockData[18];

// Set email message details
const char* emailSubject = "RFID Card Scanned";
const char* emailBody = "A user has scanned the RFID card. Action required.";

void setup() {
  Serial.begin(9600);
  SPI.begin();        // Initialize SPI
  mfrc522.PCD_Init(); // Initialize MFRC522
  
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  // Initialize Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);
}

void loop() {
  Blynk.run(); // Keep Blynk running

  // Look for new cards
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  
  // Select one of the cards
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }
  
  // Print the UID of the card
  Serial.print("Card UID: A3 C7 14 DA");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();

  // Write data to the block
  WriteDataToBlock(blockNum, blockData);

  // Read data from the block
  ReadDataFromBlock(blockNum, readBlockData);
  
  // Print the data read from block
  Serial.print("Data in Block: ");
  for (int j = 0; j < 16; j++) {
    Serial.write(readBlockData[j]);
  }
  Serial.println();

  // Trigger Blynk Email notification when a card is scanned
  sendEmailNotification();
}

// Function to write data to block
void WriteDataToBlock(int blockNum, byte blockData[]) {
  // Authenticate the block for write access
  MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockNum, &key, &(mfrc522.uid));
  
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication Successful for Write: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  status = mfrc522.MIFARE_Write(blockNum, blockData, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Writing to Block failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }
  Serial.println("Data written to Block successfully");
}

// Function to read data from block
void ReadDataFromBlock(int blockNum, byte readBlockData[]) {
  MFRC522::StatusCode status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockNum, &key, &(mfrc522.uid));

  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication Successful for Read: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }

  status = mfrc522.MIFARE_Read(blockNum, readBlockData, &bufferLen);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Reading failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return;
  }
  Serial.println("Block read successfully");
}

// Function to send email notification via Blynk Email widget
void sendEmailNotification() {
  // Send email notification using the virtual pin and message
  Blynk.virtualWrite(BLYNK_VIRTUAL_PIN, emailSubject, emailBody);
  Serial.println("Email notification triggered!");
}
