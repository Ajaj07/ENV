#include <DHT.h>

#define RELAY_PIN 5  // GPIO5 (D1)
#define DHT_PIN 4    // GPIO4 (D2)
#define DHT_TYPE DHT11
#define TEMP_THRESHOLD 40  // Set temperature threshold

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // Ensure relay is OFF initially
  dht.begin();
}

void loop() {
  float temperature = dht.readTemperature();

  if (isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println("°C");

  if (temperature <= TEMP_THRESHOLD) {
    Serial.println("Temperature exceeded threshold! Turning ON the bulb...");
    digitalWrite(RELAY_PIN, LOW);
  } else {
    Serial.println("Temperature below threshold. Turning OFF the bulb...");
    digitalWrite(RELAY_PIN, HIGH);
  }

  delay(2000);  // Read temperature every 2 seconds
}