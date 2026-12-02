
/*
  AUTOMATIC WATER LEVEL WARNING SYSTEM
  ESP8266 ESP-12E

  Components:
  - Water Level Sensor
  - Relay Module
  - Water Pump
  - Buzzer
  - Push Button
*/

// Pin configuration
#define WATER_SENSOR A0
#define RELAY_PIN D1
#define BUZZER_PIN D2
#define BUTTON_PIN D5

// Adjust after testing sensor readings
int waterThreshold = 700;

// Most relay modules are ACTIVE LOW
#define RELAY_ON LOW
#define RELAY_OFF HIGH

bool buzzerSilenced = false;

void setup() {

  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Initial state
  digitalWrite(RELAY_PIN, RELAY_OFF);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("ESP-12E Water Warning System Started!");
}

void loop() {

  // Read water level
  int waterLevel = analogRead(WATER_SENSOR);

  Serial.print("Water Level: ");
  Serial.println(waterLevel);

  // Read button
  bool buttonPressed =
      (digitalRead(BUTTON_PIN) == LOW);

  // Silence buzzer
  if (buttonPressed) {
    buzzerSilenced = true;
  }

  // High water level detected
  if (waterLevel >= waterThreshold) {

    // Activate pump
    digitalWrite(RELAY_PIN, RELAY_ON);

    // Activate buzzer
    if (!buzzerSilenced) {
      digitalWrite(BUZZER_PIN, HIGH);
    }

    Serial.println("WARNING: HIGH WATER LEVEL!");

  }

  else {

    // Normal water level
    digitalWrite(RELAY_PIN, RELAY_OFF);

    digitalWrite(BUZZER_PIN, LOW);

    buzzerSilenced = false;

    Serial.println("Water Level Normal");

  }

  delay(200);
}
