#include "Sonar.h"
#include "Arduino.h"

Sonar::Sonar(int pinTrig, int pinEcho) {
    this->pinTrig = pinTrig;
    this->pinEcho = pinEcho;
    this->temperature = 20.0; // Default temperature 
}

void Sonar::setTemperature(float temp){
  temperature = temp;
}
float Sonar::getSoundSpeed(){
  return 331.5 + 0.62*temperature;   
}

float Sonar::getDistance() {
    digitalWrite(pinTrig,LOW);
    delayMicroseconds(3);
    digitalWrite(pinTrig,HIGH);
    delayMicroseconds(5);
    digitalWrite(pinTrig,LOW);

    float tUS = pulseIn(pinEcho, HIGH, 30000);
    if (tUS > 0){
      float t = tUS / 1000.0 / 1000.0 / 2;
      float d = t*getSoundSpeed();
      return d;

    } else {
      return NO_OBJ_DETECTED;
    }
}

//BOZZA TENGO QUA
// float readDistanceCm(float tempC) {
//   digitalWrite(PIN_TRIG, LOW);
//   delayMicroseconds(2);
//   digitalWrite(PIN_TRIG, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(PIN_TRIG, LOW);

//   long duration = pulseIn(PIN_ECHO, HIGH, 30000); // timeout ~5 m
//   if (duration == 0) {
//     return -1.0;
//   }

//   // Calibrazione velocità del suono in base alla temperatura (m/s)
//   float soundSpeed = 331.45 + 0.62 * tempC;
//   return (duration / 2.0) * (soundSpeed * 0.0001); // distanza in cm
// }
 
