#ifndef __INPUT_TASK__
#define __INPUT_TASK__

#include "kernel/Task.h"
#include "model/ControlCommands.h"
#include "components/Button.h"
#include "model/Context.h"

class InputTask: public Task { 
public:
    InputTask(Button* startButton, Button* stopButton, Button* resetButton, ControlCommands* pControlCommands, Context* pContext);
    void tick();

private:
    enum InputState { IDLE,READ };
    InputState state;
    bool justEntered;
    unsigned long stateTimestamp;
    
    void setState(InputState newState);
    bool checkAndSetJustEntered();
    unsigned long elapsedTimeInState();
    bool checkRisingEdge(Button* btn, bool& prevState);

    bool prevStopPressed;
    bool prevResetPressed;

    Button* pStartButton;
    Button* pStopButton;
    Button* pResetButton;
    Context* pContext;

};

#endif