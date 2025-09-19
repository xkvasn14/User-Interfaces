#include "mediaCommands.h"
#include <BleKeyboard.h>

#define WINDOWS_VOLUME_STEP 2
#define ANDROID_VOLUME_STEP 10

#define VOLUME_STEP_TOGGLE_PIN GPIO_NUM_23
#define VOLUME_STEP WINDOWS_VOLUME_STEP

BleKeyboard bleKeyboard("Wave-G Player");

void MediaCommands::play()
{
    if (bleKeyboard.isConnected())
    {
        Serial.print("PLAY");
        bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
    }
}

void MediaCommands::pause()
{
    if (bleKeyboard.isConnected())
    {
        Serial.print("PAUSE");
        bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
    }
}

void MediaCommands::setVolume(int newVolume)
{
    Serial.printf("SET VOLUME %d", newVolume);
    if (bleKeyboard.isConnected())
    {
        int currentState = digitalRead(GPIO_NUM_23);
        int volumeStep = 1;
        if(currentState == HIGH) {
            volumeStep = WINDOWS_VOLUME_STEP;
        }
        else {
            volumeStep = ANDROID_VOLUME_STEP;
        }

        while(newVolume > (currentVolume + volumeStep)) {
            currentVolume += volumeStep;
            bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
        }
        
        while(newVolume < (currentVolume - volumeStep)) {
            currentVolume -= volumeStep;
            bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
        }
    }
}

void MediaCommands::nextTrack()
{
    if (bleKeyboard.isConnected())
    {
        Serial.print("NEXT TRACK");
        bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
    }
}

void MediaCommands::previousTrack()
{
    if (bleKeyboard.isConnected())
    {
        Serial.print("PREV TRACK");
        bleKeyboard.write(KEY_MEDIA_PREVIOUS_TRACK);
    }
}
