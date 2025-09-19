#include "stateMachine.h"

void StateMachine::advanceState(const float distance1, const float distance2, const int64_t time1, const int64_t time2, sensors_vec_t accel, bool flickedWrist) {

    int64_t currentTimeMS = esp_timer_get_time() / 1000;

    if(accel.z < Z_ACCELERATION_OFF_THRESHOLD) {
        // Wrist is no longer facing up
        currentState = IDLE;
    }

    switch (currentState)
    {
        case IDLE:
        {
            // TODO: Also add gyro rotation
            // && abs(gyro.y) >= GYRO_Y_ROTATION_ACTIVE_THRESHOLD
            if(accel.z >= Z_ACCELERATION_ACTIVE_THRESHOLD && flickedWrist) {
                lastActiveTimeMS = currentTimeMS;
                currentState = ACTIVE;
            }

            break;
        }
        case ACTIVE:
        {   
            // TODO: Maybe AND? or remove entirely?
            if(distance1 > 0 || distance2 > 0) {
                // We are still getting inputs 
                lastActiveTimeMS = currentTimeMS;
            }
            
            if(currentTimeMS > lastActiveTimeMS + TIME_TO_IDLE_MS) {
                // We didnt get any input in the last x seconds
                currentState = IDLE;
                break;
            }

            if(time1 < time2) {
                // Sensor 1 finished first
                startReadTimeMS = currentTimeMS;
                currentState = POTENTIAL_NEXT;
                break;
            }

            if(time2 < time1) {
                // Sensor 2 finished first
                startReadTimeMS = currentTimeMS;
                currentState = POTENTIAL_PREV;
                break;
            }

            break;
        }
        case POTENTIAL_NEXT:
        {
            if(distance1 == -1 && distance2 == -1) {
                // Finished receiving signals so it is likely next track
                mediaCommands.nextTrack();
                // Skip/next also unpauses
                paused = false;
                lastActiveTimeMS = currentTimeMS;
                delay(500);
                currentState = ACTIVE;
                break;
            }

            if(currentTimeMS > startReadTimeMS + SKIP_TIME_MS) {
                // We are still receiving signals so it is likely volume adjustment
                lastVolumeReadTimeMS = currentTimeMS;
                currentState = VOLUME;
                break;
            }

            break;
        }
        case POTENTIAL_PREV:
        {
            if(distance1 == -1 && distance2 == -1) {
                // Finished receiving signals so it is likely previous track
                // Previous track detection is unreliable so we just next track in both cases
                mediaCommands.nextTrack();
                // Skip/next unpauses
                paused = false;
                lastActiveTimeMS = currentTimeMS;
                delay(500);
                currentState = ACTIVE;
                break;
            }

            if(currentTimeMS > startReadTimeMS + SKIP_TIME_MS) {
                // We are still receiving signals so it is likely volume adjustment
                lastVolumeReadTimeMS = currentTimeMS;
                currentState = VOLUME;
                break;
            }

            break;
        }
        case VOLUME:
        {
            int volume = -1;

            if(distance1 != -1 && distance2 != -1) {
                // TODO: Adjust volume range
                volume = (int) ((distance1 + distance2) * 1.2f);
                lastVolumeReadTimeMS = currentTimeMS;
                lastActiveTimeMS = currentTimeMS;
            }

            if(currentTimeMS > lastVolumeReadTimeMS + TIME_TO_ACTIVE_FROM_VOLUME) {
                // No valid inputs in last x seconds
                currentState = ACTIVE;
                break;
            }

            if(!paused && volume <= 10) {
                // Pause and move to idle
                mediaCommands.pause();
                paused = true;
                delay(500);
                currentState = IDLE;
                break;
            }
            else if(paused && volume > 10) {
                // Play
                mediaCommands.play();
                delay(500);
                paused = false;
            }

            if(volume > 10) {
                // Set volume
                mediaCommands.setVolume(volume);
                delay(500);
            }
            
            break;
        }
        default:
            break;
    }

}

void StateMachine::printCurrentState() {
    switch (currentState)
    {
        case IDLE:
            Serial.println("Current state: IDLE");
            break;
        case ACTIVE:
            Serial.println("Current state: ACTIVE");
            break;
        case POTENTIAL_NEXT:
            Serial.println("Current state: POTENTIAL_NEXT");
            break;
        case POTENTIAL_PREV:
            Serial.println("Current state: POTENTIAL_PREV");
            break;
        case VOLUME:
            Serial.println("Current state: VOLUME");
            break;
        default:
            Serial.println("Current state: INVALID");
            break;
    }
}