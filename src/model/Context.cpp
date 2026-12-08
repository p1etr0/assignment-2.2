#include "Context.h"

Context::Context() {
    systemState = IDLE;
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

void Context::setDistance(float distance) {
    this->distance = distance;
}

float Context::getDistance() {
    return distance;
}

void Context::setSector(int sector) {
    this->sector = sector;
}

int Context::getSector() {
    return sector;
}