#include <SoftwareSerial.h>
// Software Serial for Bluetooth (RX, TX)
SoftwareSerial BTSerial(10, 11); // RX=10, TX=11
// Flex sensor pins
const int flexPin1 = A0;
const int flexPin2 = A1;
const int flexPin3 = A2;
const int flexPin4 = A3;
void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);
  Serial.println("Transmitter Arduino - Flex Sensor Commands");
  Serial.println("A0 > 900 = F | A1 > 900 = B | A2 > 1000 = L | A3 > 820 = R | Else = S");
  Serial.println("----------------------------------------");
  
  // Initialize Bluetooth Serial
  BTSerial.begin(9600);
  
  pinMode(flexPin1, INPUT);
  pinMode(flexPin2, INPUT);
  pinMode(flexPin3, INPUT);
  pinMode(flexPin4, INPUT);
  
  delay(1000);
}
void loop() {
  // Read flex sensor values (0-1023)
  int flex1 = analogRead(flexPin1);
  int flex2 = analogRead(flexPin2);
  int flex3 = analogRead(flexPin3);
  int flex4 = analogRead(flexPin4);
  
  // Determine which command to send based on thresholds
  char command = 'S'; // Default command
  
  if (flex1 > 900) {
    command = 'F';
  } else if (flex2 > 900) {
    command = 'B';
  } else if (flex3 > 1000) {
    command = 'L';
  } else if (flex4 > 820) {
    command = 'R';
  }
  
  // Send single character via Bluetooth
  BTSerial.print(command);
  
  // Print to Serial Monitor for debugging
  Serial.print("Sensors: [");
  Serial.print(flex1);
  Serial.print(", ");
  Serial.print(flex2);
  Serial.print(", ");
  Serial.print(flex3);
  Serial.print(", ");
  Serial.print(flex4);
  Serial.print("] -> Command: ");
  Serial.println(command);
  
  // Send data every 100ms
  delay(100);
}