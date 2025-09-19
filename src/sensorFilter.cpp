#include "sensorFilter.h"

SensorFilter::SensorFilter() {
    for (int i = 0; i < FILTER_SIZE; i++)
    {
        tempDistances1[i] = -1.0;
        tempDistances2[i] = -1.0;
    }
}

void SensorFilter::addDistances(float dist1, float dist2) {
    tempDistances1[distanceCounter] = dist1;
    tempDistances2[distanceCounter] = dist2;

    distanceCounter++;
    if(distanceCounter == FILTER_SIZE) {
        distanceCounter = 0;
    }
}

float SensorFilter::getAvgDistance1() {
    int valids = 0;
    float avgDistance = 0;
    for(int i = 0; i < FILTER_SIZE; i++) {
        float dist = tempDistances1[i];
        if(dist > 1.0) {
            avgDistance += dist;
            valids++;
        }
    }

    if(valids > 0) {
        return avgDistance / valids;
    }
    else {
        return -1.0;
    }
}

float SensorFilter::getAvgDistance2() {
    int valids = 0;
    float avgDistance = 0;
    for(int i = 0; i < FILTER_SIZE; i++) {
        float dist = tempDistances2[i];
        if(dist > 1.0) {
            avgDistance += dist;
            valids++;
        }
    }

    if(valids > 0) {
        return avgDistance / valids;
    }
    else {
        return -1.0;
    }
}