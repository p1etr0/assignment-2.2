#ifndef __CONTEXT__
#define __CONTEXT__

class Context {

public:
    Context();

    bool isIdle();
    bool isWorking();
    bool isPreAlarm();
    bool isAlarm();
    
    //setState
    void setIdle();
    void setWorking();
    void setPreAlarm();
    void setAlarm();
    
    void setDistance(float distance);
    float getDistance();

    void setSector(int sector);
    int getSector();

private:
    //duplicato x ora TODO
    enum SystemState {
        IDLE,
        WORKING,
        PRE_ALARM,
        ALARM
    };
    
    SystemState systemState;
    float distance;
    int sector;
};

#endif