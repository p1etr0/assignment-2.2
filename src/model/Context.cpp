#include "Context.h"
#include "components/Sonar.h"

Context::Context(int nSectors) {
    this -> systemState = IDLE;
    this -> nSectors = nSectors;
    detections = new float[nSectors];
    for (int i = 0; i < nSectors; i++) {
        detections[i] = NO_OBJ_DETECTED;
    }
}

bool Context::isIdle() {
    return systemState == IDLE;
}

bool Context::isWorking() {
    return systemState == WORKING;
}

bool Context::isPreAlarm() {
    return systemState == PRE_ALARM;
}

bool Context::isAlarm() {
    return systemState == ALARM;
}

void Context::setIdle() {
    this->systemState = IDLE;
}

void Context::setWorking() {
    this->systemState = WORKING;
}

void Context::setPreAlarm() {
    this->systemState = PRE_ALARM;
}

// ==================================

void Context::setAlarm() {
    this->systemState = ALARM;
}

void Context::setDetection(float distance, int sector) {
    if (sector >= 0 && sector < this->nSectors) {
        this->detections[sector] = distance;
    }
}

float Context::getDetection(int sector) {
    if (sector >= 0 && sector < this->nSectors) {
        return this->detections[sector];
    }
    return NO_OBJ_DETECTED;
}

int Context::getNSectors() {
    return this->nSectors;
}

void Context::resetDetections() {
    for (int i = 0; i < nSectors; i++) {
        detections[i] = NO_OBJ_DETECTED;
    }
}