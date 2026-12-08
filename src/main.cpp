#include "Arduino.h"

#include "Config.h"

//#include "Context.h

#include "kernel/Scheduler.h"

// #include "tasks/SweepTask.h"
// #include "tasks/LedControlTask.h"
// #include "tasks/SenseDistanceTask.h"




//Context& context = Context::getInstance();

Scheduler sched;

// LedControlTask* ledControlTask;
// SweepTask* sweepTask;
// SenseDistanceTask* senseDistanceTask;

// void resetAction() {
//     if (context.isAlarm()){
//         context.setWorking();
//     }
// }

// void startStopActions() {
//     if (context.isIdle()) {
//         context.setWorking();
//     } else if (context.isWorking()) {
//         context.setIdle();
//     }
// }

void setup() {
    pinMode(PIN_TEMP, INPUT);
    pinMode(PIN_BTN_START, INPUT);
    pinMode(PIN_BTN_STOP, INPUT);
    pinMode(PIN_BTN_RESET, INPUT);
    pinMode(PIN_LED_ON, OUTPUT);
    pinMode(PIN_LED_ALARM, OUTPUT);

    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);
    
    pinMode(PIN_POT, INPUT);

    // attachInterrupt(digitalPinToInterrupt(RESET), resetAction, RISING);
    // attachInterrupt(digitalPinToInterrupt(START_STOP), startStopActions, RISING);

    // Serial.begin(9600);

    sched.init(100);

    // sweepTask = new SweepTask(MOTOR, POT);
    // sweepTask->init(1000);

    // ledControlTask = new LedControlTask(RED_LED, GREEN_LED);
    // ledControlTask->init(30000);

    // senseDistanceTask = new SenseDistanceTask(TRIG, ECHO, TEMP);
    // senseDistanceTask->init(100);

    // sched->addTask(ledControlTask);
    // sched->addTask(sweepTask);
    // sched->addTask(senseDistanceTask);
}

void loop() {
    sched.schedule();
}

