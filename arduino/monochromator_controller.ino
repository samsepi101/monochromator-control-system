#include <Stepper.h>

const int stepsPerRevolution = 200;

Stepper motor(stepsPerRevolution, 8, 9, 10, 11);

int currentPosition = 0;

void setup() {
  Serial.begin(9600);
  motor.setSpeed(60);
}

void loop() {

  if (Serial.available()) {

    String command = Serial.readStringUntil('\n');

    if (command.startsWith("SET")) {

      int wavelength = command.substring(4).toInt();

      int targetSteps = wavelength * 2;
      int moveSteps = targetSteps - currentPosition;

      motor.step(moveSteps);

      currentPosition = targetSteps;

      Serial.println("DONE");

    }

    if (command == "SCAN") {

      for (int wl = 400; wl <= 700; wl += 10) {

        int targetSteps = wl * 2;
        int moveSteps = targetSteps - currentPosition;

        motor.step(moveSteps);

        currentPosition = targetSteps;

        Serial.print("POS ");
        Serial.println(wl);

        delay(200);

      }

      Serial.println("SCAN_COMPLETE");
    }

    if (command == "STOP") {

      Serial.println("STOPPED");

    }

  }

}