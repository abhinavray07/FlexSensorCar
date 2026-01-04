# Flex Sensor Controlled Car 🚗🤚

A gesture-controlled robotic car that responds to hand movements through a wearable glove equipped with flex sensors. The system uses wireless Bluetooth communication between the glove and car for intuitive, hands-free vehicle control.

## Overview

This project demonstrates the integration of flex sensors, Arduino microcontrollers, Bluetooth communication, and motor control systems to create an innovative gesture-based vehicle interface. By detecting finger bending patterns, users can control car movements through natural hand gestures.

## Team

**CircuitryX Team:**
- **Abhinav Ray** - Car circuit design, hardware setup, Arduino programming, PCB soldering
- **Sahej Goyal** - Glove design, flex sensor circuit, PCB design
- **Harshik Jain** - Flex sensor circuit, Bluetooth module connectivity, PCB design

## Project Components

### Hardware
- **2x Arduino Uno** - One for glove (transmitter), one for car (receiver)
- **4x Flex Sensors** - Attached to fingers for gesture detection
- **2x HC-05/HC-06 Bluetooth Modules** - Wireless communication (master-slave setup)
- **L298N Motor Driver** - Controls DC motors with PWM
- **DC Motors** - Vehicle propulsion
- **Custom PCB** - Clean circuit implementation
- **Wearable Glove** - Flex sensor mounting platform
- **Chassis** - Structural base for car assembly
- **Power Supply** - Batteries for both glove and car systems

### Software
- Arduino IDE
- Custom firmware for gesture recognition
- Motor control algorithms
- Bluetooth communication protocol

## How It Works

### Gesture Control System

1. **Flex Sensors** detect finger bending on the glove
2. **Transmitter Arduino** reads analog values from 4 flex sensors
3. **Gesture Recognition** maps sensor readings to commands:
   - **Finger 1 bent** (A0 > 900) → Forward (`F`)
   - **Finger 2 bent** (A1 > 900) → Backward (`B`)
   - **Finger 3 bent** (A2 > 1000) → Left (`L`)
   - **Finger 4 bent** (A3 > 820) → Right (`R`)
   - **No fingers bent** → Stop (`S`)
4. **Bluetooth Module** transmits command wirelessly
5. **Receiver Arduino** processes command
6. **Motor Driver** executes corresponding car movement

### Master-Slave Bluetooth Configuration
- Glove Arduino (Master) continuously sends commands
- Car Arduino (Slave) receives and executes commands
- 100ms polling rate for responsive control

## Circuit Design

### Glove Circuit (Transmitter)
```
Arduino Uno (Transmitter)
├── A0-A3: Flex Sensors (with voltage dividers)
├── Pin 10: Bluetooth RX
├── Pin 11: Bluetooth TX
└── 5V/GND: Power distribution
```

### Car Circuit (Receiver)
```
Arduino Uno (Receiver)
├── Pin 10: Bluetooth RX
├── Pin 11: Bluetooth TX
├── Pins 5,6,8,9: L298N Motor Driver (PWM + Direction)
└── L298N: Connected to DC motors
```

## Project Structure

```
Flex-Sensor-Car/
├── glove/
│   └── glove.ino              # Transmitter Arduino code
├── car/
│   └── car.ino                # Receiver Arduino code
├── docs/
│   └── Flex_Sensor_Car.pdf    # Project presentation/documentation
├── media/
│   ├── demo.mp4               # Video demonstration
│   └── hardware.jpg           # Project photos
├── README.md
└── .gitignore
```

## Setup Instructions

### 1. Hardware Assembly

**Glove Setup:**
1. Attach flex sensors to glove fingers
2. Connect sensors to Arduino analog pins (A0-A3) with 10kΩ pull-down resistors
3. Wire Bluetooth module to pins 10 (RX) and 11 (TX)
4. Solder components on PCB for durability
5. Power with 9V battery or USB

**Car Setup:**
1. Mount Arduino and motor driver on chassis
2. Connect L298N inputs to Arduino pins 5, 6, 8, 9
3. Wire motors to L298N outputs
4. Connect Bluetooth module to pins 10 (RX) and 11 (TX)
5. Configure Bluetooth as slave device
6. Power system with appropriate battery pack

### 2. Software Upload

**Upload Glove Code:**
```bash
# Open glove/glove.ino in Arduino IDE
# Select: Tools > Board > Arduino Uno
# Select: Tools > Port > [Your COM Port]
# Click Upload
```

**Upload Car Code:**
```bash
# Open car/car.ino in Arduino IDE
# Select: Tools > Board > Arduino Uno
# Select: Tools > Port > [Your COM Port]
# Click Upload
```

### 3. Bluetooth Configuration

1. **Pair Bluetooth modules** before uploading code
2. **Set one as Master** (glove), one as Slave (car)
3. **Configure baud rate** to 9600 for both modules
4. **Test connection** using Serial Monitor

### 4. Calibration

Fine-tune flex sensor thresholds in `glove.ino`:
```cpp
if (flex1 > 900)  // Adjust based on your sensor readings
```

Test and adjust the `Speed` variable in `car.ino` for optimal performance:
```cpp
int Speed = 150;  // Range: 0-255
```

## Key Features

- ✅ **Wireless Control**: Bluetooth communication up to 10 meters
- ✅ **Gesture Recognition**: 4 distinct finger gestures + stop command
- ✅ **Real-time Response**: 100ms polling for immediate feedback
- ✅ **Modular Design**: Separate transmitter and receiver systems
- ✅ **PWM Motor Control**: Adjustable speed settings
- ✅ **PCB Implementation**: Professional circuit layout

## Technical Specifications

| Component | Specification |
|-----------|--------------|
| Microcontroller | Arduino Uno (ATmega328P) |
| Communication | Bluetooth 2.0 (HC-05/HC-06) |
| Range | ~10 meters (line of sight) |
| Sensors | 4x Flex Sensors (2.2" or 4.5") |
| Motor Driver | L298N Dual H-Bridge |
| Operating Voltage | 5V (Logic), 7-12V (Motors) |
| Response Time | ~100ms |

## Challenges & Solutions

### Challenge 1: Sensor Calibration
**Problem**: Flex sensors have variable resistance based on manufacturing
**Solution**: Implemented adjustable thresholds and real-time Serial Monitor feedback for calibration

### Challenge 2: Bluetooth Reliability
**Problem**: Signal interference and packet loss
**Solution**: Master-slave configuration with consistent polling rate

### Challenge 3: Power Management
**Problem**: Battery depletion during extended use
**Solution**: Optimized code efficiency, documented power requirements

### Challenge 4: PCB Soldering
**Problem**: Delicate flex sensors easily damaged
**Solution**: Careful handling, strain relief, and testing at each stage

## Limitations

- **Range**: Limited to Bluetooth range (~10 meters)
- **Sensor Fragility**: Flex sensors can be damaged by excessive bending
- **Power Consumption**: Requires frequent battery replacement/recharging
- **Single User**: One glove controls one car

## Future Enhancements

- [ ] Add speed control through gesture intensity
- [ ] Implement multiple gesture combinations
- [ ] Integrate accelerometer for tilt-based control
- [ ] Add obstacle detection sensors
- [ ] Develop mobile app interface
- [ ] Extend range using RF modules
- [ ] Create rechargeable power system
- [ ] Support multiple car control from one glove

## Applications

- **Accessibility**: Hands-free control for users with mobility limitations
- **Education**: Learning platform for gesture-based interfaces
- **Robotics**: Foundation for advanced drone/robot control systems
- **Entertainment**: Interactive RC car experiences
- **Research**: Gesture recognition and HCI studies

## Technologies Used

- **Hardware**: Arduino Uno, Flex Sensors, Bluetooth Modules, L298N Motor Driver
- **Software**: Arduino IDE, C/C++ (Arduino)
- **Communication**: Bluetooth Serial Protocol
- **Control Systems**: PWM, Digital I/O

## Course Context

Developed as an **Electronics Project** during Semester 1 at IIIT Hyderabad, demonstrating:
- Circuit design and PCB fabrication
- Microcontroller programming
- Wireless communication protocols
- Sensor integration and calibration
- Hardware-software integration
- Team collaboration and project management

---

**Team**: CircuitryX  
**Institution**: International Institute of Information Technology, Hyderabad  
**Course**: Electronics Project (Semester 1, 2024)  
**Team Members**: Abhinav Ray, Sahej Goyal, Harshik Jain