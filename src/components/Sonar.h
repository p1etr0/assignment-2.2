#ifndef __SONAR__
#define __SONAR__

#define NO_OBJ_DETECTED -1

class Sonar {
public:
    Sonar(int pinTrig, int pinEcho);
    float getDistance();
    void setTemperature(float temp);

private:

    float getSoundSpeed();

    int pinTrig;
    int pinEcho;
    float temperature;

};

#endif