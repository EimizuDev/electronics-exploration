void setup() {
  Serial.begin(74880);
  Serial.println("Initialized!");
}

void loop() {
  Serial.println(analogRead(A0) * (5.0 / 1023.0));
}
