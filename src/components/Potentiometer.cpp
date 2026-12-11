#include "Potentiometer.h"
#include "Arduino.h"

Potentiometer::Potentiometer(int pin) {
    // Constructor implementation
    this->pin = pin;
    this->value = 0;
    this->lastSyncTime = 0;
}

void Potentiometer::sync() {
    // Normalize the value to a range of 0.0 to 1.0
    value = analogRead(pin);
    
    // Update the last sync time
    updateSyncTime(millis());
}

void Potentiometer::updateSyncTime(long time){
	lastSyncTime = time;
}

float Potentiometer::getValue() {
    // Return the current value of the potentiometer
    return value / 1023.0; 
}

long Potentiometer::getLastSyncTime() {
    return lastSyncTime;
}