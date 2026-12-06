#include <Arduino.h>
#include <Stepper.h>

const int stepsPerRevolution = 2048;

#define IN1 9
#define IN2 8
#define IN3 7
#define IN4 44

Stepper myStepper(stepsPerRevolution, IN1, IN3, IN2, IN4);

int dist = 38; //mm of movement
float diameter = 16.4; //mm diameter of drive
int steps = dist/(diameter*3.14159) * stepsPerRevolution;

int settling = 100; //ms of settling time before OK is given to scanner for next scan

void setup() {
    Serial.begin(9600);
    myStepper.setSpeed(10);
}

void loop() {
    
    if (Serial.available()) {
        String command = Serial.readString();
        command.trim();

        if (command == "PING") {
            Serial.println("PONG");
        }
        else if (command == "ADVANCE") {
            myStepper.step(steps);
            delay(100);
            Serial.println("OK");
        }
    }
}