#include <Stepper.h>

const int stepsPerRevolution = 2048;

#define IN1 19
#define IN2 18
#define IN3 5
#define IN4 17

Stepper myStepper(stepsPerRevolution, IN1, IN3, IN2, IN4);

int dist = 38; //mm of movement
float diameter = 7; //mm diameter of drive

int steps = dist/diameter * stepsPerRevolution;

int settling = 100; //ms of settling time before OK is given to scanner for next scan

myStepper.setSpeed(5);

void setup() {
    Serial.begin(9600);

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