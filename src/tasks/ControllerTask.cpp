#include "ControllerTask.h"
#include <Arduino.h>
#include "components/Sonar.h"
#include <avr/sleep.h>



ControllerTask::ControllerTask(int D1, int D2, Context* pContext, ControlCommands* pControlCommands) {
    this->D1 = D1;
    this->D2 = D2;
    this->pContext = pContext;
    this->pControlCommands = pControlCommands;
    
    reset();
    setState(IDLE);
}

void ControllerTask::tick() {
    switch (state) {
        case IDLE:
            if (this->checkAndSetJustEntered()) {
                pContext->setIdle();
                reset();
            }

            if (pControlCommands->consumeStart()) {
                setState(WORKING);
            } else if (elapsedTimeInState() > 500) {
                Serial.flush();
                set_sleep_mode(SLEEP_MODE_PWR_DOWN);
                sleep_enable();
                sleep_mode();
                sleep_disable();
                if (pControlCommands->consumeStart()) {
                    setState(WORKING);
                }
            }
            break;
        case WORKING:
            if (this->checkAndSetJustEntered()) {
                pContext->setWorking();
            
            }

            evaluateDetections();

            if (pControlCommands->consumeStop()) {
                setState(IDLE);
            } else if (alarm) {
                setState(ALARM);
            } else if (pre_alarm) {
                setState(PRE_ALARM);
            }
            break;
        case PRE_ALARM:
            if (this->checkAndSetJustEntered()) {
                pContext->setPreAlarm();
            
            }

            evaluateDetections();

            if (pControlCommands->consumeStop()) { //non so se vuole STOP da specifiche
                setState(IDLE);
            } else if (alarm) {
                setState(ALARM);
            } else if (!pre_alarm) {
                setState(WORKING);
            }
            break;
        case ALARM:
            if (this->checkAndSetJustEntered()) {
                pContext->setAlarm();
            
            }

            if (pControlCommands->consumeReset()) {
                reset();
                setState(WORKING);
            } else if (pControlCommands->consumeStop()) { //non so se vuole STOP da specifiche
                setState(IDLE);
            }
            break;
    }
}

void ControllerTask::evaluateDetections() {
    alarm = false;
    pre_alarm = false;
    for (int i = 0; i < pContext->getNSectors(); i++)
    {
        float detection = pContext->getDetection(i);

        if (detection == NO_OBJ_DETECTED || detection < 0) continue;

        if (detection >= D1 && detection <= D2 ) {
            pre_alarm = true;
        } else if (detection < D1) {
            alarm = true;
            return;
        }
    }
    
}

void ControllerTask::setState(ControllerState s) {
    state = s;
    stateTimestamp = millis();
    justEntered = true;
    pControlCommands->clear(); //pulisco comandi accodati ...
}

unsigned long ControllerTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool ControllerTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}

void ControllerTask::reset() {
    pre_alarm = false;
    alarm = false;
    pContext->resetDetections();
    pControlCommands->clear();
}