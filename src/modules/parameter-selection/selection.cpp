#include "../../shared_state.h"
#include "../../all_bindings.h"

int pauseGate()
{
    switch(suppressMusicBanner)
    {
    case 0:
        if(CheckStatePadOrKey(configpad.pause)==1)
        {
            suppressMusicBanner=1;
            menuValues[MENU_STATE]=0;
            menuValues[MENU_PAUSE_SELECTION]=0;
            pauseSceneMovies();
            stopMusic();
            drawScene();
            return 1;
        }
        return 0;
    case 1:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=2;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==2)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if((CheckStatePadOrKey(configpad.shot)==1 && menuValues[MENU_PAUSE_SELECTION]==0) ||
                CheckStatePadOrKey(configpad.bomb)==1 || CheckStatePadOrKey(configpad.pause)==1)
            {
                startSceneMovies(0);
                playMusic(currentMusic,0);
                suppressMusicBanner=0;
            }
            else if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=1;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==2)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 1:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                scene=10;
                returnToTitle();
                initializeTitle();
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                resetStage(0);
            }
            break;
        }
        drawScene();
        DrawStringToHandle(50,260,"ˆêŽž’âŽ~",GetColor(255,255,255),pauseFont,0,FALSE);
        DrawStringToHandle(100,300,"ˆêŽž’âŽ~‚ð‰ðœ‚·‚é",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        DrawStringToHandle(100,340,"ƒ^ƒCƒgƒ‹‚Ö–ß‚é",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        DrawStringToHandle(100,380,"Å‰‚©‚ç‚â‚è’¼‚·",menuValues[MENU_PAUSE_SELECTION]==2?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        return 1;
    case 2:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            pauseSceneMovies();
            drawScene();
            SetDrawBlendMode(3,menuValues[MENU_TIME]*2);
            DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
            SetDrawBlendMode(0,255);
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==90)
            {
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
                saveData.highScore[difficulty][playerCharacter][playerShot]=player.score;
                saveSettingsAndScores();
            }
            return 1;
        case 1:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=2;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==2)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)
                {
                    resetStage(1);
                    player.continueCount++;
                    player.power=sceneMode==0?200:400;
                    if(sceneMode==6)
                    {
                        player.lives=2;
                        player.bombs=2;
                    }
                    else
                    {
                        player.lives=4;
                        player.bombs=4;
                    }
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==2)
                {
                    menuValues[MENU_STATE]=3;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                scene=10;
                returnToTitle();
                initializeTitle();
            }
            break;
        case 3:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                resetStage(0);
            }
            break;
        }
        drawScene();
        SetDrawBlendMode(3,180);
        DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
        SetDrawBlendMode(0,255);
        DrawStringToHandle(50,260,"–žg‘náw",GetColor(255,255,255),pauseFont,0,FALSE);
        DrawStringToHandle(100,300,"‘±‚¯‚ÄÄ’§í‚·‚é",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        DrawStringToHandle(100,340,"ƒ^ƒCƒgƒ‹‚Ö–ß‚é",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        DrawStringToHandle(100,380,"Å‰‚©‚ç‚â‚è’¼‚·",menuValues[MENU_PAUSE_SELECTION]==2?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        return 1;
    case 3:
    case 4:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            pauseSceneMovies();
            drawScene();
            SetDrawBlendMode(3,menuValues[MENU_TIME]*2);
            DrawBox(0,0,640,480,suppressMusicBanner==3?GetColor(0,255,255):GetColor(255,0,255),TRUE);
            SetDrawBlendMode(0,255);
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==90)
            {
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
            }
            return 1;
        case 1:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=1;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==1)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=3;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                scene=10;
                returnToTitle();
                initializeTitle();
            }
            break;
        case 3:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                resetStage(0);
            }
            break;
        }
        drawScene();
        SetDrawBlendMode(3,180);
        DrawBox(0,0,640,480,suppressMusicBanner==3?GetColor(0,255,255):GetColor(255,0,255),TRUE);
        SetDrawBlendMode(0,255);
        if(suppressMusicBanner==3)
            DrawStringToHandle(50,260,"–žg‘náw",GetColor(255,255,255),pauseFont,0,FALSE);
        else
            DrawStringToHandle(50,260,"—ûKI—¹",GetColor(255,255,255),pauseFont,0,FALSE);
        DrawStringToHandle(100,300,"ƒ^ƒCƒgƒ‹‚Ö–ß‚é",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        DrawStringToHandle(100,340,"Å‰‚©‚ç‚â‚è’¼‚·",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        return 1;
    case 5:
    case 6:
        switch(menuValues[MENU_STATE])
        {
        case 0:
            pauseSceneMovies();
            drawScene();
            SetDrawBlendMode(3,menuValues[MENU_TIME]*2);
            DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
            SetDrawBlendMode(0,255);
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==90)
            {
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
            }
            return 1;
        case 1:
            if(CheckStatePadOrKey(configpad.up)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)menuValues[MENU_PAUSE_SELECTION]=1;
                else menuValues[MENU_PAUSE_SELECTION]--;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.down)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==1)menuValues[MENU_PAUSE_SELECTION]=0;
                else menuValues[MENU_PAUSE_SELECTION]++;
                soundRequests[2]=1;
            }
            if(CheckStatePadOrKey(configpad.shot)==1)
            {
                if(menuValues[MENU_PAUSE_SELECTION]==0)
                {
                    menuValues[MENU_STATE]=2;
                    menuValues[MENU_TIME]=0;
                }
                else if(menuValues[MENU_PAUSE_SELECTION]==1)
                {
                    menuValues[MENU_STATE]=3;
                    menuValues[MENU_TIME]=0;
                }
            }
            break;
        case 2:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                resetStage(0);
                player.continueCount++;
            }
            break;
        case 3:
            menuValues[MENU_TIME]++;
            if(menuValues[MENU_TIME]==20)
            {
                if(bossState.specialCounter==2)
                {
                    if(difficulty==5)saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0]++;
                    else saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0]++;
                }
                scene=10;
                returnToTitle();
                initializeTitle();
            }
            break;
        }
        drawScene();
        SetDrawBlendMode(3,180);
        DrawBox(0,0,640,480,GetColor(0,255,255),TRUE);
        SetDrawBlendMode(0,255);
        // Preserve the original comparison (3 cannot reach this outer case in ordinary control flow).
        if(suppressMusicBanner==3)
            DrawStringToHandle(50,260,"–žg‘náw",GetColor(255,255,255),pauseFont,0,FALSE);
        else
            DrawStringToHandle(50,260,"I—¹",GetColor(255,255,255),pauseFont,0,FALSE);
        DrawStringToHandle(100,300,"Ä’§í‚·‚é",menuValues[MENU_PAUSE_SELECTION]==0?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        DrawStringToHandle(100,340,"ƒ^ƒCƒgƒ‹‚Ö–ß‚é",menuValues[MENU_PAUSE_SELECTION]==1?GetColor(255,255,140):GetColor(130,130,130),pauseFont,0,FALSE);
        return 1;
    }
    return 0;
}

double selectDifficulty(double a, double b, double c, double d, double e, double f)
{
    switch (difficulty) {
    case 0: return a;
    case 1: return b;
    case 2: return c;
    case 3: return d;
    case 4: return e;
    case 5: return f;
    default: return d;
    }
}

int selectDifficulty(int a, int b, int c, int d, int e, int f)
{
    switch (difficulty) {
    case 0: return a;
    case 1: return b;
    case 2: return c;
    case 3: return d;
    case 4: return e;
    case 5: return f;
    default: return d;
    }
}

double selectCharacter(double a, double b, double c)
{
    switch (playerCharacter) {
    case 0: return a;
    case 1: return b;
    case 2: return c;
    default: return a;
    }
}

int selectCharacter(int a, int b, int c)
{
    switch (playerCharacter) {
    case 0: return a;
    case 1: return b;
    case 2: return c;
    default: return a;
    }
}

int nextSequenceValue(int maximum)
{
    sequenceIndex++;
    if (sequenceIndex >= 1024)
        sequenceIndex = 0;
    return (int)(sequenceTable[sequenceIndex] / 10000.0 * (maximum + 1));
}
