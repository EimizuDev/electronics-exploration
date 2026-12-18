volatile unsigned long previousRise = 0;
volatile unsigned long latestMicroPeriod = 0;
volatile bool receivedPulse = false;

void setup() {
  Serial.begin(74880);
  attachInterrupt(digitalPinToInterrupt(2), onPulse, RISING);
}

void loop() {
  noInterrupts();

  if (receivedPulse && latestMicroPeriod > 0) {
    unsigned long frequency = 1000000 / latestMicroPeriod;

    if (frequency > 760) {
      Serial.println("ALERT: HIGH FREQUENCY");
      digitalWrite(12, HIGH);
    } else {
      digitalWrite(12, LOW);
    }

    Serial.print(frequency);
    Serial.println(" Hz");

    receivedPulse = false;
  }

  interrupts();
}

void onPulse() {
  unsigned long now = micros();

  unsigned long deltat = now - previousRise;

  latestMicroPeriod = deltat;
  previousRise = now;
  receivedPulse = true;
}
