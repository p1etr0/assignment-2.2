#include "Arduino.h"

#include "Config.h"
#include "kernel/Scheduler.h"
#include "model/Context.h"
#include "model/ControlCommands.h"

#include "components/ButtonImpl.h"
#include "components/Led.h"
#include "components/Potentiometer.h"
#include "components/TemperatureSensor.h"
#include "components/Sonar.h"
#include "components/ServoMotor.h"

#include "tasks/InputTask.h"
#include "tasks/RadarTask.h"
#include "tasks/ControllerTask.h"
#include "tasks/LedTask.h"

Scheduler sched;

Context* context;
ControlCommands* controlCommands;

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

    Serial.begin(9600);

    context = new Context(N_SECTORS);
    controlCommands = new ControlCommands();

    Button* startButton = new ButtonImpl(PIN_BTN_START);
    Button* stopButton = new ButtonImpl(PIN_BTN_STOP);
    Button* resetButton = new ButtonImpl(PIN_BTN_RESET);
    Led* ledOn = new Led(PIN_LED_ON);
    Led* ledAlarm = new Led(PIN_LED_ALARM);
    Potentiometer* potentiometer = new Potentiometer(PIN_POT);
    TemperatureSensor* temperatureSensor = new TemperatureSensor(PIN_TEMP);
    Sonar* sonar = new Sonar(PIN_TRIG, PIN_ECHO);
    ServoMotor* servoMotor = new ServoMotor(PIN_SERVO);

    sched.init(BASE_PERIOD);

    Task* inputTask = new InputTask(startButton, stopButton, resetButton, controlCommands, context);
    inputTask->init(BASE_PERIOD);

    Task* radarTask = new RadarTask(SPEED_NORMAL_MS, SPEED_PRE_ALARM_MS, potentiometer, temperatureSensor, sonar, servoMotor, context);
    radarTask->init(BASE_PERIOD);

    Task* controllerTask = new ControllerTask(DIST_ALARM, DIST_PRE_ALARM, context, controlCommands);
    controllerTask->init(BASE_PERIOD);

    Task* ledTask = new LedTask(ledOn, ledAlarm, context, ALARM_BLINK_MS);
    ledTask->init(BASE_PERIOD);

    sched.addTask(inputTask);
    sched.addTask(radarTask);
    sched.addTask(controllerTask);
    sched.addTask(ledTask);
}

void loop() {
    sched.schedule();
}
