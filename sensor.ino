const int gasMarkPotPin = A1;  // Potentiometer for gas mark

void setup() {
  Serial.begin(9600);
}

void loop() {
  int potVal = analogRead(gasMarkPotPin);
  int gasMark = map(potVal, 0, 1023, 1, 9);  // Simulating gas mark based on potentiometer

  // Simulate temperature based on gas mark
  float setTemp = gasMark * 25.0 + 100;  // Simulated temperature based on gas mark
  
  // Send the data to the first Arduino
  Serial.print("TEMP:");
  Serial.print(setTemp);  // Simulated temperature
  Serial.print(",GAS:");
  Serial.print(gasMark);  // Current gas mark
  Serial.print(",COOK:");
  Serial.println("0");  // Still included for compatibility

  delay(1000);  // 1 second delay before updating again
}
