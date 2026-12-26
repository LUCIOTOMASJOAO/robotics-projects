# Obstacle-Avoiding Robot

An Arduino Uno robot that drives forward and steers around obstacles using an ultrasonic sensor mounted on a servo. Built in 2025 at Empoderando Moçambique (Beira, Mozambique) as the main project of our Arduino and robotics course.

## How it works

1. The robot drives forward.
2. When it detects an obstacle about 20 cm ahead, it stops.
3. The servo turns the sensor left and right to measure the free space.
4. The robot turns toward the side with more space and continues.

## Hardware

Arduino Uno, L298N motor driver, 2 DC motors, 1 servo, ultrasonic sensor, 7 V battery, switch and jumper wires.

## Author

Lúcio Tomás de Sousa João, Head of Robotics Department, Empoderando Moçambique.
