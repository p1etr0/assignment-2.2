#ifndef __LED_TASK__
#define __LED_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "components/Led.h"

class LedTask: public Task {
public:
    LedTask(Led* pLedOn, Led* pLedAlarm, Context* pContext, unsigned long blinkPeriod = 500);
    void tick();

private:
    enum LedState { OFF, ON, ALARM_ON, BLINK_ON, BLINK_OFF };
    LedState state;
    bool justEntered;
    unsigned long stateTimestamp;
    unsigned long blinkPeriod;
    
    void setState(LedState newState);
    bool checkAndSetJustEntered();
    unsigned long elapsedTimeInState();
    void syncStateWithContext();
    
    Context* pContext;
    Led* pLedOn;
    Led* pLedAlarm;
};

#endif
