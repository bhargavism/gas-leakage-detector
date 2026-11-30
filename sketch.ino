// Gas Leakage Detector - educational simulation, not a safety device.
const int sensorPin = A0;
const int greenLED = 7;
const int redLED = 8;
const int buzzer = 9;
const int threshold = 400;  // Demo ADC counts, NOT a gas concentration.

void setup() {
  pinMode(sensorPin, INPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int sensorValue = analogRead(sensorPin);
  bool warning = sensorValue >= threshold;

  digitalWrite(greenLED, warning ? LOW : HIGH);
  digitalWrite(redLED, warning ? HIGH : LOW);

  if (warning) {
    tone(buzzer, 1000);
  } else {
    noTone(buzzer);
  }

  Serial.print("Sensor Value: ");
  Serial.print(sensorValue);
  Serial.print(" | ");
  Serial.println(warning ? "WARNING" : "NORMAL");
  delay(500);
}
