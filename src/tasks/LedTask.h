#ifndef __LED_TASK__
#define __LED_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "components/Led.h"

class LedTask: public Task {
public:
    LedTask(Led* pLedOn,Led* pLedAlarm ,Context* pContext);
    void tick();

private:
    enum { ON, OFF };
    
    Context* pContext;
    Led* pLedOn;
    Led* pLedAlarm;
};

#endif
