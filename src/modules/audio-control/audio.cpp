#include "audio.h"
#include <DxLib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

void clearSoundRequests()
{
    memset(soundRequests, 0, sizeof(soundRequests));
}

void playRequestedEffects()
{
    for (int i = 0; i < 100; i++)
    {
        if (soundRequests[i] == 1)
        {
            if (DxLib::CheckSoundMem(soundEffects[i]))
                DxLib::StopSoundMem(soundEffects[i]);
            DxLib::PlaySoundMem(soundEffects[i], DX_PLAYTYPE_BACK);
        }
    }
}

void stopMusic()
{
    DxLib::StopSoundMem(musicHandle);
}

void playMusic(int index, int fromStart)
{
    char filename[32];
    DxLib::SetCreateSoundDataType(DX_SOUNDDATATYPE_MEMPRESS);
    DxLib::StopSoundMem(musicHandle);
    if (index != currentMusic)
    {
        if (fromStart)
        {
            DxLib::DeleteSoundMem(musicHandle);
            if (scene == 100 && suppressMusicBanner == 0)
            {
                musicBanner.frames = 420;
                musicBanner.x = 800.0;
                sprintf(musicBanner.title, "BGM %s", musicTitle(index));
            }
        }
        if (index == 0)
            musicHandle = DxLib::LoadSoundMem("bgm/bgm00.mp3");
        else
        {
            sprintf(filename, "bgm/bgm%d%d.mp3", (int)floor((index + 1) / 2.0), 1 - index % 2);
            musicHandle = DxLib::LoadSoundMem(filename);
        }
        setMusicVolume(saveData.musicVolume);
    }
    DxLib::PlaySoundMem(musicHandle, DX_PLAYTYPE_LOOP, fromStart);
    currentMusic = index;
}
