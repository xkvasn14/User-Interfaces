
#include "sensorDebugging.h"

void SensorDebug::printAcceleration(sensors_event_t a) {
    Serial.print("Acceleration X: ");
    Serial.print(a.acceleration.x);
    Serial.print(", Y: ");
    Serial.print(a.acceleration.y);
    Serial.print(", Z: ");
    Serial.print(a.acceleration.z);
    Serial.println(" m/s^2");
}

void SensorDebug::printRotation(sensors_event_t g) {
    Serial.print("Rotation X: ");
    Serial.print(g.gyro.x);
    Serial.print(", Y: ");
    Serial.print(g.gyro.y);
    Serial.print(", Z: ");
    Serial.print(g.gyro.z);
    Serial.println(" rad/s");
}

void SensorDebug::printDistance(float distance1, float distance2) {
    Serial.print("Distance from sensor 1: ");
    Serial.println(distance1);
    Serial.print("Distance from sensor 2: ");
    Serial.println(distance2);
}

void SensorDebug::printAvgDistance(float distance1, float distance2) {
    Serial.print("Average distance from sensor 1: ");
    Serial.println(distance1);
    Serial.print("Average distance from sensor 2: ");
    Serial.println(distance2);
}

void SensorDebug::printStartTimes(int64_t time1, int64_t time2) {
    Serial.print("Start time sensor 1: ");
    Serial.println(time1);
    Serial.print("Start time sensor 2: ");
    Serial.println(time2);
}

void SensorDebug::printDistanceForLogFormat(float dist1, float dist2, int64_t time1, int64_t time2) {
    Serial.print("(d1=");
    Serial.print(dist1);
    Serial.print(",t1=");
    Serial.print(time1);
    Serial.print(",d2=");
    Serial.print(dist2);
    Serial.print(",t2=");
    Serial.print(time2);
    Serial.println(")");
}