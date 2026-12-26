#include "resources.h"
#include <DxLib.h>
#include <stdio.h>

void loadResources(int loadSound)
{
    int n, i, j;
    char filename[64];
    int time = DxLib::GetNowCount();
    frameGraphs[0] = DxLib::LoadGraph("dat/img/board/frame00.png");
    frameGraphs[1] = DxLib::LoadGraph("dat/img/board/frame01.png");
    frameGraphs[2] = DxLib::LoadGraph("dat/img/board/frame02.png");
    frameGraphs[3] = DxLib::LoadGraph("dat/img/board/frame03.png");
    focusGraphs[0] = DxLib::LoadGraph("dat/img/char/atari.png");
    overlayGraphs[0] = DxLib::LoadGraph("dat/img/board/getSpell0.png");
    overlayGraphs[1] = DxLib::LoadGraph("dat/img/board/getSpell1.png");
    overlayGraphs[5] = DxLib::LoadGraph("dat/img/board/talkBack.png");
    overlayGraphs[6] = DxLib::LoadGraph("dat/img/enemy/enemy.png");
    overlayGraphs[7] = DxLib::LoadGraph("dat/img/back/back610.jpg");
    overlayGraphs[8] = DxLib::LoadGraph("dat/img/board/starLife.png");
    overlayGraphs[9] = DxLib::LoadGraph("dat/img/board/starBomb.png");
    overlayGraphs[10] = DxLib::LoadGraph("dat/img/board/lineO_Now.png");
    overlayGraphs[11] = DxLib::LoadGraph("dat/img/board/lineO_Max.png");
    overlayGraphs[12] = DxLib::LoadGraph("dat/img/board/lineH_Now.png");
    overlayGraphs[13] = DxLib::LoadGraph("dat/img/board/lineH_Max.png");
    bulletGraphs[0][0] = DxLib::LoadGraph("dat/img/tama/tama0_0.bmp");
    bulletGraphs[0][1] = DxLib::LoadGraph("dat/img/tama/tama0_1.bmp");
    bulletGraphs[1][0] = DxLib::LoadGraph("dat/img/tama/tama1_0.bmp");
    bulletGraphs[1][1] = DxLib::LoadGraph("dat/img/tama/tama1_1.bmp");
    bulletGraphs[1][2] = DxLib::LoadGraph("dat/img/tama/tama1_2.bmp");
    bulletGraphs[2][0] = DxLib::LoadGraph("dat/img/tama/tama2_0.bmp");
    bulletGraphs[2][1] = DxLib::LoadGraph("dat/img/tama/tama2_1.bmp");
    bulletGraphs[3][0] = DxLib::LoadGraph("dat/img/tama/tama3_0.bmp");
    bulletGraphs[3][1] = DxLib::LoadGraph("dat/img/tama/tama3_1.bmp");
    bulletGraphs[4][0] = DxLib::LoadGraph("dat/img/tama/tama4_0.bmp");
    bulletGraphs[4][1] = DxLib::LoadGraph("dat/img/tama/tama4_1.bmp");
    bulletGraphs[5][0] = DxLib::LoadGraph("dat/img/tama/tama5_0.bmp");
    bulletGraphs[9][0] = DxLib::LoadGraph("dat/img/tama/tama9_0.bmp");
    bulletGraphs[9][1] = DxLib::LoadGraph("dat/img/tama/tama9_1.bmp");
    bulletGraphs[10][0] = DxLib::LoadGraph("dat/img/tama/tama10_0.bmp");
    bulletGraphs[10][1] = DxLib::LoadGraph("dat/img/tama/tama10_1.bmp");
    bulletGraphs[11][0] = DxLib::LoadGraph("dat/img/tama/tama11_0.bmp");
    bulletGraphs[11][1] = DxLib::LoadGraph("dat/img/tama/tama11_1.bmp");
    bulletGraphs[12][0] = DxLib::LoadGraph("dat/img/tama/tama12_0.bmp");
    bulletGraphs[12][1] = DxLib::LoadGraph("dat/img/tama/tama12_1.bmp");
    bulletGraphs[16][0] = DxLib::LoadGraph("dat/img/tama/tama16_0.bmp");
    bulletGraphs[16][1] = DxLib::LoadGraph("dat/img/tama/tama16_1.bmp");
    bulletGraphs[17][0] = DxLib::LoadGraph("dat/img/tama/tama17_0.bmp");
    bulletGraphs[17][1] = DxLib::LoadGraph("dat/img/tama/tama17_1.bmp");
    bulletGraphs[18][0] = DxLib::LoadGraph("dat/img/tama/tama31_0.bmp");
    DxLib::LoadDivGraph("dat/img/char/p0.png", 12, 4, 3, 48, 48, &playerGraphs[0][0]);
    DxLib::LoadDivGraph("dat/img/char/p1.png", 12, 4, 3, 48, 48, &playerGraphs[1][0]);
    DxLib::LoadDivGraph("dat/img/char/p2.png", 12, 4, 3, 48, 48, &playerGraphs[2][0]);
    smallAttackGraphs[0] = DxLib::LoadGraph("dat/img/shot/main0.png");
    smallAttackGraphs[1] = DxLib::LoadGraph("dat/img/shot/main1.png");
    smallAttackGraphs[2] = DxLib::LoadGraph("dat/img/shot/main2.png");
    attackGraphs[0][0] = DxLib::LoadGraph("dat/img/shot/shot00.png");
    attackGraphs[0][1] = DxLib::LoadGraph("dat/img/shot/shot01.bmp");
    attackGraphs[0][2] = DxLib::LoadGraph("dat/img/shot/shot02.png");
    attackGraphs[1][0] = DxLib::LoadGraph("dat/img/shot/shot10.png");
    attackGraphs[1][1] = DxLib::LoadGraph("dat/img/shot/shot11.png");
    attackGraphs[1][2] = DxLib::LoadGraph("dat/img/shot/shot12.png");
    attackGraphs[2][1] = DxLib::LoadGraph("dat/img/shot/shot22_1.png");
    attackGraphs[2][2] = DxLib::LoadGraph("dat/img/shot/shot22_0.png");
    optionGraphs[0][0] = DxLib::LoadGraph("dat/img/shot/option00.png");
    optionGraphs[0][1] = DxLib::LoadGraph("dat/img/shot/option01.png");
    optionGraphs[0][2] = DxLib::LoadGraph("dat/img/shot/option02.png");
    optionGraphs[1][0] = DxLib::LoadGraph("dat/img/shot/option10.png");
    optionGraphs[1][1] = DxLib::LoadGraph("dat/img/shot/option11.png");
    optionGraphs[1][2] = DxLib::LoadGraph("dat/img/shot/option12.png");
    optionGraphs[2][2] = DxLib::LoadGraph("dat/img/shot/option22.png");
    bombGraphs[0][0] = DxLib::LoadGraph("dat/img/shot/bomb00.png");
    bombGraphs[0][1] = DxLib::LoadGraph("dat/img/shot/bomb01.png");
    bombGraphs[0][2] = DxLib::LoadGraph("dat/img/shot/bomb02.png");
    bombGraphs[1][0] = DxLib::LoadGraph("dat/img/shot/bomb10.png");
    bombGraphs[1][1] = DxLib::LoadGraph("dat/img/shot/bomb11.png");
    bombGraphs[1][2] = DxLib::LoadGraph("dat/img/shot/bomb12.png");
    bombGraphs[2][0] = DxLib::LoadGraph("dat/img/shot/bomb20.png");
    bombGraphs[2][2] = DxLib::LoadGraph("dat/img/shot/bomb22.png");
    for (i = 0; i <= 5; i++)
    {
        for (j = 0; j <= 3; j++)
        {
            sprintf(filename, "dat/img/enemy/q%d%d.png", i, j);
            fairyGraphs[i][j] = DxLib::LoadGraph(filename);
        }
    }
    DxLib::LoadDivGraph("dat/img/enemy/b0.png", 16, 4, 4, 83, 119, &bossGraphs[0][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b1.png", 16, 4, 4, 91, 110, &bossGraphs[1][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b2.png", 4, 4, 1, 67, 100, &bossGraphs[2][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b3.png", 16, 4, 4, 86, 100, &bossGraphs[3][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b4.png", 16, 4, 4, 84, 107, &bossGraphs[4][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b5.png", 16, 4, 4, 93, 111, &bossGraphs[5][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b6.png", 16, 4, 4, 114, 125, &bossGraphs[6][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b7.png", 16, 4, 4, 126, 96, &bossGraphs[7][0]);
    DxLib::LoadDivGraph("dat/img/enemy/b10.png", 12, 4, 3, 63, 115, &bossGraphs[8][0]);
    for (i = 0; i <= 7; i++)
    {
        switch (i)
        {
        case 0: n = 2; break;
        case 1: n = 3; break;
        case 2: n = 0; break;
        case 3: n = 3; break;
        case 4: n = 4; break;
        case 5: n = 4; break;
        case 6: n = 3; break;
        case 7: n = 4; break;
        }
        for (j = 0; j <= n; j++)
        {
            sprintf(filename, "dat/img/enemy/boss%d%d.png", i, j);
            bossPortraitGraphs[i][j] = DxLib::LoadGraph(filename);
        }
    }
    bossColorGraphs[0] = DxLib::LoadGraph("dat/img/enemy/red.png");
    bossColorGraphs[1] = DxLib::LoadGraph("dat/img/enemy/blue.png");
    for (i = 0; i <= 6; i++)
    {
        sprintf(filename, "dat/img/enemy/name%d.png", i);
        stageNameGraphs[i] = DxLib::LoadGraph(filename);
    }
    for (i = 0; i <= 2; i++)
    {
        for (j = 0; j <= 7; j++)
        {
            sprintf(filename, "dat/img/char/player%d%d.png", i, j);
            portraitGraphs[i][j] = DxLib::LoadGraph(filename);
        }
    }
    itemGraphs[0] = DxLib::LoadGraph("dat/img/item/item00.png");
    itemGraphs[1] = DxLib::LoadGraph("dat/img/item/item01.png");
    itemGraphs[2] = DxLib::LoadGraph("dat/img/item/item02.png");
    itemGraphs[3] = DxLib::LoadGraph("dat/img/item/item10.png");
    itemGraphs[4] = DxLib::LoadGraph("dat/img/item/item20.png");
    itemGraphs[5] = DxLib::LoadGraph("dat/img/item/item21.png");
    itemGraphs[6] = DxLib::LoadGraph("dat/img/item/item30.png");
    itemGraphs[7] = DxLib::LoadGraph("dat/img/item/item31.png");
    endingGraphs[0][0] = DxLib::LoadGraph("dat/img/ending/reimu good 1.png");
    endingGraphs[0][1] = DxLib::LoadGraph("dat/img/ending/reimu good 2.png");
    endingGraphs[0][2] = DxLib::LoadGraph("dat/img/ending/reimu good 3.png");
    endingGraphs[0][3] = DxLib::LoadGraph("dat/img/ending/reimu bad 1.png");
    endingGraphs[0][4] = DxLib::LoadGraph("dat/img/ending/reimu bad 2.png");
    endingGraphs[1][0] = DxLib::LoadGraph("dat/img/ending/marisa good 1.png");
    endingGraphs[1][1] = DxLib::LoadGraph("dat/img/ending/marisa good 2.png");
    endingGraphs[1][2] = DxLib::LoadGraph("dat/img/ending/marisa good 3.png");
    endingGraphs[1][3] = DxLib::LoadGraph("dat/img/ending/marisa bad 1.png");
    endingGraphs[1][4] = DxLib::LoadGraph("dat/img/ending/marisa bad 2.png");
    endingGraphs[2][0] = DxLib::LoadGraph("dat/img/ending/sanae good 1.png");
    endingGraphs[2][1] = DxLib::LoadGraph("dat/img/ending/sanae good 2.png");
    endingGraphs[2][2] = DxLib::LoadGraph("dat/img/ending/sanae good 3.png");
    endingGraphs[2][3] = DxLib::LoadGraph("dat/img/ending/sanae bad 1.png");
    endingGraphs[2][4] = DxLib::LoadGraph("dat/img/ending/sanae bad 2.png");
    titleLetterGraphs[0] = DxLib::LoadGraph("dat/img/menu/title00.png");
    titleLetterGraphs[1] = DxLib::LoadGraph("dat/img/menu/title01.png");
    titleLetterGraphs[2] = DxLib::LoadGraph("dat/img/menu/title02.png");
    titleLetterGraphs[3] = DxLib::LoadGraph("dat/img/menu/title03.png");
    titleLetterGraphs[4] = DxLib::LoadGraph("dat/img/menu/title04.png");
    rankGraphs[0] = DxLib::LoadGraph("dat/img/menu/level0.png");
    rankGraphs[1] = DxLib::LoadGraph("dat/img/menu/level1.png");
    rankGraphs[2] = DxLib::LoadGraph("dat/img/menu/level2.png");
    rankGraphs[3] = DxLib::LoadGraph("dat/img/menu/level3.png");
    rankGraphs[4] = DxLib::LoadGraph("dat/img/menu/level4.png");
    rankGraphs[5] = DxLib::LoadGraph("dat/img/menu/level5.png");
    if (loadSound)
    {
        soundEffects[0] = DxLib::LoadSoundMem("dat/se/ok.wav");
        soundEffects[1] = DxLib::LoadSoundMem("dat/se/back.wav");
        soundEffects[2] = DxLib::LoadSoundMem("dat/se/select.wav");
        soundEffects[11] = DxLib::LoadSoundMem("dat/se/pDeath.wav");
        soundEffects[14] = DxLib::LoadSoundMem("dat/se/graze.wav");
        soundEffects[15] = DxLib::LoadSoundMem("dat/se/powerUp.wav");
        soundEffects[16] = DxLib::LoadSoundMem("dat/se/oUp.wav");
        soundEffects[17] = DxLib::LoadSoundMem("dat/se/hUp.wav");
        soundEffects[18] = DxLib::LoadSoundMem("dat/se/awa00.wav");
        soundEffects[21] = DxLib::LoadSoundMem("dat/se/qDeath.wav");
        soundEffects[22] = DxLib::LoadSoundMem("dat/se/qHit.wav");
        soundEffects[23] = DxLib::LoadSoundMem("dat/se/tame.wav");
        soundEffects[30] = DxLib::LoadSoundMem("dat/se/bDeath.wav");
        soundEffects[43] = DxLib::LoadSoundMem("dat/se/qShot02.wav");
        soundEffects[44] = DxLib::LoadSoundMem("dat/se/maborosiKirikae.wav");
    }
    titleMenuFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 26, 3, DX_FONTTYPE_ANTIALIASING_EDGE);
    titleFont = DxLib::CreateFontToHandle("HGPs‘‘Ì", 40, 6, DX_FONTTYPE_ANTIALIASING);
    hintFont = DxLib::CreateFontToHandle("HG‹³‰È‘‘Ì", 22, 6, DX_FONTTYPE_ANTIALIASING);
    nameFont = DxLib::CreateFontToHandle("‚l‚r –¾’©", 36, 5, DX_FONTTYPE_ANTIALIASING_EDGE);
    descriptionFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 5, DX_FONTTYPE_NORMAL);
    stageFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 28, 5, DX_FONTTYPE_ANTIALIASING_EDGE);
    scoreFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 21, 8, DX_FONTTYPE_ANTIALIASING_EDGE);
    decimalFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 17, 6, DX_FONTTYPE_ANTIALIASING_EDGE);
    difficultyFont = DxLib::CreateFontToHandle("HGPs‘‘Ì", 21, 14, DX_FONTTYPE_ANTIALIASING_EDGE);
    timerIntegerFont = DxLib::CreateFontToHandle("GungsuhChe", 18, 7, DX_FONTTYPE_ANTIALIASING_EDGE);
    timerFractionFont = DxLib::CreateFontToHandle("GungsuhChe", 14, 3, DX_FONTTYPE_ANTIALIASING_EDGE);
    bombNameFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 0, DX_FONTTYPE_ANTIALIASING);
    historyFont = DxLib::CreateFontToHandle("Courier New", 10, 1, DX_FONTTYPE_NORMAL);
    dialogueFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 5, DX_FONTTYPE_ANTIALIASING);
    storyFont = DxLib::CreateFontToHandle("‚l‚r ƒSƒVƒbƒN", 16, 0, DX_FONTTYPE_ANTIALIASING);
    pauseFont = DxLib::CreateFontToHandle("HG‹³‰È‘‘Ì", 24, 8, DX_FONTTYPE_ANTIALIASING_EDGE);
    extraFont = DxLib::CreateFontToHandle("SimSun", 17, 5, DX_FONTTYPE_EDGE);
}
