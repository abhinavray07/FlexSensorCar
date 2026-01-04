#include <SoftwareSerial.h>

SoftwareSerial bluetooth(10, 11); // RX=10, TX=11

// L298n Motor Driver pins
#define in1 9
#define in2 8
#define in3 6
#define in4 5

int command;
int Speed = 150; // 0 - 255. Adjust for desired speed.

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  bluetooth.begin(9600); // Start Bluetooth communication
  Serial.begin(9600);    // For debugging via USB Serial Monitor
  
  Serial.println("Car Ready - Waiting for commands...");
}

void loop() {
  if (bluetooth.available() > 0) {
    command = bluetooth.read();
    
    // Display received command on Serial Monitor
    Serial.print("Command Received: ");
    Serial.println((char)command);
    
    switch (command) {
      case 'F':
        forward();
        break;
      case 'B':
        back();
        break;
      case 'L':
        left();
        break;
      case 'R':
        right();
        break;
      case 'S':
        Stop();
        break;
      default:
        Serial.println("Unknown command!");
        break;
    }
  }
}

void forward() {
  analogWrite(in1, Speed);
  analogWrite(in2, 0);
  analogWrite(in3, Speed);
  analogWrite(in4, 0);
}

void back() {
  analogWrite(in1, 0);
  analogWrite(in2, Speed);
  analogWrite(in3, 0);
  analogWrite(in4, Speed);
}

void left() {
  analogWrite(in1, 0);
  analogWrite(in2, Speed);
  analogWrite(in3, Speed);
  analogWrite(in4, 0);
}

void right() {
  analogWrite(in1, Speed);
  analogWrite(in2, 0);
  analogWrite(in3, 0);
  analogWrite(in4, Speed);
}

void Stop() {
  analogWrite(in1, 0);
  analogWrite(in2, 0);
  analogWrite(in3, 0);
  analogWrite(in4, 0);
}