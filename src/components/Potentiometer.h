#ifndef __POTENTIOMETER__
#define __POTENTIOMETER__


class Potentiometer { 
    Potentiometer(int pin);

public:
    float getValue();

    virtual void sync() = 0;
    long getLastSyncTime();

protected:
    void updateSyncTime(long time);

private:
    int pin;
    long lastSyncTime;
    float value;

};

#endif