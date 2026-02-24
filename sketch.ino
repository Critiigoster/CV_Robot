

#define BLYNK_TEMPLATE_ID "TMPL32MjO-_Hh"
#define BLYNK_TEMPLATE_NAME "OBSTACLE AVOIDING ROBOT"
#define BLYNK_AUTH_TOKEN "Your_Blynk_Auth_Token"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// Pin definitions
#define DHTPIN 14            // Pin connected to the DHT22
#define DHTTYPE DHT22        // Define DHT type
#define TRIG_PIN 13          // Ultrasonic Trig pin
#define ECHO_PIN 12          // Ultrasonic Echo pin
#define STEP_PIN 25          // A4988 Step pin
#define DIR_PIN 26           // A4988 Direction pin
#define ENABLE_PIN 27        // A4988 Enable pin

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Your_WiFi_SSID"; // Replace with your WiFi SSID
char pass[] = "Your_WiFi_Password"; // Replace with your WiFi password

// Function to control motors
void moveForward() {
  digitalWrite(ENABLE_PIN, LOW);  // Enable motor driver
  digitalWrite(DIR_PIN, HIGH);     // Set direction
  for (int i = 0; i < 200; i++) {  // Move for 200 steps
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(1000);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(1000);
  }
}

void stopMotor() {
  digitalWrite(ENABLE_PIN, HIGH);  // Disable motor driver
}

// Function to avoid obstacles
void avoidObstacle() {
  long duration;
  int distance;

  // Trigger the ultrasonic sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read the distance from the ultrasonic sensor
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;  // Convert to cm

  if (distance < 20) {  // If an obstacle is detected
    stopMotor();        // Stop moving
  } else {
    moveForward();      // Continue moving forward
  }

  Blynk.virtualWrite(V1, distance);  // Send distance data to Blynk
}

// Function to send temperature data to Blynk
void sendTemperature() {
  float temperature = dht.readTemperature();
  Blynk.virtualWrite(V2, temperature);  // Send temperature data to Blynk
}

void setup() {
  Serial.begin(115200);
  
  // Pin modes
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  
  // Start the DHT sensor
  dht.begin();
  
  // Connect to Blynk
  Blynk.begin(auth, ssid, pass);
  
  // Set up timers for periodic functions
  timer.setInterval(1000L, avoidObstacle);  // Check for obstacles every second
  timer.setInterval(2000L, sendTemperature);  // Send temperature every 2 seconds
}

void loop() {
  Blynk.run();  // Run Blynk
  timer.run();  // Run timers
}
``

