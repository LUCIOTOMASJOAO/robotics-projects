# Obstacle-Avoiding Robot (4WD)

A 4WD Arduino robot that drives forward and steers around obstacles using an ultrasonic sensor mounted on a servo. I built it together with a learner in our Arduino and robotics course at Empoderando Moçambique (Beira, Mozambique). I wrote the wiring guide and the code.

## How it works

1. The robot drives forward and reads the distance ahead every 100 ms.
2. When an obstacle is closer than 15 cm, it stops and reverses briefly.
3. The servo turns the sensor to the left (150°) and to the right (30°) and measures the free distance on each side.
4. The robot turns toward the side with more space, the sensor returns to the center, and it continues.
5. The built-in LED lights up while an obstacle is detected.

## Hardware

- Arduino Uno
- L293D motor driver chip on a breadboard
- 4 DC motors (two per side, wired in parallel)
- HC-SR04 ultrasonic sensor mounted on a micro servo (SG90)
- Separate battery for the motors, 100 nF capacitor, jumper wires

## What went wrong, and what we learned

In one of our builds we powered the Arduino from an 11 V supply on the VIN pin. The Uno accepts up to 12 V there, so we expected it to work, but the board burned out. The onboard regulator turns the extra voltage into heat, and with Mozambique's high temperatures it overheated. We learned to stay well below the maximum rated voltage and to power the motors from a separate battery.

Another lesson: the Servo library uses Timer1, which disables PWM on pins 9 and 10 of the Uno, so we moved the motor speed pins to D6 and D3.

## Earlier version

My first version was a 2WD robot with an L298N driver and two DC motors, built in our robotics lab. It follows the same idea and stops at about 20 cm.

## Photos and videos

This folder contains photos and short videos of both robots:

- **4WD robot (built with a learner):** the files named "WhatsApp Image" and "WhatsApp Video" show the build and the robot being tested.
- **2WD robot (first version):** the files `2wd1` to `2wd6` are photos and `2wd7` and `2wd8` are videos of the build and tests.

## Author

Lúcio Tomás de Sousa João, Head of Robotics Department, Empoderando Moçambique.
