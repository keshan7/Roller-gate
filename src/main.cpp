/*
 * ESP32 WROOM - 2 Relay Control via Blynk IoT
 * For PlatformIO
 * 
 * Blynk Setup:
 * 1. Create account at https://blynk.cloud
 * 2. Create new template or use quickstart
 * 3. Add 2 Switch widgets (Datastreams V0 and V1)
 * 4. Get Template ID, Device Name, and Auth Token
 * 
 * Connections:
 * Relay 1 -> GPIO 5
 * Relay 2 -> GPIO 4
 */

#define BLYNK_TEMPLATE_ID "TMPL68FafJ2Th"  // Replace with your Template ID
#define BLYNK_TEMPLATE_NAME "roller gate"  // Replace with your template name
#define BLYNK_AUTH_TOKEN "M9Bo4w9rZJEEkaC9-kEJ7iFG1VxCWKnl"  // Replace with your Auth Token

// Comment this out to disable prints and save space
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// WiFi credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// Auth Token from Blynk
char auth[] = BLYNK_AUTH_TOKEN;

// Relay pins
const int relay1Pin = 5;  // GPIO5 - Connected to Blynk Virtual Pin V0
const int relay2Pin = 4;  // GPIO4 - Connected to Blynk Virtual Pin V1

// Timer for sending data to Blynk
BlynkTimer timer;

// Function to control relay 1 (handles active LOW logic)
void setRelay1(bool state) {
  if (state) {
    digitalWrite(relay1Pin, LOW);   // LOW = ON for active LOW relay
  } else {
    digitalWrite(relay1Pin, HIGH);  // HIGH = OFF for active LOW relay
  }
}

// Function to control relay 2 (handles active LOW logic)
void setRelay2(bool state) {
  if (state) {
    digitalWrite(relay2Pin, LOW);   // LOW = ON for active LOW relay
  } else {
    digitalWrite(relay2Pin, HIGH);  // HIGH = OFF for active LOW relay
  }
}

// This function is called when Blynk app widget writes value to Virtual Pin V0
BLYNK_WRITE(V0) {
  int value = param.asInt(); // Get value as integer (0 or 1)
  
  setRelay1(value);  // Use function that handles active LOW
  
  Serial.print("Relay 1 → ");
  Serial.print(value ? "ON" : "OFF");
  Serial.println(value ? " (GPIO LOW)" : " (GPIO HIGH)");
}

// This function is called when Blynk app widget writes value to Virtual Pin V1
BLYNK_WRITE(V1) {
  int value = param.asInt(); // Get value as integer (0 or 1)
  
  setRelay2(value);  // Use function that handles active LOW
  
  Serial.print("Relay 2 → ");
  Serial.print(value ? "ON" : "OFF");
  Serial.println(value ? " (GPIO LOW)" : " (GPIO HIGH)");
}

// This function sends relay states to Blynk
void sendRelayStatus() {
  // Read actual GPIO state and invert for active LOW
  int relay1State = !digitalRead(relay1Pin);  // Invert: LOW=1, HIGH=0
  int relay2State = !digitalRead(relay2Pin);  // Invert: LOW=1, HIGH=0
  
  Blynk.virtualWrite(V0, relay1State);
  Blynk.virtualWrite(V1, relay2State);
}

// Sync relay states when connected to Blynk
BLYNK_CONNECTED() {
  Serial.println("Connected to Blynk!");
  
  // Sync the state with Blynk server
  Blynk.syncVirtual(V0);
  Blynk.syncVirtual(V1);
  
  // Send initial states
  sendRelayStatus();
}

void setup() {
  Serial.begin(115200);
  delay(10);
  
  Serial.println();
  Serial.println("========================================");
  Serial.println("ESP32 Relay Control with Blynk IoT");
  Serial.println("Active LOW Relay Module");
  Serial.println("========================================");

  // Initialize relay pins as outputs
  pinMode(relay1Pin, OUTPUT);
  pinMode(relay2Pin, OUTPUT);
  
  // Set initial state (relays OFF)
  // For active LOW: HIGH = OFF
  setRelay1(false);  // OFF (GPIO will be HIGH)
  setRelay2(false);  // OFF (GPIO will be HIGH)
  
  Serial.println("Relays initialized - Both OFF");
  Serial.println("(Active LOW: GPIO HIGH = Relay OFF)");

  // Connect to Blynk
  Serial.print("Connecting to Blynk...");
  Blynk.begin(auth, ssid, pass);
  
  // Setup a timer to send relay status every 5 seconds (optional)
  timer.setInterval(5000L, sendRelayStatus);
  
  Serial.println("\n✓ Setup Complete!");
  Serial.println("========================================");
  Serial.println("Open Blynk app to control relays");
  Serial.println("Virtual Pin V0 -> Relay 1 (GPIO 5)");
  Serial.println("Virtual Pin V1 -> Relay 2 (GPIO 4)");
  Serial.println("\n⚡ Relay Logic:");
  Serial.println("GPIO LOW  = Relay ON  (Energized)");
  Serial.println("GPIO HIGH = Relay OFF (De-energized)");
  Serial.println("========================================\n");
}

void loop() {
  Blynk.run();
  timer.run();
}
