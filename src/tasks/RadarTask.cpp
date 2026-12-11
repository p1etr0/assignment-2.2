#include "RadarTask.h"
#include <Arduino.h>

RadarTask::RadarTask(
    unsigned long S1, 
    unsigned long S2, 
    Potentiometer* pot, 
    TemperatureSensor* temp, 
    Sonar* sonar, 
    ServoMotor* servo, 
    Context* context
) {
    // Initialize components needed
    servoMotor = servo;
    potentiometer = pot;
    temperatureSensor = temp;
    pContext = context;
    pSonar = sonar;

    s1 = S1;
    s2 = S2;
    nSectors = pContext->getNSectors();
    step = (nSectors > 1) ? 180 / (nSectors - 1) : 0; // Calculate step size based on number of sectors

    reset();
    setState(IDLE);
}

void RadarTask::tick() {
    switch (state) {
        case IDLE:
            if (this->checkAndSetJustEntered()) {
                if (servoMotor->isOn()) {
                    servoMotor->off();
                }
                reset();
            }

            if (pContext->isWorking()) {
                setState(MOVING);
            }
            break;
        case MOVING:
            if (this->checkAndSetJustEntered()) {
                if (!servoMotor->isOn()) {
                    servoMotor->on();
                }
                move();
            }
            
            if (pContext->isWorking()) {
                speed = s1;
            } else if (pContext->isPreAlarm()) {
                speed = s2;
            }

            if (pContext->isIdle()) {
                setState(IDLE);
            } else if (pContext->isAlarm()) {
                setState(MANUAL);
            } else if (this->elapsedTimeInState() >= speed) {
                setState(DETECTING);
            }

            break;
        case DETECTING:

            if (this->checkAndSetJustEntered()) {
                detect();
                increaseSector();
            } else if (pContext->isIdle()) {
                setState(IDLE);
            } else if (pContext->isAlarm()) {
                setState(MANUAL);
            } else {
                setState(MOVING);
            }

            break;
        case MANUAL:
            if (this->checkAndSetJustEntered()) {
                if (!servoMotor->isOn()) {
                    servoMotor->on();
                }
                lastManualAngle = -1;
            }

            potentiometer->sync();
            {
                int newAngle = (int)(potentiometer->getValue() * 180.0f);
                if (lastManualAngle == -1 || abs(newAngle - lastManualAngle) >= 2) {
                    servoMotor->setPosition(newAngle);
                    lastManualAngle = newAngle;
                }
            }
            
            if (pContext->isIdle()) {
                //reset(); //una duplicazioe
                setState(IDLE);
            } else if (pContext->isWorking()) {
                reset();
                setState(MOVING);
            }
            break;
    }
}

void RadarTask::move() {
    int newPosition = currentSector * step;
    servoMotor->setPosition(newPosition);
}

void RadarTask::detect() {
    pSonar->setTemperature(temperatureSensor->getTemperature());
    float distance = pSonar->getDistance();
    pContext->setDetection(distance, currentSector);
}

void RadarTask::increaseSector() {
    if (nSectors <= 1) {
        return;
    }
    if (currentSector >= nSectors - 1) {
        direction = -1;
    } else if (currentSector <= 0) {
        direction = 1;
    }
    currentSector += direction;
}

void RadarTask::setState(RadarState s) {
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

unsigned long RadarTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool RadarTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}

void RadarTask::reset() {
    currentSector = 0;
    direction = 1;
    speed = 0;
    lastManualAngle = -1;
}

