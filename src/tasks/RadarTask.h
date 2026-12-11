#ifndef __RaDAR_TASK__
#define __RaDAR_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "components/ServoMotor.h"
#include "components/Sonar.h"
#include "components/Potentiometer.h"
#include "components/TemperatureSensor.h"

class RadarTask : public Task {
public:
    RadarTask(unsigned long S1, unsigned long S2, Potentiometer* pot, TemperatureSensor* temp, Sonar* sonar, ServoMotor* servo, Context* context);
    void tick();

private:
    enum RadarState { IDLE, MOVING, DETECTING, MANUAL };
    RadarState state;
    bool justEntered;
    unsigned long stateTimestamp;

    void setState(RadarState newState);
    bool checkAndSetJustEntered();
    unsigned long elapsedTimeInState();
    void reset();
    void detect();
    void move();
    void increaseSector();

    unsigned long step;
    unsigned long s1;
    unsigned long s2;
    int currentSector;
    int nSectors;
    int direction; // 1 for clockwise, -1 for counter-clockwise
    int speed;
    int lastManualAngle;

    Potentiometer* potentiometer;
    TemperatureSensor* temperatureSensor;
    Sonar* pSonar;
    ServoMotor* servoMotor;
    Context* pContext;



};
#endif