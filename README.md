
# ESP32 Obstacle Avoiding Robot

An autonomous obstacle-avoiding robot developed using an ESP32 microcontroller, ultrasonic sensor, servo motor, and motor driver.

The robot detects obstacles in front of it, scans the surrounding directions, compares distances, and selects a direction to avoid obstacles.

## Project Features

- Autonomous obstacle detection
- Ultrasonic distance measurement
- Servo-based left and right scanning
- Automatic direction selection
- Forward and backward movement
- Left and right turning
- PWM-based motor speed control

## Hardware Components

- ESP32 Development Board
- HC-SR04 Ultrasonic Sensor
- Servo Motor
- Motor Driver Module
- DC Gear Motors
- Robot Chassis
- Battery and power supply

## Pin Connections

| Component | ESP32 GPIO |
|---|---:|
| Motor IN1 | GPIO 4 |
| Motor IN2 | GPIO 13 |
| Motor IN3 | GPIO 17 |
| Motor IN4 | GPIO 19 |
| Motor ENA1 | GPIO 22 |
| Motor ENA2 | GPIO 23 |
| Ultrasonic TRIG | GPIO 33 |
| Ultrasonic ECHO | GPIO 34 |
| Servo Signal | GPIO 18 |

## Working Principle

1. The servo positions the ultrasonic sensor towards the front (90 degrees).
2. The ultrasonic sensor measures the front distance.
3. If the distance is greater than 20 cm, the robot moves forward.
4. If an obstacle is detected within 20 cm, the robot stops.
5. The servo rotates to 120 degrees to scan the left side.
6. The servo rotates to 40 degrees to scan the right side.
7. The robot measures and compares both distances.
8. It selects the direction with more available space.
9. If both sides are blocked, the robot moves backward before selecting a direction.

## Software and Technologies

- Embedded C++
- Arduino IDE
- ESP32
- PWM Motor Control
- Ultrasonic Distance Measurement

## Author

Developed as an ESP32-based embedded systems and robotics project.
