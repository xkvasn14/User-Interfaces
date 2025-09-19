#include <Arduino.h>

class DistanceSensors {

    enum SensorState
    {
        WAITING,
        READING,
        FINISHED
    };
    

    private:

        int64_t echo1_startTime;
        int64_t echo2_startTime;
        int64_t echo1_endTime;
        int64_t echo2_endTime;
        int64_t lastValidStartTime1;
        int64_t lastValidStartTime2;
        bool sensor1_valid = false;
        bool sensor2_valid = false;

    public:

        void initialize();

        // Reads distances of sensors, returns true on successful read, false otherwise
        bool readDistances();

        float getDistance1();

        float getDistance2();

        int64_t getStartTime1();
        int64_t getStartTime2();

        int64_t getLastValidStartTime1();
        int64_t getLastValidStartTime2();

};