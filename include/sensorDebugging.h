#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

class SensorDebug {
    public:

        static void printAcceleration(sensors_event_t a);

        static void printRotation(sensors_event_t g);

        static void printDistance(float distance1, float distance2);

        static void printAvgDistance(float distance1, float distance2);

        static void printStartTimes(int64_t time1, int64_t time2);

        static void printDistanceForLogFormat(float dist1, float dist2, int64_t time1, int64_t time2);

};