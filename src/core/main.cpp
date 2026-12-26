#include "../all_bindings.h"
#include "../global-definitions.h"
#include <DxLib.h>
#include "../modules/input-state/source-informed/input.h"
#include "../shared_state.h"

void applyDisplayConfig()
{
    int windowedMode, graphWidth, graphHeight, colorDepth, use3D;
    double rate;
    FILE *fp;
    char config[6];

    fp = fopen("config.txt", "r");
    if (fp == NULL)
    {
        strcpy(config, "00100");
        fp = fopen("config.txt", "w");
        fputs(config, fp);
        fclose(fp);
    }
    else
    {
        fgets(config, 6, fp);
    }

    if (config[0] == '0') windowedMode = 1;
    else if (config[0] == '1') windowedMode = 0;
    else windowedMode = 1;

    if (config[1] == '0') rate = 1.0;
    else if (config[1] == '1') rate = 1.5;
    else if (config[1] == '2') rate = 1.6;
    else if (config[1] == '3') rate = 2.0;
    else rate = 1.0;

    if (config[2] == '0') { graphWidth = 320; graphHeight = 240; }
    else if (config[2] == '1') { graphWidth = 640; graphHeight = 480; }
    else if (config[2] == '2') { graphWidth = 800; graphHeight = 600; }
    else if (config[2] == '3') { graphWidth = 1024; graphHeight = 768; }
    else if (config[2] == '4') { graphWidth = 1280; graphHeight = 800; }
    else if (config[2] == '5') { graphWidth = 1280; graphHeight = 1024; }
    else { graphWidth = 640; graphHeight = 480; }

    if (config[3] == '0') colorDepth = 16;
    else if (config[3] == '1') colorDepth = 32;
    else colorDepth = 16;

    if (config[4] == '0') use3D = 1;
    else if (config[4] == '1') use3D = 0;
    else use3D = 1;

    DxLib::SetGraphMode(graphWidth, graphHeight, colorDepth, 60);
    if (windowedMode)
    {
        DxLib::ChangeWindowMode(TRUE);
        DxLib::SetWindowSizeExtendRate(rate);
        DxLib::SetWindowInitPosition(16, 16);
    }
    if (!use3D) DxLib::SetUseDirectDrawFlag(FALSE);
}

int prepareFrame()
{
    if (DxLib::ProcessMessage() != 0)
        return -1;
    if (DxLib::ClearDrawScreen() != 0)
        return -1;
    updateKeyboardTime();
    updatePadOrKeyTime();
    return 0;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previousInstance,
                   LPSTR commandLine, int showCommand)
{
    applyDisplayConfig();
    DxLib::SetAlwaysRunFlag(TRUE);
    DxLib::SetMainWindowText("ìåï˚äCåbì∞Å@Å` Marine Benefit.");
    if (DxLib::DxLib_Init() == -1 || DxLib::SetDrawScreen(DX_SCREEN_BACK) != 0)
        return -1;
    DxLib::SetDrawArea(0, 0, 640, 480);
    DxLib::SetDrawMode(DX_DRAWMODE_BILINEAR);
    while (prepareFrame() == 0)
    {
        clearSoundRequests();
        switch (scene)
        {
        case 0:
            DxLib::SetUseDXArchiveFlag(TRUE);
            loadSaveData();
            loadResources(1);
            initializeSequenceTable();
            initializeMenuAndSaveState();
            returnToTitle();
            initializeTitle();
            drawProjectWebsite(2, 2);
            break;
        case 10:
            if (drawTitleScene())
            {
                DxLib::DxLib_End();
                return 0;
            }
            drawProjectWebsite(2, 2);
            break;
        case 11:
            drawRankSelectScene();
            drawProjectWebsite(2, 463);
            break;
        case 12:
            drawCharacterSelectScene();
            drawProjectWebsite(2, 463);
            break;
        case 13:
            drawExtraStartScene();
            drawProjectWebsite(2, 463);
            break;
        case 17:
            drawOmniverseStartScene();
            drawProjectWebsite(2, 463);
            break;
        case 14:
            drawMusicRoomScene();
            drawProjectWebsite(2, 463);
            break;
        case 15:
            drawKeyConfigScene();
            drawProjectWebsite(2, 463);
            break;
        case 16:
            drawOptionsScene();
            drawProjectWebsite(2, 463);
            break;
        case 99:
            resetStage(0);
            scene = 100;
            break;
        case 100:
            if (pauseGate())
                break;
            updatePlayerLife();
            movePlayer();
            updatePlayerAttacks();
            updateBombState();
            updateEnemies();
            updateProjectiles();
            processCollisions();
            updateVisualEffects();
            updateBossPhaseTimer();
            updateItems();
            updateStageTitle();
            updateWhiteFlash();
            updateScenery();
            drawScene();
            sceneFrame++;
            break;
        case 101:
            drawEndingStory();
            break;
        case 102:
            drawStaffRoll();
            break;
        }
        playRequestedEffects();
        drawFanworkNotice(534, 2);
        waitFrame();
        DxLib::ScreenFlip();
        totalFrames++;
    }
    DxLib::DxLib_End();
    return 0;
}

