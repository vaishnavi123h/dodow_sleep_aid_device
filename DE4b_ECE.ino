#include <SD.h>
#include <TMRpcm.h>

#define SD_ChipSelectPin 4  // Pin for SD card module (D4)
#define SpeakerPin 10       // PWM pin for audio output

TMRpcm audio;

#define BUZZER_PIN 9        // Digital pin for the buzzer
#define VOLTAGE_PIN A0      // Analog pin for reading battery voltage

// Voltage Divider Resistor Values
const float R1 = 100000.0;  // Resistor 1 value in ohms
const float R2 = 47000.0;   // Resistor 2 value in ohms

// Battery and ADC Specifications
const float VREF = 5.0;     // Reference voltage (adjust if using 3.3V system)
const float MAX_BATTERY_VOLTAGE = 4.2;  // Max Li-ion battery voltage
const float MIN_BATTERY_VOLTAGE = 3.0;  // Min Li-ion battery voltage (safe limit)

// Threshold for buzzer (20% of battery capacity)
const float LOW_BATTERY_THRESHOLD = 
    (MAX_BATTERY_VOLTAGE - MIN_BATTERY_VOLTAGE) * 0.2 + MIN_BATTERY_VOLTAGE;

const int ledPin = 6;       // Use a PWM-capable pin
const int totalDuration = 10000; 
const int increaseDuration = totalDuration * 0.6;  // 60% of the time
const int decreaseDuration = totalDuration * 0.4;  // 40% of the time
 // Read battery voltage
void checkBattery() {
  
  int adcValue = analogRead(VOLTAGE_PIN);
  float batteryVoltage = (adcValue / 1023.0) * VREF * ((R1 + R2) / R2);

  
  Serial.print("Battery Voltage: ");
  Serial.println(batteryVoltage);

  // if the battery is low
  if (batteryVoltage <= LOW_BATTERY_THRESHOLD) {
    digitalWrite(BUZZER_PIN, HIGH);  // Turn on buzzer
    Serial.println("Low Battery! Buzzer ON");
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // Turn off buzzer
    Serial.println("Battery OK. Buzzer OFF");
  }
}

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(SpeakerPin, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);  
  Serial.begin(9600);

  // Initialize SD card
  if (!SD.begin(SD_ChipSelectPin)) {
    Serial.println("SD card initialization failed!");
    while (true);  // Stop execution if SD card fails
  }
  Serial.println("SD card initialized.");

  // audio playback
  audio.speakerPin = SpeakerPin;

  // audio file at max volume
  if (SD.exists("test.wav")) {
    audio.setVolume(0);  // 0 is max volume, 7 is min volume
    audio.play("test.wav");
    Serial.println("Playing audio...");
  } else {
    Serial.println("Audio file not found!");
  }
}

void loop() {
  checkBattery();  // check the battery 

  //  increase- brightness
  int increaseStepDelay = increaseDuration / 255.0;
  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(ledPin, brightness);
    delay(increaseStepDelay);
  }

  // decrease- brightness
  int decreaseStepDelay = decreaseDuration / 255.0;
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(ledPin, brightness);
    delay(decreaseStepDelay);
  }
}
