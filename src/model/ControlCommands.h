#ifndef __CONTROL_COMMANDS__
#define __CONTROL_COMMANDS__

class ControlCommands {
public:
    ControlCommands();
    void requestStart(); //farla volatile x quando implemento deep sleep
    void requestStop();
    void requestReset();

    bool consumeStart();
    bool consumeStop();
    bool consumeReset();

    void clear();

private:

    volatile bool startRequested;
    bool stopRequested;
    bool resetRequested;

};

#endif