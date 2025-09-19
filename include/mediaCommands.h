#ifndef MediaCommandsHIncluded
#define MediaCommandsHIncluded
#include <Arduino.h>
#include <BleKeyboard.h>
extern BleKeyboard bleKeyboard;

class MediaCommands {

    private:
        int currentVolume = 50;

    public:

        void play();

        void pause();

        void setVolume(int newVolume);

        void nextTrack();

        void previousTrack();

};

#endif
