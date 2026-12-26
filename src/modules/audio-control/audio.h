#ifndef AUDIO_CONTROL_H
#define AUDIO_CONTROL_H
#include "../ui-mappings/ui.h"
// The real reset clears 80 bytes from the double at A79000. A 64-byte title
// array is a minimal natural candidate, not proof of the author's declaration.
struct MusicBanner
{
    double x;
    int frames;
    char title[64];
};
extern MusicBanner musicBanner;
extern int soundRequests[100];
#include "../../save-data.h"
extern int currentMusic, suppressMusicBanner, scene;
void playMusic(int index, int fromStart);
void stopMusic();
void playRequestedEffects();
void clearSoundRequests();
#endif
