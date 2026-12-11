#ifndef __POTENTIOMETER__
#define __POTENTIOMETER__


class Potentiometer { 
    
public:
    Potentiometer(int pin);
    float getValue();

    void sync();
    long getLastSyncTime();

protected:
    void updateSyncTime(long time);

private:
    int pin;
    long lastSyncTime;
    float value;

};

#endif