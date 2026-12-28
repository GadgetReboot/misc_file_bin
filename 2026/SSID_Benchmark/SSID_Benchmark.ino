#include <WiFi.h>

const char* targetSSID = "Network_SSID"; // Replace with your 2.4 GHz Wi-Fi name

void setup() {
  Serial.begin(115200);
  delay(2000);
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
  } else {
    Serial.println("Network not found (Signal too weak or not 2.4 GHz)");
  }
  delay(2000);
}
