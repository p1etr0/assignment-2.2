#ifndef __CONTROLLER_TASK__
#define __CONTROLLER_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "model/ControlCommands.h"

class ControllerTask : public Task {

public:
    ControllerTask(int D1, int D2, Context* pContext, ControlCommands* pControlCommands);
    void tick();

private:
    enum ControllerState { IDLE,WORKING,PRE_ALARM,ALARM };
    ControllerState state;
    bool justEntered;
    unsigned long stateTimestamp;
    
    void setState(ControllerState newState);
    bool checkAndSetJustEntered();
    unsigned long elapsedTimeInState();
    void evaluateDetections();
    void reset();

    Context* pContext;
    ControlCommands* pControlCommands;
    int D1;
    int D2;
    bool pre_alarm;
    bool alarm;
};


#endif