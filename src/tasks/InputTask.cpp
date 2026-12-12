#include "InputTask.h"
#include <Arduino.h>
#include "Config.h"

static ControlCommands* s_pControlCommands = nullptr;

static void wakeUpISR() {
    if (s_pControlCommands != nullptr) {
        s_pControlCommands->requestStart();
    }
    detachInterrupt(digitalPinToInterrupt(PIN_BTN_START));
}

InputTask::InputTask(
    Button* startButton, 
    Button* stopButton, 
    Button* resetButton, 
    ControlCommands* pControlCommands,
    Context* pContext
    ) {
    this->pStartButton = startButton;
    this->pStopButton = stopButton;
    this->pResetButton = resetButton;
    this->pContext = pContext;
    s_pControlCommands = pControlCommands;
    prevStopPressed = false;
    prevResetPressed = false;

    setState(IDLE);
}

void InputTask::tick() {
    switch (state) {
        case IDLE:
            if (this->checkAndSetJustEntered()) {
                attachInterrupt(digitalPinToInterrupt(PIN_BTN_START), wakeUpISR, RISING);
            }

            if (!pContext->isIdle()) {
                detachInterrupt(digitalPinToInterrupt(PIN_BTN_START));
                setState(READ);
            }
            break;
        case READ:
            if (this->checkAndSetJustEntered()) {
                prevStopPressed = false;
                prevResetPressed = false;
            }

            if (checkRisingEdge(pStopButton, prevStopPressed)) {
                s_pControlCommands->requestStop();
            }
            if (checkRisingEdge(pResetButton, prevResetPressed)) {
                s_pControlCommands->requestReset();
            }

            if (pContext->isIdle()) {
                setState(IDLE);
            }
            break;
    }
}

void InputTask::setState(InputState s) {
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

unsigned long InputTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool InputTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
        justEntered = false;
    }
    return bak;
}

bool InputTask::checkRisingEdge(Button* btn, bool& prevState) {
    bool isPressed = btn->isPressed();
    bool rising = isPressed && !prevState;
    prevState = isPressed;
    return rising;
}
