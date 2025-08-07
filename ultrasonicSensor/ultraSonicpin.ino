#define TRIG_PIN 8  // Trigger Pin
#define ECHO_PIN 7 // Echo Pin

void setup() {
  Serial.begin(9600);      // Start serial communication
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH); // Measure time in microseconds
  float distance = duration * 0.034 / 2;   // Convert to cm (speed of sound = 0.034 cm/µs)

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500); // Wait before next measurement
}
