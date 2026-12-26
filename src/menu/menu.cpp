#include "../modules/title-rank-menu/title.h"
#include "DxLib.h"
#include "../modules/audio-control/audio.h"
#include "../modules/input-state/source-informed/input.h"
#include <math.h>
#include "../modules/special-menu/special.h"
#include "../modules/ui-mappings/ui.h"
#include "../modules/menu-interaction/menu.h"
#include <windows.h>
#include "../modules/scene-loader/mesh.h"
#include "../modules/graphics-wrappers/graphics.h"
#include "../modules/character-rank-menu/character.h"
#include "../modules/graphics-wrappers/ob0/graphics.h"
#include <stdio.h>

extern int rankGraphs[6];
extern int rankGraphs[6], nameFont, descriptionFont, stageFont;
extern int alternateSubMode;

void initializeTitle()
{
    int i;
    menuLights[0].x=GetRand(400)-100;
    menuLights[0].y=-100-GetRand(400);
    menuLights[1].x=GetRand(400)-100;
    menuLights[1].y=580-GetRand(400);
    menuLights[2].x=GetRand(400)+740;
    menuLights[2].y=-100-GetRand(400);
    menuLights[3].x=GetRand(400)+740;
    menuLights[3].y=580-GetRand(400);
    menuLights[4].x=320.0;
    menuLights[4].y=240.0;
    for(i=0;i<=3;i++){
        menuLights[i].red=GetRand(64);
        menuLights[i].green=GetRand(16);
        menuLights[i].blue=GetRand(96)+32;
    }
    menuLights[4].red=0; menuLights[4].green=0; menuLights[4].blue=96;
    for(i=0;i<50;i++){
        menuParticles[i].scale=GetRand(20)*0.025+0.3;
        menuParticles[i].x=GetRand(740)-50;
        menuParticles[i].y=GetRand(580)-50;
        menuParticles[i].vx=GetRand(20)*0.05-0.5;
        menuParticles[i].vy=-menuParticles[i].scale*menuParticles[i].scale*6.0-0.2;
    }
    for(i=0;i<=4;i++){
        titleLetters[i].x=i*100+120;
        titleLetters[i].y=-70.0;
        titleLetters[i].velocity=GetRand(30)*0.1+20.0;
        titleLetters[i].acceleration=-0.8;
        titleLetters[i].angle=GetRand(314)/100;
        titleLetters[i].angleStep=GetRand(120)/2000+0.03;
        titleLetters[i].settled=0;
    }
    playMusic(0,1);
}

int drawTitleScene()
{
    drawMenuBackground(); updateMenuParticles(); drawTitleLetters();
    SetDrawBlendMode(2,255);
    DrawRotaGraphF(160.0f,320.0f,1.0,0.0,portraitGraphs[0][0],1,0);
    SetDrawBlendMode(0,255);
    if(updateTitleMenu()) return 1;
    drawFPS(572,465); waitFrame();
    return 0;
}

int updateTitleMenu()
{
    int alpha;
    switch(menuValues[MENU_STATE]){
    case 0:
        for(int i=0;i<=7;i++){
            DrawStringToHandle(465-i*26,i*30+225,titleMenuLabel(i),menuValues[MENU_TITLE]==i?GetColor(255,207,0):GetColor(128,128,128),titleMenuFont,GetColor(0,0,0));
        }
        if(CheckStatePadOrKey(configpad.up)==1){
            if(menuValues[MENU_TITLE]==0) menuValues[MENU_TITLE]=7;
            else if(menuValues[MENU_TITLE]==3){
                if(omniverseUnlocked()) menuValues[MENU_TITLE]=2;
                else if(extraUnlocked(-1,-1)||0) menuValues[MENU_TITLE]=1;
                else menuValues[MENU_TITLE]=0;
            } else menuValues[MENU_TITLE]--;
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.down)==1){
            if(menuValues[MENU_TITLE]==7) menuValues[MENU_TITLE]=0;
            else if(menuValues[MENU_TITLE]==0){
                if(extraUnlocked(-1,-1)||0) menuValues[MENU_TITLE]=1;
                else menuValues[MENU_TITLE]=3;
            } else if(menuValues[MENU_TITLE]==1){
                if(omniverseUnlocked()) menuValues[MENU_TITLE]=2;
                else menuValues[MENU_TITLE]=3;
            } else menuValues[MENU_TITLE]++;
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.shot)==1){
            if(menuValues[MENU_TITLE]==7) return 1;
            else { menuValues[MENU_STATE]=1; menuValues[MENU_TIME]=0; soundRequests[0]=1; }
        }
        if(CheckStatePadOrKey(configpad.bomb)==1 || CheckStatePadOrKey(configpad.pause)==1){
            soundRequests[0]=1;
            if(menuValues[MENU_TITLE]==7) return 1;
            else menuValues[MENU_TITLE]=7;
        }
        break;
    case 1:
        alpha=(int)((10-menuValues[MENU_TIME])*255/20.0);
        for(int i=0;i<=7;i++){
            if(i==menuValues[MENU_TITLE]) SetDrawBlendMode(0,255);
            else SetDrawBlendMode(1,alpha);
            DrawStringToHandle(465-i*26,i*30+225,titleMenuLabel(i),menuValues[MENU_TITLE]==i?GetColor(255,207,0):GetColor(128,128,128),titleMenuFont,GetColor(207,207,207));
        }
        SetDrawBlendMode(0,255);
        menuValues[MENU_TIME]++;
        if(menuValues[MENU_TIME]==20){
            switch(menuValues[MENU_TITLE]){
            case 0: practiceMode=0; openRankSelect(); break;
            case 1: practiceMode=0; openExtraStart(); break;
            case 2: practiceMode=0; openOmniverseStart(); break;
            case 3: practiceMode=1; openRankSelect(); break;
            case 4: openMusicRoom(); break;
            case 5: openKeyConfig(); break;
            case 6: openOptions(); break;
            case 7: return 1;
            }
        }
        break;
    }
    return 0;
}

void drawMenuBackground()
{
    DrawGraph(0,0,sceneGraphs[0],0);
    SetDrawBlendMode(2,96);
    for (int i=0; i<=4; i++) {
        SetDrawBright(menuLights[i].red, menuLights[i].green, menuLights[i].blue);
        DrawRotaGraphF((float)menuLights[i].x, (float)menuLights[i].y, 8.0, 0.0, sceneGraphs[1],0,0);
    }
    SetDrawBright(254,254,254);
    SetDrawBlendMode(0,255);
}

void updateMenuParticles()
{
    SetDrawBlendMode(2, 160);
    for (int i=0; i<50; i++) {
        menuParticles[i].x += menuParticles[i].vx;
        menuParticles[i].y += menuParticles[i].vy;
        menuParticles[i].vx *= 0.98;
        if (menuParticles[i].y < -50.0) {
            menuParticles[i].y += 580.0;
            menuParticles[i].scale = GetRand(20) * 0.025 + 0.3;
            menuParticles[i].x = GetRand(740) - 50;
            menuParticles[i].vx = GetRand(200) * 0.05 - 5.0;
            menuParticles[i].vy = -menuParticles[i].scale * menuParticles[i].scale * 6.0 - 0.2;
        }
        DrawRotaGraphF((float)menuParticles[i].x, (float)menuParticles[i].y, menuParticles[i].scale, 0.0, sceneGraphs[2], 0, 0);
    }
    SetDrawBlendMode(0,255);
}

void drawMenuTitle(const char *hint, const char *title)
{
    SetDrawBlendMode(2, 255);
    DrawStringToHandle(20, 30, hint, GetColor(0,255,0), hintFont, 0, 0);
    DrawStringToHandle(10, 10, title, GetColor(96,0,0), titleFont, 0, 0);
    SetDrawBlendMode(0, 255);
}

int extraUnlocked(int character,int shot)
{
    if(character==-1){
        if(shot==-1){
            for(int i=0;i<=3;i++){
                for(int j=0;j<=2;j++){
                    for(int k=0;k<=2;k++){
                        if(saveData.stageProgress[i][j][k][5]==2) return 1;
                    }
                }
            }
        } else return 0;
    } else if(shot==-1){
        for(int i=0;i<=3;i++){
            for(int j=0;j<=2;j++){
                if(saveData.stageProgress[i][character][j][5]==2) return 1;
            }
        }
    } else {
        for(int i=0;i<=3;i++){
            if(saveData.stageProgress[i][character][shot][5]==2) return 1;
        }
    }
    return 0;
}

int omniverseUnlocked()
{
    for(int i=0;i<=2;i++){
        for(int j=0;j<=2;j++){
            if(saveData.stageProgress[4][i][j][6]==2) return 1;
        }
    }
    return 0;
}

const char *titleMenuLabel(int index)
{
    switch(index){
    case 0: return "Game Start";
    case 1: return "Extra Start";
    case 2: if(omniverseUnlocked()==1) return "Omniverse Start"; else return "??? Start";
    case 3: return "Practice Start";
    case 4: return "Music Room";
    case 5: return "Key Config";
    case 6: return "Option";
    case 7: return "Quit";
    }
    return "error";
}

void returnToTitle()
{
    scene = 10;
    menuValues[MENU_STATE] = 0;
    menuValues[MENU_TIME] = 0;
    loadSceneGraphics(-1);
}

void drawRankSelectScene()
{
    drawMenuBackground(); updateMenuParticles(); updateRankSelect();
    drawMenuTitle("どこで泳ぐ？","Rank Select");
    drawFPS(572,465); waitFrame();
}

void updateRankSelect()
{
    int i;
    for(i=0;i<=3;i++){
        approachValue(&rankTitle[i].position,rankTitle[i].targetPosition,10.0);
        approachValue(&rankTitle[i].scale,rankTitle[i].targetScale,10.0);
        approachValue(&rankTitle[i].alpha,rankTitle[i].targetAlpha,10.0);
        SetDrawBlendMode(2,(int)rankTitle[i].alpha);
        DrawRotaGraphF(320.0f,(float)rankTitle[i].position,rankTitle[i].scale,0.0,rankGraphs[i],0,0);
    }
    SetDrawBlendMode(0,255);
    switch(menuValues[MENU_STATE]){
    case 0:
        if(CheckStatePadOrKey(configpad.up)==1){
            if(menuValues[MENU_DIFFICULTY]==0) menuValues[MENU_DIFFICULTY]=3; else menuValues[MENU_DIFFICULTY]--;
            for(i=0;i<=3;i++){
                rankTitle[i].targetPosition=(i-menuValues[MENU_DIFFICULTY])*128+260;
                rankTitle[i].targetScale=i==menuValues[MENU_DIFFICULTY]?1.0:0.4;
            }
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.down)==1){
            if(menuValues[MENU_DIFFICULTY]==3) menuValues[MENU_DIFFICULTY]=0; else menuValues[MENU_DIFFICULTY]++;
            for(i=0;i<=3;i++){
                rankTitle[i].targetPosition=(i-menuValues[MENU_DIFFICULTY])*128+260;
                rankTitle[i].targetScale=i==menuValues[MENU_DIFFICULTY]?1.0:0.4;
            }
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.shot)==1){
            menuValues[MENU_STATE]=1; menuValues[MENU_TIME]=0;
            for(i=0;i<=3;i++) rankTitle[i].targetAlpha=i==menuValues[MENU_DIFFICULTY]?255:0;
            soundRequests[0]=1;
        } else if(CheckStatePadOrKey(configpad.bomb)==1){
            menuValues[MENU_STATE]=2; menuValues[MENU_TIME]=0;
            for(i=0;i<=3;i++) rankTitle[i].targetAlpha=0.0;
            soundRequests[1]=1;
        }
        break;
    case 1:
        menuValues[MENU_TIME]++;
        if(menuValues[MENU_TIME]==20) rankTitle[menuValues[MENU_DIFFICULTY]].targetPosition=-170.0;
        else if(menuValues[MENU_TIME]==40){difficulty=menuValues[MENU_DIFFICULTY]; openCharacterSelect();}
        break;
    case 2:
        menuValues[MENU_TIME]++;
        if(menuValues[MENU_TIME]==20) returnToTitle();
        break;
    }
}

void drawCharacterSelectScene()
{
    drawMenuBackground(); updateMenuParticles(); updateCharacterSelect();
    if(menuValues[MENU_STATE]<=9) drawMenuTitle("だれが泳ぐ？","Player Select");
    else if(menuValues[MENU_STATE]<=19) drawMenuTitle("何を持っていく？","Weapon Select");
    else if(menuValues[MENU_STATE]<=29) drawMenuTitle("ステージはどれ？","Stage Select");
    else if(menuValues[MENU_STATE]<=39) drawMenuTitle("対戦相手はだれ？","Enemy Select");
    drawFPS(572,465); waitFrame();
}

void updateCharacterSelect()
{
    int i;
    SetDrawBlendMode(2,255);
    approachValue(&rankTitle[difficulty].position,rankTitle[difficulty].targetPosition,10.0);
    DrawRotaGraphF(512.0f,(float)rankTitle[difficulty].position,0.2,0.0,rankGraphs[difficulty],0,0);
    SetDrawBlendMode(0,255);
    // Constant conditions are visible in the original at 5e73ad/5e75ab.
    if(difficulty==4 && !extraUnlocked(menuValues[MENU_CHARACTER],-1) && 1){
        drawCenterText(320.0,50.0,characterDescription(menuValues[MENU_CHARACTER],3,0),GetColor(127,103,0),nameFont);
        DrawStringToHandle(192,98,characterDescription(menuValues[MENU_CHARACTER],4,0),GetColor(127,127,111),descriptionFont);
        DrawStringToHandle(192,118,characterDescription(menuValues[MENU_CHARACTER],5,0),GetColor(127,127,111),descriptionFont);
    } else {
        drawCenterText(320.0,50.0,characterDescription(menuValues[MENU_CHARACTER],3,0),GetColor(255,207,0),nameFont);
        DrawStringToHandle(192,98,characterDescription(menuValues[MENU_CHARACTER],4,0),GetColor(255,255,223),descriptionFont);
        DrawStringToHandle(192,118,characterDescription(menuValues[MENU_CHARACTER],5,0),GetColor(255,255,223),descriptionFont);
    }
    approachValue(&shotPanelAlpha,shotPanelTargetAlpha,4.0);
    if(difficulty==4 && !extraUnlocked(menuValues[MENU_CHARACTER],menuValues[MENU_SHOT]) && 1){
        for(i=0;i<=2;i++){
            approachValue(&shotChoice[i].position,shotChoice[i].targetPosition,4.0);
            approachValue(&shotChoice[i].alpha,shotChoice[i].targetAlpha,4.0);
            SetDrawBlendMode(1,(int)shotPanelAlpha);
            DrawStringToHandle((int)shotChoice[i].position,i*100+170,characterDescription(menuValues[MENU_CHARACTER],i,0),GetColor(64,128,128),nameFont);
            SetDrawBlendMode(1,(int)shotChoice[i].alpha);
            DrawStringToHandle((int)shotChoice[i].position,i*100+210,characterDescription(menuValues[MENU_CHARACTER],i,1),GetColor(111,128,128),descriptionFont);
            DrawStringToHandle((int)shotChoice[i].position,i*100+230,characterDescription(menuValues[MENU_CHARACTER],i,2),GetColor(111,128,128),descriptionFont);
        }
    } else {
        for(i=0;i<=2;i++){
            approachValue(&shotChoice[i].position,shotChoice[i].targetPosition,4.0);
            approachValue(&shotChoice[i].alpha,shotChoice[i].targetAlpha,4.0);
            SetDrawBlendMode(1,(int)shotPanelAlpha);
            DrawStringToHandle((int)shotChoice[i].position,i*100+170,characterDescription(menuValues[MENU_CHARACTER],i,0),i==menuValues[MENU_SHOT]?GetColor(128,255,255):GetColor(64,128,128),nameFont);
            SetDrawBlendMode(1,(int)shotChoice[i].alpha);
            DrawStringToHandle((int)shotChoice[i].position,i*100+210,characterDescription(menuValues[MENU_CHARACTER],i,1),GetColor(223,255,255),descriptionFont);
            DrawStringToHandle((int)shotChoice[i].position,i*100+230,characterDescription(menuValues[MENU_CHARACTER],i,2),GetColor(223,255,255),descriptionFont);
        }
    }
    SetDrawBlendMode(0,255);
    switch(menuValues[MENU_STATE]){
    case 0:
        if(CheckStatePadOrKey(configpad.left)==1){
            menuValues[MENU_CHARACTER_FLAG]=0;
            if(menuValues[MENU_CHARACTER]==0) menuValues[MENU_CHARACTER]=2; else menuValues[MENU_CHARACTER]--;
            switch(menuValues[MENU_CHARACTER]){
            case 0:
                setPortraitTarget(0,320.0,320.0,1.0,255.0);
                setPortraitTarget(1,480.0,375.0,0.6,255.0);
                setPortraitTarget(2,160.0,375.0,0.6,255.0);
                break;
            case 1:
                setPortraitTarget(1,320.0,320.0,1.0,255.0);
                setPortraitTarget(2,480.0,375.0,0.6,255.0);
                setPortraitTarget(0,160.0,375.0,0.6,255.0);
                break;
            case 2:
                setPortraitTarget(2,320.0,320.0,1.0,255.0);
                setPortraitTarget(0,480.0,375.0,0.6,255.0);
                setPortraitTarget(1,160.0,375.0,0.6,255.0);
                break;
            }
            menuValues[MENU_SHOT]=0; soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.right)==1){
            menuValues[MENU_CHARACTER_FLAG]=1;
            if(menuValues[MENU_CHARACTER]==2) menuValues[MENU_CHARACTER]=0; else menuValues[MENU_CHARACTER]++;
            switch(menuValues[MENU_CHARACTER]){
            case 0:
                setPortraitTarget(0,320.0,320.0,1.0,255.0);
                setPortraitTarget(1,480.0,375.0,0.6,255.0);
                setPortraitTarget(2,160.0,375.0,0.6,255.0);
                break;
            case 1:
                setPortraitTarget(1,320.0,320.0,1.0,255.0);
                setPortraitTarget(2,480.0,375.0,0.6,255.0);
                setPortraitTarget(0,160.0,375.0,0.6,255.0);
                break;
            case 2:
                setPortraitTarget(2,320.0,320.0,1.0,255.0);
                setPortraitTarget(0,480.0,375.0,0.6,255.0);
                setPortraitTarget(1,160.0,375.0,0.6,255.0);
                break;
            }
            menuValues[MENU_SHOT]=0; soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.shot)==1){
            menuValues[MENU_STATE]=10; menuValues[MENU_TIME]=0;
            switch(menuValues[MENU_CHARACTER]){
            case 0:
                setPortraitTarget(0,116.0,320.0,1.0,255.0);
                setPortraitTarget(1,480.0,375.0,0.6,0.0);
                setPortraitTarget(2,160.0,375.0,0.6,0.0);
                break;
            case 1:
                setPortraitTarget(1,116.0,320.0,1.0,255.0);
                setPortraitTarget(2,480.0,375.0,0.6,0.0);
                setPortraitTarget(0,160.0,375.0,0.6,0.0);
                break;
            case 2:
                setPortraitTarget(2,116.0,320.0,1.0,255.0);
                setPortraitTarget(0,480.0,375.0,0.6,0.0);
                setPortraitTarget(1,160.0,375.0,0.6,0.0);
                break;
            }
            for(int i=0;i<=2;i++){
                shotChoice[i].position=320.0;
                if(i==menuValues[MENU_SHOT]){ shotChoice[i].targetPosition=250.0; shotChoice[i].targetAlpha=255.0; }
                else { shotChoice[i].targetPosition=320.0; shotChoice[i].targetAlpha=0.0; }
            }
            shotPanelTargetAlpha=255.0; soundRequests[0]=1;
        } else if(CheckStatePadOrKey(configpad.bomb)==1){
            menuValues[MENU_STATE]=2; menuValues[MENU_TIME]=0;
            for(i=0;i<=2;i++) characterPortrait[i].targetAlpha=0.0;
            rankTitle[difficulty].targetPosition=-34.0; soundRequests[1]=1;
        }
        break;
    case 2:
        menuValues[MENU_TIME]++;
        if(menuValues[MENU_TIME]==20){
            if(difficulty==4) openExtraStart();
            else if(difficulty==5) openOmniverseStart();
            else openRankSelect();
        }
        break;
    case 10:
        if(CheckStatePadOrKey(configpad.up)==1){
            if(menuValues[MENU_SHOT]==0) menuValues[MENU_SHOT]=2; else menuValues[MENU_SHOT]--;
            for(int i=0;i<=2;i++){
                if(i==menuValues[MENU_SHOT]){ shotChoice[i].targetPosition=250.0; shotChoice[i].targetAlpha=255.0; }
                else { shotChoice[i].targetPosition=320.0; shotChoice[i].targetAlpha=0.0; }
            }
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.down)==1){
            if(menuValues[MENU_SHOT]==2) menuValues[MENU_SHOT]=0; else menuValues[MENU_SHOT]++;
            for(int i=0;i<=2;i++){
                if(i==menuValues[MENU_SHOT]){ shotChoice[i].targetPosition=250.0; shotChoice[i].targetAlpha=255.0; }
                else { shotChoice[i].targetPosition=320.0; shotChoice[i].targetAlpha=0.0; }
            }
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.shot)==1){
            if(practiceMode!=0){
                menuValues[MENU_STATE]=20; menuValues[MENU_TIME]=0;
                for(int i=0;i<=2;i++) if(i!=menuValues[MENU_SHOT]) shotChoice[i].targetPosition=640.0;
                soundRequests[0]=1;
            } else if(difficulty==5){
                menuValues[MENU_STATE]=30; menuValues[MENU_TIME]=0;
                for(int i=0;i<=2;i++) if(i!=menuValues[MENU_SHOT]) shotChoice[i].targetPosition=640.0;
                soundRequests[0]=1;
            } else if(difficulty==4){
                // Original short-circuit OR 0 at 5e8481 (disabled unlock override).
                if(extraUnlocked(menuValues[MENU_CHARACTER],menuValues[MENU_SHOT]) || 0){
                    menuValues[MENU_STATE]=11; menuValues[MENU_TIME]=0;
                    for(int i=0;i<=2;i++) if(i!=menuValues[MENU_SHOT]) shotChoice[i].targetPosition=640.0;
                    soundRequests[0]=1;
                } else soundRequests[1]=1;
            } else {
                menuValues[MENU_STATE]=11; menuValues[MENU_TIME]=0;
                for(int i=0;i<=2;i++) if(i!=menuValues[MENU_SHOT]) shotChoice[i].targetPosition=640.0;
                soundRequests[0]=1;
            }
        }
        if(CheckStatePadOrKey(configpad.bomb)==1){
            menuValues[MENU_STATE]=0; menuValues[MENU_TIME]=0;
            characterPortrait[menuValues[MENU_CHARACTER]].targetX=320.0;
            for(i=0;i<=2;i++){
                characterPortrait[i].targetAlpha=255.0;
                shotChoice[i].targetAlpha=0.0;
            }
            shotPanelTargetAlpha=0.0; soundRequests[1]=1;
        }
        break;
    case 11:
        menuValues[MENU_TIME]++;
        if(menuValues[MENU_TIME]==20){
            playerCharacter=menuValues[MENU_CHARACTER];
            playerShot=menuValues[MENU_SHOT];
            sceneMode=difficulty<=3?0:6;
            scene=99;
        }
        break;
    case 20:
        SetDrawBlendMode(4,255);
        DrawBox(0,144,640,456,GetColor(200,200,200),1);
        DrawBox(60,144,580,456,GetColor(170,170,170),1);
        DrawBox(120,144,520,456,GetColor(140,140,140),1);
        DrawBox(180,144,460,456,GetColor(110,110,110),1);
        DrawBox(240,144,400,456,GetColor(80,80,80),1);
        SetDrawBlendMode(0,255);
        for(i=0;i<=5;i++){
            if(saveData.stageProgress[difficulty][menuValues[MENU_CHARACTER]][menuValues[MENU_SHOT]][i]!=0 || 0)
                drawCenterText(320.0,i*44+176,stageName(i),i==menuValues[MENU_STAGE]?GetColor(255,255,0):GetColor(160,160,160),stageFont);
            else
                drawCenterText(320.0,i*44+176,"------",i==menuValues[MENU_STAGE]?GetColor(255,255,0):GetColor(160,160,160),stageFont);
        }
        if(CheckStatePadOrKey(configpad.up)==1){
            if(menuValues[MENU_STAGE]==0) menuValues[MENU_STAGE]=5; else menuValues[MENU_STAGE]--;
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.down)==1){
            if(menuValues[MENU_STAGE]==5) menuValues[MENU_STAGE]=0; else menuValues[MENU_STAGE]++;
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.shot)==1){
            if(saveData.stageProgress[difficulty][menuValues[MENU_CHARACTER]][menuValues[MENU_SHOT]][menuValues[MENU_STAGE]]!=0 || 0){
                // Original disabled alternate mode input, unreachable but emitted code 5e8954..5e899f.
                if(0){
                    if(CheckStatePadOrKey(configpad.left)) alternateSubMode=1;
                    else if(CheckStatePadOrKey(configpad.right)) alternateSubMode=3;
                    else alternateSubMode=0;
                }
                menuValues[MENU_STATE]=21; menuValues[MENU_TIME]=0; soundRequests[0]=1;
            } else soundRequests[1]=1;
        }
        if(CheckStatePadOrKey(configpad.bomb)==1){
            menuValues[MENU_STATE]=10; menuValues[MENU_TIME]=0;
            for(int i=0;i<=2;i++){
                if(i==menuValues[MENU_SHOT]){ shotChoice[i].targetPosition=250.0; shotChoice[i].targetAlpha=255.0; }
                else { shotChoice[i].targetPosition=320.0; shotChoice[i].targetAlpha=0.0; }
            }
            soundRequests[1]=1;
        }
        break;
    case 21:
        menuValues[MENU_TIME]++;
        if(menuValues[MENU_TIME]==20){
            playerCharacter=menuValues[MENU_CHARACTER];
            playerShot=menuValues[MENU_SHOT];
            sceneMode=menuValues[MENU_STAGE];
            scene=99;
        }
        break;
    case 30:
        SetDrawBlendMode(4,255);
        DrawBox(80,144,720,456,GetColor(200,200,200),1);
        DrawBox(140,144,660,456,GetColor(170,170,170),1);
        DrawBox(200,144,600,456,GetColor(140,140,140),1);
        DrawBox(260,144,540,456,GetColor(110,110,110),1);
        DrawBox(320,144,480,456,GetColor(80,80,80),1);
        SetDrawBlendMode(0,255);
        for(i=0;i<=7;i++){
            drawCenterText(400.0,i*32+176,bossName(i),i==menuValues[MENU_STAGE]?GetColor(255,255,0):GetColor(160,160,160),stageFont);
        }
        if(CheckStatePadOrKey(configpad.up)==1){
            if(menuValues[MENU_STAGE]==0) menuValues[MENU_STAGE]=7; else menuValues[MENU_STAGE]--;
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.down)==1){
            if(menuValues[MENU_STAGE]==7) menuValues[MENU_STAGE]=0; else menuValues[MENU_STAGE]++;
            soundRequests[2]=1;
        }
        if(CheckStatePadOrKey(configpad.shot)==1){
            menuValues[MENU_STATE]=31; menuValues[MENU_TIME]=0; soundRequests[0]=1;
        }
        if(CheckStatePadOrKey(configpad.bomb)==1){
            menuValues[MENU_STATE]=10; menuValues[MENU_TIME]=0;
            for(int i=0;i<=2;i++){
                if(i==menuValues[MENU_SHOT]){ shotChoice[i].targetPosition=250.0; shotChoice[i].targetAlpha=255.0; }
                else { shotChoice[i].targetPosition=320.0; shotChoice[i].targetAlpha=0.0; }
            }
            soundRequests[1]=1;
        }
        break;
    case 31:
        menuValues[MENU_TIME]++;
        if(menuValues[MENU_TIME]==20){
            playerCharacter=menuValues[MENU_CHARACTER];
            playerShot=menuValues[MENU_SHOT];
            sceneMode=7;
            scene=99;
        }
        break;
    }
    updatePortraits();
}

void drawTitleLetters()
{
    SetDrawBlendMode(2,255);
    for(int i=0;i<=4;i++){
        titleLetters[i].angle=titleLetters[i].angle+titleLetters[i].angleStep;
        if(titleLetters[i].settled==0){
            titleLetters[i].y=titleLetters[i].y+titleLetters[i].velocity;
            titleLetters[i].velocity=titleLetters[i].velocity+titleLetters[i].acceleration;
            if(titleLetters[i].velocity<=0.0){
                titleLetters[i].acceleration=titleLetters[i].acceleration*0.92;
                titleLetters[i].velocity=titleLetters[i].velocity*0.9;
                if(titleLetters[i].y<=100.0) titleLetters[i].settled=1;
            }
        }
        DrawRotaGraphF((float)titleLetters[i].x,(float)titleLetters[i].y,1.0,sin(titleLetters[i].angle)/8.0,titleLetterGraphs[i],0,0);
    }
    SetDrawBlendMode(0,255);
}

void openRankSelect()
{
    scene=11;
    menuValues[MENU_STATE]=0;
    menuValues[MENU_TIME]=0;
    for(int i=0;i<=3;i++){
        rankTitle[i].position=(i-menuValues[MENU_DIFFICULTY])*128+260;
        rankTitle[i].scale=0.8;
        rankTitle[i].alpha=0.0;
        rankTitle[i].targetPosition=rankTitle[i].position;
        rankTitle[i].targetScale=(i==menuValues[MENU_DIFFICULTY]?1.0:0.4);
        rankTitle[i].targetAlpha=255.0;
    }
}

void openCharacterSelect()
{
    scene=12;
    menuValues[MENU_STATE]=0;
    menuValues[MENU_TIME]=0;
    menuValues[MENU_CHARACTER_FLAG]=1;
    switch(menuValues[MENU_CHARACTER]) {
    case 0:
        characterPortrait[0].x=320.0;
        characterPortrait[0].y=375.0;
        characterPortrait[0].alpha=0.0;
        characterPortrait[0].scale=0.8;
        characterPortrait[1].x=480.0;
        characterPortrait[1].y=375.0;
        characterPortrait[1].alpha=0.0;
        characterPortrait[1].scale=0.8;
        characterPortrait[2].x=160.0;
        characterPortrait[2].y=375.0;
        characterPortrait[2].alpha=0.0;
        characterPortrait[2].scale=0.8*1.15;
        setPortraitTarget(0,320.0,320.0,1.0,255.0);
        setPortraitTarget(1,480.0,375.0,0.6,255.0);
        setPortraitTarget(2,160.0,375.0,0.6,255.0);
        break;
    case 1:
        characterPortrait[1].x=320.0;
        characterPortrait[1].y=375.0;
        characterPortrait[1].alpha=0.0;
        characterPortrait[1].scale=0.8;
        characterPortrait[2].x=480.0;
        characterPortrait[2].y=375.0;
        characterPortrait[2].alpha=0.0;
        characterPortrait[2].scale=0.8*1.15;
        characterPortrait[0].x=160.0;
        characterPortrait[0].y=375.0;
        characterPortrait[0].alpha=0.0;
        characterPortrait[0].scale=0.8;
        setPortraitTarget(1,320.0,320.0,1.0,255.0);
        setPortraitTarget(2,480.0,375.0,0.6,255.0);
        setPortraitTarget(0,160.0,375.0,0.6,255.0);
        break;
    case 2:
        characterPortrait[2].x=320.0;
        characterPortrait[2].y=375.0;
        characterPortrait[2].alpha=0.0;
        characterPortrait[2].scale=0.8*1.15;
        characterPortrait[0].x=480.0;
        characterPortrait[0].y=375.0;
        characterPortrait[0].alpha=0.0;
        characterPortrait[0].scale=0.8;
        characterPortrait[1].x=160.0;
        characterPortrait[1].y=375.0;
        characterPortrait[1].alpha=0.0;
        characterPortrait[1].scale=0.8;
        setPortraitTarget(2,320.0,320.0,1.0,255.0);
        setPortraitTarget(0,480.0,375.0,0.6,255.0);
        setPortraitTarget(1,160.0,375.0,0.6,255.0);
        break;
    }
    rankTitle[difficulty].position=-34.0;
    rankTitle[difficulty].targetPosition=34.0;
    for (int i=0;i<=2;i++) {
        shotChoice[i].position=320.0;
        shotChoice[i].targetPosition=(i==menuValues[MENU_SHOT] ? 250 : 320);
        shotChoice[i].alpha=0.0;
        shotChoice[i].targetAlpha=0.0;
    }
    shotPanelAlpha=0.0;
    shotPanelTargetAlpha=0.0;
}

void updatePortraits()
{
    for(int i=0;i<=2;i++){
        approachValue(&characterPortrait[i].x,characterPortrait[i].targetX,10.0);
        approachValue(&characterPortrait[i].y,characterPortrait[i].targetY,10.0);
        approachValue(&characterPortrait[i].scale,characterPortrait[i].targetScale,10.0);
        approachValue(&characterPortrait[i].alpha,characterPortrait[i].targetAlpha,10.0);
    }
    switch(menuValues[MENU_CHARACTER]){
    case 0:
        if(menuValues[MENU_CHARACTER_FLAG]!=0) drawPortraits(1,2,0); else drawPortraits(2,1,0);
        break;
    case 1:
        if(menuValues[MENU_CHARACTER_FLAG]!=0) drawPortraits(2,0,1); else drawPortraits(0,2,1);
        break;
    case 2:
        if(menuValues[MENU_CHARACTER_FLAG]!=0) drawPortraits(0,1,2); else drawPortraits(1,0,2);
        break;
    }
}

void drawPortraits(int a,int b,int c)
{
    SetDrawBlendMode(1,(int)characterPortrait[a].alpha);
    DrawRotaGraphF((float)characterPortrait[a].x,(float)characterPortrait[a].y,characterPortrait[a].scale,0.0,portraitGraphs[a][0],1,0);
    SetDrawBlendMode(1,(int)characterPortrait[b].alpha);
    DrawRotaGraphF((float)characterPortrait[b].x,(float)characterPortrait[b].y,characterPortrait[b].scale,0.0,portraitGraphs[b][0],1,0);
    SetDrawBlendMode(1,(int)characterPortrait[c].alpha);
    DrawRotaGraphF((float)characterPortrait[c].x,(float)characterPortrait[c].y,characterPortrait[c].scale,0.0,portraitGraphs[c][0],1,0);
    SetDrawBlendMode(0,255);
}

void setPortraitTarget(int character,double x,double y,double scale,double alpha)
{
    characterPortrait[character].targetX=x;
    characterPortrait[character].targetY=y;
    characterPortrait[character].targetScale=characterScale(character,scale);
    characterPortrait[character].targetAlpha=alpha;
}

double characterScale(int character,double scale)
{
    if (character == 2) scale *= 1.15;
    return scale;
}

const char *characterDescription(int character,int category,int line)
{
    switch(character){
    case 0:
        switch(category){
        case 3: return "博麗 霊夢";
        case 4: return "特技：喰らいボム有効時間が長い";
        case 5: return "　　　酸素点が増えやすい";
        case 0:
            switch(line){
            case 0: return "前方集中装備";
            case 1: return "ショット：「インフラレッドディテクター」";
            case 2: return "スペルカード：赤符「赤外結界」";
            }
        case 1:
            switch(line){
            case 0: return "自動照準装備";
            case 1: return "ショット：「ホーミングレーザーサイト」";
            case 2: return "スペルカード：朱符「夢想妙朱」";
            }
        case 2:
            switch(line){
            case 0: return "無限花序装備";
            case 1: return "ショット：「スカーレットフレイム」";
            case 2: return "スペルカード：緋符「陰陽緋玉」";
            }
        }
        break;
    case 1:
        switch(category){
        case 3: return "霧雨 魔理沙";
        case 4: return "特技：アイテム吸収範囲が広い";
        case 5: return "　　　水素点が増えやすい";
        case 0:
            switch(line){
            case 0: return "追尾配置装備";
            case 1: return "ショット：「スターインプリンティング」";
            case 2: return "スペルカード：青符「シリウスムーヴメント」";
            }
        case 1:
            switch(line){
            case 0: return "光速貫通装備";
            case 1: return "ショット：「コンステレーションレーザー」";
            case 2: return "スペルカード：藍符「ブルースパーク」";
            }
        case 2:
            switch(line){
            case 0: return "方向回転装備";
            case 1: return "ショット：「スカイイルミネーション」";
            case 2: return "スペルカード：蒼符「ブルースカイサンライト」";
            }
        }
        break;
    case 2:
        switch(category){
        case 3: return "東風谷 早苗";
        case 4: return "特技：メインショットの威力が高い";
        case 5: return "　　　ミス時にパワーを回復しやすい";
        case 0:
            switch(line){
            case 0: return "広狭二種装備";
            case 1: return "ショット：「神奈子様の神徳」";
            case 2: return "スペルカード：緑符「スプリングイーストウィンド」";
            }
        case 1:
            switch(line){
            case 0: return "超広範囲装備";
            case 1: return "ショット：「諏訪子様の鉄の輪」";
            case 2: return "スペルカード：翠符「翡翠色の海」";
            }
        case 2:
            switch(line){
            case 0: return "熱核爆弾装備";
            case 1: return "ショット：「サブマリンサン」";
            case 2: return "スペルカード：碧符「グリーンフラッシュ」";
            }
        }
    }
    return "error";
}

void drawExtraStartScene()
{
    drawMenuBackground(); updateMenuParticles(); updateExtraStart();
    drawMenuTitle("どこで泳ぐ？","Rank Select");
    drawFPS(572,465); waitFrame();
}

void updateExtraStart()
{
    approachValue(&rankTitle[4].position,rankTitle[4].targetPosition,10.0);
    approachValue(&rankTitle[4].scale,rankTitle[4].targetScale,10.0);
    approachValue(&rankTitle[4].alpha,rankTitle[4].targetAlpha,10.0);
    SetDrawBlendMode(2,(int)rankTitle[4].alpha);
    DrawRotaGraphF(320.0f,(float)rankTitle[4].position,rankTitle[4].scale,0.0,rankGraphs[4],0,0);
    SetDrawBlendMode(0,255);
    switch(menuValues[MENU_STATE]) {
    case 0:
        if (CheckStatePadOrKey(configpad.shot)==1) {
            menuValues[MENU_STATE]=1; menuValues[MENU_TIME]=0; rankTitle[4].targetAlpha=255.0; soundRequests[0]=1;
        } else if (CheckStatePadOrKey(configpad.bomb)==1) {
            menuValues[MENU_STATE]=2; menuValues[MENU_TIME]=0; rankTitle[4].targetAlpha=0.0; soundRequests[1]=1;
        }
        break;
    case 1:
        menuValues[MENU_TIME]++;
        if (menuValues[MENU_TIME]==20) rankTitle[4].targetPosition=-160.0;
        else if (menuValues[MENU_TIME]==40) { difficulty=4; openCharacterSelect(); }
        break;
    case 2:
        menuValues[MENU_TIME]++;
        if (menuValues[MENU_TIME]==20) returnToTitle();
        break;
    }
}

void drawOmniverseStartScene()
{
    drawMenuBackground(); updateMenuParticles(); updateOmniverseStart();
    drawMenuTitle("どこで泳ぐ？","Rank Select");
    drawFPS(572,465); waitFrame();
}

void updateOmniverseStart()
{
    approachValue(&rankTitle[5].position,rankTitle[5].targetPosition,10.0);
    approachValue(&rankTitle[5].scale,rankTitle[5].targetScale,10.0);
    approachValue(&rankTitle[5].alpha,rankTitle[5].targetAlpha,10.0);
    SetDrawBlendMode(2,(int)rankTitle[5].alpha);
    DrawRotaGraphF(320.0f,(float)rankTitle[5].position,rankTitle[5].scale,0.0,rankGraphs[5],0,0);
    SetDrawBlendMode(0,255);
    switch(menuValues[MENU_STATE]) {
    case 0:
        if (CheckStatePadOrKey(configpad.shot)==1) {
            menuValues[MENU_STATE]=1; menuValues[MENU_TIME]=0; rankTitle[5].targetAlpha=255.0; soundRequests[0]=1;
        } else if (CheckStatePadOrKey(configpad.bomb)==1) {
            menuValues[MENU_STATE]=2; menuValues[MENU_TIME]=0; rankTitle[5].targetAlpha=0.0; soundRequests[1]=1;
        }
        break;
    case 1:
        menuValues[MENU_TIME]++;
        if (menuValues[MENU_TIME]==20) rankTitle[5].targetPosition=-160.0;
        else if (menuValues[MENU_TIME]==40) { difficulty=5; openCharacterSelect(); }
        break;
    case 2:
        menuValues[MENU_TIME]++;
        if (menuValues[MENU_TIME]==20) returnToTitle();
        break;
    }
}

void drawMusicRoomScene()
{
    drawMenuBackground(); updateMenuParticles(); updateMusicRoom();
    drawMenuTitle("五分前の音楽","Music Room");
    drawFPS(572,465); waitFrame();
}

void updateMusicRoom()
{
    for (int i=0;i<=16;i++) {
        if (i==menuValues[MENU_MUSIC]) {
            if (musicListX[i]>60.0) musicListX[i]-=1.0;
        } else {
            if (musicListX[i]<64.0) musicListX[i]+=1.0;
        }
        if (menuValues[MENU_MUSIC_TOP]<=i && i<=menuValues[MENU_MUSIC_TOP]+9) {
            if (i+1<=9) {
                DrawFormatString((int)musicListX[i],(i-menuValues[MENU_MUSIC_TOP])*20+98,i==menuValues[MENU_MUSIC]?GetColor(255,255,128):GetColor(128,128,128),"No. %d  %s",i+1,musicTitle(i));
            } else {
                DrawFormatString((int)musicListX[i],(i-menuValues[MENU_MUSIC_TOP])*20+98,i==menuValues[MENU_MUSIC]?GetColor(255,255,128):GetColor(128,128,128),"No. %d %s",i+1,musicTitle(i));
            }
        }
    }
    DrawFormatString(68,324,GetColor(255,255,255),"♪%s",musicTitle(currentMusic));
    DrawFormatString(68,357,GetColor(255,255,255),"%s",themeDescription(currentMusic));
    switch(menuValues[MENU_STATE]) {
    case 0:
        if (CheckStatePadOrKey(configpad.up)==1) {
            if (menuValues[MENU_MUSIC]==0) { menuValues[MENU_MUSIC]=16; menuValues[MENU_MUSIC_TOP]=7; }
            else menuValues[MENU_MUSIC]--;
            if (menuValues[MENU_MUSIC]<menuValues[MENU_MUSIC_TOP]) menuValues[MENU_MUSIC_TOP]--;
            soundRequests[2]=1;
        }
        if (CheckStatePadOrKey(configpad.down)==1) {
            if (menuValues[MENU_MUSIC]==16) { menuValues[MENU_MUSIC]=0; menuValues[MENU_MUSIC_TOP]=0; }
            else menuValues[MENU_MUSIC]++;
            if (menuValues[MENU_MUSIC]>menuValues[MENU_MUSIC_TOP]+9) menuValues[MENU_MUSIC_TOP]++;
            soundRequests[2]=1;
        }
        if (CheckStatePadOrKey(configpad.shot)==1) {
            playMusic(menuValues[MENU_MUSIC],1);
        } else if (CheckStatePadOrKey(configpad.bomb)==1) {
            menuValues[MENU_STATE]=1; menuValues[MENU_TIME]=0; soundRequests[1]=1;
        }
        break;
    case 1:
        menuValues[MENU_TIME]++;
        if (menuValues[MENU_TIME]==20) {
            if (currentMusic!=0) playMusic(0,1);
            returnToTitle();
        }
        break;
    }
}

void drawKeyConfigScene()
{
    drawMenuBackground();
    updateMenuParticles();
    updateKeyConfig();
    if (menuValues[MENU_STATE]==2)
        drawMenuTitle("パッドを入力","Key Config");
    else
        drawMenuTitle("変更する入力を選択","Key Config");
    drawFPS(572,465);
    waitFrame();
}

void updateKeyConfig()
{
    int i, PadInput, mul=1;
    SetFontSize(30);
    for (i=0;i<=8;i++) {
        DrawFormatString(230,i*38+90,i==menuValues[MENU_KEY_CONFIG] ? GetColor(255,255,255) : GetColor(128,128,128),"%s",keyName(i));
        DrawFormatString(335,i*38+90,i==menuValues[MENU_KEY_CONFIG] ? GetColor(255,255,128) : GetColor(128,128,64),"%d",keyAssignment(i));
    }
    drawCenterFormat(320.0,432.0,i==menuValues[MENU_KEY_CONFIG] ? GetColor(255,255,255) : GetColor(128,128,128),"Quit");
    SetFontSize(16);
    switch(menuValues[MENU_STATE]) {
    case 0:
        if (CheckStatePadOrKey(configpad.up)==1) {
            if (menuValues[MENU_KEY_CONFIG]==0) menuValues[MENU_KEY_CONFIG]=9;
            else menuValues[MENU_KEY_CONFIG]--;
            soundRequests[2]=1;
        }
        if (CheckStatePadOrKey(configpad.down)==1) {
            if (menuValues[MENU_KEY_CONFIG]==9) menuValues[MENU_KEY_CONFIG]=0;
            else menuValues[MENU_KEY_CONFIG]++;
            soundRequests[2]=1;
        }
        if (CheckStatePadOrKey(configpad.shot)==1) {
            if (menuValues[MENU_KEY_CONFIG]==9) {
                configpad.left=editPad.left; configpad.right=editPad.right; configpad.up=editPad.up; configpad.down=editPad.down;
                configpad.shot=editPad.shot; configpad.bomb=editPad.bomb; configpad.slow=editPad.slow; configpad.pause=editPad.pause; configpad.skip=editPad.skip;
                saveSettingsAndScores();
                menuValues[MENU_STATE]=3;
                menuValues[MENU_TIME]=0;
                soundRequests[0]=1;
            } else {
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
                soundRequests[0]=1;
            }
        } else if (CheckStatePadOrKey(configpad.bomb)==1) {
            menuValues[MENU_STATE]=3; menuValues[MENU_TIME]=0; soundRequests[1]=1;
        }
        break;
    case 1:
        if (CheckStatePadOrKey(configpad.shot)==0) {
            menuValues[MENU_STATE]=2; menuValues[MENU_TIME]=0;
        }
        break;
    case 2:
        PadInput=GetJoypadInputState(DX_INPUT_PAD1);
        for (i=0;i<16;i++) {
            if (PadInput & mul) break;
            mul <<= 1;
        }
        if (i==16) break;
        switch (menuValues[MENU_KEY_CONFIG]) {
            case 0: editPad.left=i; break;
            case 1: editPad.right=i; break;
            case 2: editPad.up=i; break;
            case 3: editPad.down=i; break;
            case 4: editPad.shot=i; break;
            case 5: editPad.bomb=i; break;
            case 6: editPad.slow=i; break;
            case 7: editPad.pause=i; break;
            case 8: editPad.skip=i; break;
        }
        menuValues[MENU_STATE]=0; menuValues[MENU_TIME]=0; soundRequests[0]=1;
        break;
    case 3:
        menuValues[MENU_TIME]++;
        if (menuValues[MENU_TIME]==20) returnToTitle();
        break;
    }
}

void drawOptionsScene()
{
    drawMenuBackground();
    updateMenuParticles();
    drawMenuTitle("左右移動キーで変更", "Option");
    updateOptions();
    drawFPS(572,465);
    waitFrame();
}

void updateOptions()
{
    int mask=1; // Original has an otherwise unread initialized dword. Name/purpose not recovered.
    SetFontSize(30);
    DrawFormatString(140,90,menuValues[MENU_OPTION]==0 ? GetColor(255,255,255) : GetColor(128,128,128), " BGM Volume");
    DrawFormatString(335,90,menuValues[MENU_OPTION]==0 ? GetColor(255,255,128) : GetColor(128,128,64), "%d", editData.musicVolume);
    DrawFormatString(140,128,menuValues[MENU_OPTION]==1 ? GetColor(255,255,255) : GetColor(128,128,128), "  SE Volume");
    DrawFormatString(335,128,menuValues[MENU_OPTION]==1 ? GetColor(255,255,128) : GetColor(128,128,64), "%d", editData.effectVolume);
    DrawFormatString(140,166,menuValues[MENU_OPTION]==2 ? GetColor(255,255,255) : GetColor(128,128,128), "  Matchless");
    if (editData.matchless != 0)
        DrawFormatString(335,166,menuValues[MENU_OPTION]==2 ? GetColor(255,255,128) : GetColor(128,128,64), "ON");
    else
        DrawFormatString(335,166,menuValues[MENU_OPTION]==2 ? GetColor(255,255,128) : GetColor(128,128,64), "OFF");
    DrawFormatString(140,204,menuValues[MENU_OPTION]==3 ? GetColor(255,255,255) : GetColor(128,128,128), " Background");
    if (editData.showBackground != 0)
        DrawFormatString(335,204,menuValues[MENU_OPTION]==3 ? GetColor(255,255,128) : GetColor(128,128,64), "ON");
    else
        DrawFormatString(335,204,menuValues[MENU_OPTION]==3 ? GetColor(255,255,128) : GetColor(128,128,64), "OFF");
    drawCenterFormat(320.0,242.0,menuValues[MENU_OPTION]==4 ? GetColor(255,255,255) : GetColor(128,128,128), "Quit");
    SetFontSize(16);
    switch (menuValues[MENU_STATE]) {
    case 0:
        if (CheckStatePadOrKey(configpad.up)==1) {
            if (menuValues[MENU_OPTION]==0) menuValues[MENU_OPTION]=4;
            else menuValues[MENU_OPTION]--;
            soundRequests[2]=1;
        }
        if (CheckStatePadOrKey(configpad.down)==1) {
            if (menuValues[MENU_OPTION]==4) menuValues[MENU_OPTION]=0;
            else menuValues[MENU_OPTION]++;
            soundRequests[2]=1;
        }
        switch(menuValues[MENU_OPTION]) {
        case 0:
            if (CheckStatePadOrKey(configpad.left)==1 && editData.musicVolume>=5) {
                editData.musicVolume-=5; setMusicVolume(editData.musicVolume); soundRequests[2]=1;
            }
            if (CheckStatePadOrKey(configpad.right)==1 && editData.musicVolume<=95) {
                editData.musicVolume+=5; setMusicVolume(editData.musicVolume); soundRequests[2]=1;
            }
            break;
        case 1:
            if (CheckStatePadOrKey(configpad.left)==1 && editData.effectVolume>=5) {
                editData.effectVolume-=5; setEffectVolume(editData.effectVolume); soundRequests[2]=1;
            }
            if (CheckStatePadOrKey(configpad.right)==1 && editData.effectVolume<=95) {
                editData.effectVolume+=5; setEffectVolume(editData.effectVolume); soundRequests[2]=1;
            }
            break;
        case 2:
            if (CheckStatePadOrKey(configpad.left)==1 || CheckStatePadOrKey(configpad.right)==1) {
                editData.matchless=1-editData.matchless; soundRequests[2]=1;
            }
            break;
        case 3:
            if (CheckStatePadOrKey(configpad.left)==1 || CheckStatePadOrKey(configpad.right)==1) {
                editData.showBackground=1-editData.showBackground; soundRequests[2]=1;
            }
            break;
        }
        if (CheckStatePadOrKey(configpad.shot)==1) {
            if (menuValues[MENU_OPTION]==4) {
                saveData.musicVolume=editData.musicVolume;
                saveData.effectVolume=editData.effectVolume;
                saveData.matchless=editData.matchless;
                saveData.showBackground=editData.showBackground;
                saveSettingsAndScores();
                menuValues[MENU_STATE]=1;
                menuValues[MENU_TIME]=0;
                soundRequests[0]=1;
            }
        } else if (CheckStatePadOrKey(configpad.bomb)==1) {
            setMusicVolume(saveData.musicVolume);
            setEffectVolume(saveData.effectVolume);
            menuValues[MENU_STATE]=1;
            menuValues[MENU_TIME]=0;
            soundRequests[1]=1;
        }
        break;
    case 1:
        menuValues[MENU_TIME]++;
        if (menuValues[MENU_TIME]==20) returnToTitle();
        break;
    }
}

void openExtraStart()
{
    scene = 13;
    menuValues[MENU_STATE] = 0;
    menuValues[MENU_TIME] = 0;
    rankTitle[4].position = 260.0;
    rankTitle[4].scale = 0.8;
    rankTitle[4].alpha = 0.0;
    rankTitle[4].targetPosition = rankTitle[4].position;
    rankTitle[4].targetScale = 1.0;
    rankTitle[4].targetAlpha = 255.0;
}

void openOmniverseStart()
{
    scene = 17;
    menuValues[MENU_STATE] = 0;
    menuValues[MENU_TIME] = 0;
    rankTitle[5].position = 260.0;
    rankTitle[5].scale = 0.8;
    rankTitle[5].alpha = 0.0;
    rankTitle[5].targetPosition = rankTitle[5].position;
    rankTitle[5].targetScale = 1.0;
    rankTitle[5].targetAlpha = 255.0;
}

void openMusicRoom()
{
    scene = 14;
    menuValues[MENU_MUSIC] = 0;
    menuValues[MENU_MUSIC_TOP] = 0;
    menuValues[MENU_STATE] = 0;
    menuValues[MENU_TIME] = 0;
    for (int i = 0; i <= 16; i++) {
        musicListX[i] = 64.0;
    }
}

void openKeyConfig()
{
    scene = 15;
    menuValues[MENU_STATE] = 0;
    menuValues[MENU_TIME] = 0;
    editPad.left = configpad.left;
    editPad.right = configpad.right;
    editPad.up = configpad.up;
    editPad.down = configpad.down;
    editPad.shot = configpad.shot;
    editPad.bomb = configpad.bomb;
    editPad.slow = configpad.slow;
    editPad.pause = configpad.pause;
    editPad.skip = configpad.skip;
}

void openOptions()
{
    scene = 16;
    menuValues[MENU_STATE] = 0;
    menuValues[MENU_TIME] = 0;
    editData.musicVolume = saveData.musicVolume;
    editData.effectVolume = saveData.effectVolume;
    editData.matchless = saveData.matchless;
    editData.showBackground = saveData.showBackground;
    editData.optionValue = saveData.optionValue;
}

