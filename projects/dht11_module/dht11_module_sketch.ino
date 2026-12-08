/*
  DHT11 temperature monitor
  =========================
  Reads humidity and temperature from a DHT11 module every 2 seconds
  and prints the values to the Serial Monitor.
  Requires the Adafruit DHT sensor library (see README.md for installation).

  Components:
    - Arduino Uno R3 (1)
    - DHT11 module (1)
    - M-M jumper wires (3)

  Wiring:
    D2  -> Signal/DATA pin of the DHT11 module (pin 1)
    +5V -> VCC pin of the DHT11 module (pin 2)
    GND -> GND pin of the DHT11 module (pin 3)
*/

#include <DHT.h>

// Define the pin where the OUT pin of the DHT11 module is connected and the sensor type
#define DHTPIN 2    
#define DHTTYPE DHT11   

// Initialize DHT sensor
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // Start serial communication with the computer at 9600 baud
  Serial.begin(9600);
  Serial.println("DHT11 temperature monitor started!");
  
  // Initialize the sensor
  dht.begin();
}

void loop() {
  // DHT11 requires a delay of at least 2 seconds between consecutive measurements
  delay(2000);

  // Read humidity (%)
  float humidity = dht.readHumidity();
  
  // Read temperature in Celsius
  float temperature = dht.readTemperature();

  // Check if data was successfully read (if the sensor returns 'NaN' - Not a Number)
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Error: Check the wiring or sensor power supply!");
    return;
  }

  // Print results to the computer's Serial Monitor
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print("%  |  ");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
}