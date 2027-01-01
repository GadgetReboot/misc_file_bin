#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Display Settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1        // Reset pin (-1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C  // Common I2C address for 128x64 SSD1306 (try 0x3D if blank)


// Custom I2C Pins for ESP32-S3
#define I2C_SDA 44  // Rx pin on ESP32-S3 Super Mini
#define I2C_SCL 43  // Tx pin on ESP32-S3 Super Mini


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


const char* targetSSID = "Network_SSID";  // Replace with your 2.4 GHz Wi-Fi name


void updateOLED(const char* text) {
  display.clearDisplay();
  display.setTextSize(2);  // 12x16 px per char: 9 chars ("-56.4 dBm") = 108px wide (fits 128px)
  display.setTextColor(SSD1306_WHITE);

  // Center text horizontally and vertically
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, (SCREEN_HEIGHT - h) / 2);

  display.println(text);
  display.display();
}


void setup() {
  Serial.begin(115200);
  delay(2000);

  // Initialize I2C 
  Wire.begin(I2C_SDA, I2C_SCL);

  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;  // Halt if display isn't found
  }

  updateOLED("--- dBm");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  Serial.println("Starting RSSI Benchmark");
}

void loop() {
  long rssiSum = 0;
  int validScans = 0;

  // Take 5 scans and average them to smooth out random noise
  for (int i = 0; i < 5; i++) {
    int n = WiFi.scanNetworks(false, false, false, 300);
    for (int j = 0; j < n; j++) {
      if (WiFi.SSID(j) == targetSSID) {
        rssiSum += WiFi.RSSI(j);
        validScans++;
        break;
      }
    }
    WiFi.scanDelete();
    delay(300);
  }

  if (validScans > 0) {
    float avgRSSI = (float)rssiSum / validScans;
    Serial.print("Found target network ");
    //Serial.print(targetSSID);
    Serial.print(" | Average RSSI: ");
    Serial.print(avgRSSI, 1);
    Serial.println(" dBm");

    // Format RSSI with 1 decimal place for OLED (e.g., "-56.4 dBm")
    char oledBuffer[12];
    snprintf(oledBuffer, sizeof(oledBuffer), "%.1f dBm", avgRSSI);
    updateOLED(oledBuffer);
  } else {
    Serial.println("Network not found (Signal too weak or not 2.4 GHz)");
    updateOLED("--- dBm");
  }
  delay(2000);
}
