
#include "distanceSensors.h"

#define TRIGGER_PIN GPIO_NUM_5
#define ECHO1_PIN GPIO_NUM_18
#define ECHO2_PIN GPIO_NUM_19

#define SENSOR_READ_TIMEOUT_US 6 * 1000 // 6ms (around 60cm max distance)
#define PULSEDURATION_TO_CM 0.017f

int64_t sensor1Time = 0;
int64_t sensor2Time = 0;

void IRAM_ATTR Sensor1ISR() {
    sensor1Time = esp_timer_get_time();
}

void IRAM_ATTR Sensor2ISR() {
    sensor2Time = esp_timer_get_time();
}

void DistanceSensors::initialize() {
    // configure the trigger pin to output mode
    pinMode(TRIGGER_PIN, OUTPUT);
    // configure the echo pins to input mode
    pinMode(ECHO1_PIN, INPUT);
    pinMode(ECHO2_PIN, INPUT);

    delay(30);

    attachInterrupt(digitalPinToInterrupt(ECHO1_PIN), Sensor1ISR, RISING);
    attachInterrupt(digitalPinToInterrupt(ECHO2_PIN), Sensor2ISR, RISING);

    delay(20);
}

bool DistanceSensors::readDistances() {
    bool reading = true;
    bool valid = false;

    int64_t start_time;
    int64_t current_time;

    SensorState echo1_state = WAITING;
    SensorState echo2_state = WAITING;

    // Clears the trigPin
    digitalWrite(TRIGGER_PIN, LOW);
    delayMicroseconds(5);

    sensor1Time = 0;
    sensor2Time = 0;

    // Sets the trigPin on HIGH state for 10 micro seconds
    digitalWrite(TRIGGER_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGGER_PIN, LOW);

    start_time = esp_timer_get_time();

    sensor1_valid = false;
    sensor2_valid = false;

    while (reading) {
        current_time = esp_timer_get_time();
        if(current_time >= start_time + SENSOR_READ_TIMEOUT_US) {
            // Read timeout, probably nothing in sensor line of sight
            valid = false;
            break;
        }

        // Sensor 1
        int echo1_out = digitalRead(ECHO1_PIN);
        if(echo1_state == WAITING) {
            if(echo1_out) {
                // Started getting signal
                if(sensor1Time != 0) {
                    echo1_startTime = sensor1Time;
                }
                else {
                    // Fall back to this time if interrupt time is not available
                    echo1_startTime = esp_timer_get_time();
                }
                echo1_state = READING;
            }
        }
        else if(echo1_state == READING) {
            if(!echo1_out) {
                // Signal finished
                echo1_endTime = esp_timer_get_time();
                echo1_state = FINISHED;
                lastValidStartTime1 = echo1_startTime;
                sensor1_valid = true;
            }
        }

        // Sensor 2
        int echo2_out = digitalRead(ECHO2_PIN);
        if(echo2_state == WAITING) {
            if(echo2_out) {
                // Started getting signal
                if(sensor2Time != 0) {
                    echo2_startTime = sensor2Time;
                }
                else {
                    // Fall back to this time if interrupt time is not available
                    echo2_startTime = esp_timer_get_time();
                }
                echo2_state = READING;
            }
        }
        else if(echo2_state == READING) {
            if(!echo2_out) {
                // Signal finished
                echo2_endTime = esp_timer_get_time();
                echo2_state = FINISHED;
                lastValidStartTime2 = echo2_startTime;
                sensor2_valid = true;
            }
        }

        if(echo1_state == FINISHED && echo2_state == FINISHED) {
            reading = false;
            valid = true;
            break;
        }
    }

    return valid;
}

float DistanceSensors::getDistance1() {
    int64_t signalDuration = echo1_endTime - echo1_startTime;
    float distance = signalDuration * PULSEDURATION_TO_CM;
    if(sensor1_valid) {
        return distance;
    }
    else {
        return -1;
    }
}

float DistanceSensors::getDistance2() {
    int64_t signalDuration = echo2_endTime - echo2_startTime;
    float distance = signalDuration * PULSEDURATION_TO_CM;
    if(sensor2_valid) {
        return distance;
    }
    else {
        return -1;
    }
}

int64_t DistanceSensors::getStartTime1()  {
    if(sensor1_valid) {
        return echo1_startTime;
    }
    else {
        return 0;
    }
}

int64_t DistanceSensors::getStartTime2()  {
    if(sensor2_valid) {
        return echo2_startTime;
    }
    else {
        return 0;
    }
}

int64_t DistanceSensors::getLastValidStartTime1() {
    return lastValidStartTime1;
}

int64_t DistanceSensors::getLastValidStartTime2() {
    return lastValidStartTime2;
}