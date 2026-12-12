#include "LedTask.h"
#include <Arduino.h>

LedTask::LedTask(Led* pLedOn, Led* pLedAlarm, Context* pContext, unsigned long blinkPeriod) {
    this->pLedOn = pLedOn;
    this->pLedAlarm = pLedAlarm;
    this->pContext = pContext;
    this->blinkPeriod = blinkPeriod;

    setState(OFF);
}

void LedTask::tick() {
    syncStateWithContext();

    switch (state) {
        case OFF:
            if (checkAndSetJustEntered()) {
                pLedOn->switchOff();
                pLedAlarm->switchOff();
            }
            break;
        case ON:
            if (checkAndSetJustEntered()) {
                pLedOn->switchOn();
                pLedAlarm->switchOff();
            }
            break;
        case ALARM_ON:
            if (checkAndSetJustEntered()) {
                pLedOn->switchOn();
                pLedAlarm->switchOn();
            }
            break;
        case BLINK_ON:
            if (checkAndSetJustEntered()) {
                pLedOn->switchOn();
                pLedAlarm->switchOn();
            }
            if (elapsedTimeInState() >= blinkPeriod) {
                setState(BLINK_OFF);
            }
            break;
        case BLINK_OFF:
            if (checkAndSetJustEntered()) {
                pLedOn->switchOn();
                pLedAlarm->switchOff();
            }
            if (elapsedTimeInState() >= blinkPeriod) {
                setState(BLINK_ON);
            }
            break;
    }
}

void LedTask::syncStateWithContext() {
    if (pContext->isIdle() && state != OFF) {
        setState(OFF);
    } else if (pContext->isWorking() && state != ON) {
        setState(ON);
    } else if (pContext->isPreAlarm() && state != ALARM_ON) {
        setState(ALARM_ON);
    } else if (pContext->isAlarm() && state != BLINK_ON && state != BLINK_OFF) {
        setState(BLINK_ON);
    }
}

void LedTask::setState(LedState s) {
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

unsigned long LedTask::elapsedTimeInState() {
    return millis() - stateTimestamp;
}

bool LedTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}