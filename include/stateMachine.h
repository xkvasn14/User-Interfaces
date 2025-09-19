#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include "mediaCommands.h"

#define TIME_TO_IDLE_MS 4000
#define TIME_TO_ACTIVE_FROM_VOLUME 500
#define SKIP_TIME_MS 500
#define Z_ACCELERATION_OFF_THRESHOLD 7.0f
#define Z_ACCELERATION_ACTIVE_THRESHOLD 8.0f

enum STATE {
    IDLE,
    ACTIVE,
    POTENTIAL_NEXT,
    POTENTIAL_PREV,
    VOLUME
};

class StateMachine {

    private:

        STATE currentState = IDLE;
        MediaCommands mediaCommands;
        int64_t lastActiveTimeMS = 0;
        int64_t startReadTimeMS = 0;
        int64_t lastVolumeReadTimeMS = 0;
        // TODO: Find a way to determine pause status on startup
        bool paused = false;

    public:

        void advanceState(const float distance1, const float distance2, const int64_t time1, const int64_t time2, sensors_vec_t accel, bool flickedWrist);
        void printCurrentState();

};