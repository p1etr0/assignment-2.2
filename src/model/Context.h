#ifndef __CONTEXT__
#define __CONTEXT__

class Context {

public:
    Context(int nSectors);

    bool isIdle();
    bool isWorking();
    bool isPreAlarm();
    bool isAlarm();
    
    //setState
    void setIdle();
    void setWorking();
    void setPreAlarm();
    void setAlarm();
    
    void setDetection(float distance,int sector);
    float getDetection(int sector);
    void resetDetections();

    int getNSectors();

private:
    //duplicato x ora TODO
    enum SystemState {
        IDLE,
        WORKING,
        PRE_ALARM,
        ALARM
    } systemState;

    float* detections;
    int nSectors;
};

#endif