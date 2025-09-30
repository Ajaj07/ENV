#define BLYNK_TEMPLATE_ID "TMPL3AratLUru"
#define BLYNK_TEMPLATE_NAME "DHT"
#define BLYNK_AUTH_TOKEN "GnhhD4c1oVTVqErKHZ8WlYPhH-vgUcuZ"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

#define DHTPIN D4        // DHT11 data pin
#define DHTTYPE DHT11    // DHT 11 Sensor

DHT dht(DHTPIN, DHTTYPE);

// // Wi-Fi credentials
// char ssid[] = "Your_WiFi_SSID";
// char pass[] = "Your_WiFi_Password";


char ssid[] = "Lenovo TAB 7";
char pass[] = "12385674";

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  dht.begin();
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(hum);
  Serial.println(" %");

  Blynk.virtualWrite(V1, temp );  // Send temperature to Blynk
  Blynk.virtualWrite(V2, hum);   // Send humidity to Blynk

  delay(2000);  // Wait 2 seconds
  Blynk.run();
}
