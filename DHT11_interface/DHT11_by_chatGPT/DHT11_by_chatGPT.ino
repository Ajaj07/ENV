#include <Adafruit_Sensor.h>
#include <DHT.h>
/*
DHT11  --> nodeMCU
vcc -- >3v3
gnd-->gnd
data-->D4


*/
// Define the DHT11 sensor
#define DHTPIN D4       // Connect DHT11 to NodeMCU D4 (GPIO2)
#define DHTTYPE DHT11   // DHT 11 sensor

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);  // Start the serial monitor
  dht.begin();
  Serial.println("DHT11 Sensor Reading");
}

void loop() {
  delay(2000);  // Wait for 2 seconds between readings

  float humidity = dht.readHumidity();      // Read humidity
  float temperature = dht.readTemperature(); // Read temperature (Celsius)

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print("%, Temperature: ");
  Serial.print(temperature);
  Serial.println("°C");
}
