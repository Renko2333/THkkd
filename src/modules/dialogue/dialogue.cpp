#include "dialogue.h"
#include "../../shared_state.h"
extern int scratchCounters[40];
#include "draw-declarations.h"
#include "../graphics-wrappers/graphics.h"
#include "DxLib.h"
#include <string.h>
#include <math.h>

void initializeDialogue(int event)
{
    dialogue.event=event;
    dialogue.lineStep=1;
    dialogue.frame=0;
    dialogue.waitFrames=0;
    dialogue.speaker=0;
    dialogue.playerIds[0]=-1;
    dialogue.playerExpressions[0]=0;
    dialogue.playerPosition[0].x=0.0;
    dialogue.playerPosition[0].y=348.0;
    dialogue.playerOffset=999.0;
    dialogue.playerIds[1]=-1;
    dialogue.playerIds[2]=-1;
    dialogue.enemyIds[0]=-1;
    dialogue.enemyExpressions[0]=0;
    dialogue.enemyPosition[0].x=384.0;
    dialogue.enemyPosition[0].y=408.0;
    dialogue.enemyOffset=999.0;
    dialogue.enemyIds[1]=-1;
    dialogue.enemyIds[2]=-1;
    dialogue.scale=1.0;
    dialogueTitleTimer=0;
    dialogueTitleAlpha=0;
}

void drawSpecialSceneVisuals()
{
    unsigned int color;
    int enemyIndex;
    if(dialogue.lineStep==0)return;
    color=GetColor(0,0,0);
    if(dialogue.speaker==1)
    {
        if(dialogue.playerIds[0]==3)
        {
            switch(dialogue.speakingCharacter)
            {
            case 0: color=GetColor(170,0,0);break;
            case 1: color=GetColor(0,0,170);break;
            case 2: color=GetColor(0,170,0);break;
            }
        }
        else
        {
            switch(playerCharacter)
            {
            case 0: color=GetColor(170,0,0);break;
            case 1: color=GetColor(0,0,170);break;
            case 2: color=GetColor(0,170,0);break;
            }
        }
        if(dialogue.enemyIds[0]!=-1)
        {
            SetDrawBright(128,128,128);
            if(dialogue.enemyIds[0]==4)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x-70.0,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==5)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x-100.0,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==6)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y-50.0,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==7)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y-100.0,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==8)
            {
                if(dialogue.enemyIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[2].x,dialogue.enemyPosition[2].y-280.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[2]],TRUE,FALSE);
                    if(dialogue.enemyPosition[2].x<344.0){dialogue.enemyPosition[2].x+=5.0;dialogue.enemyPosition[2].y+=4.0;}
                }
                if(dialogue.enemyIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[1].x,dialogue.enemyPosition[1].y-90.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[1]],TRUE,FALSE);
                    if(dialogue.enemyPosition[1].x<344.0){dialogue.enemyPosition[1].x+=5.0;dialogue.enemyPosition[1].y+=4.0;}
                }
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y+dialogue.enemyOffset,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[0]],TRUE,FALSE);
            }
            else
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            SetDrawBright(254,254,254);
            if(dialogue.enemyPosition[0].x<344.0){dialogue.enemyPosition[0].x+=5.0;dialogue.enemyPosition[0].y+=4.0;}
        }
        if(dialogue.playerIds[0]!=-1)
        {
            if(dialogue.playerIds[0]==3)
            {
                if(dialogue.playerIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[2].x,dialogue.playerPosition[2].y-200.0,characterScale(dialogue.playerIds[2],1.0),0.0,portraitGraphs[dialogue.playerIds[2]][dialogue.playerExpressions[2]],TRUE,FALSE);
                    if(dialogue.playerPosition[2].x<80.0){dialogue.playerPosition[2].x+=5.0;dialogue.playerPosition[2].y-=4.0;}
                }
                if(dialogue.playerIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[1].x,dialogue.playerPosition[1].y-80.0,characterScale(dialogue.playerIds[1],1.0),0.0,portraitGraphs[dialogue.playerIds[1]][dialogue.playerExpressions[1]],TRUE,FALSE);
                    if(dialogue.playerPosition[1].x<80.0){dialogue.playerPosition[1].x+=5.0;dialogue.playerPosition[1].y-=4.0;}
                }
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y+dialogue.playerOffset,characterScale(playerCharacter,1.0),0.0,portraitGraphs[playerCharacter][dialogue.playerExpressions[0]],TRUE,FALSE);
            }
            else
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y,characterScale(playerCharacter,1.0),0.0,portraitGraphs[dialogue.playerIds[0]][dialogue.playerExpressions[0]],TRUE,FALSE);
            if(dialogue.playerPosition[0].x<80.0){dialogue.playerPosition[0].x+=5.0;dialogue.playerPosition[0].y-=4.0;}
        }
    }
    else if(dialogue.speaker==2)
    {
        color=GetColor(128,128,0);
        if(dialogue.playerIds[0]!=-1)
        {
            SetDrawBright(128,128,128);
            if(dialogue.playerIds[0]==3)
            {
                if(dialogue.playerIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[2].x,dialogue.playerPosition[2].y-200.0,characterScale(dialogue.playerIds[2],1.0),0.0,portraitGraphs[dialogue.playerIds[2]][dialogue.playerExpressions[2]],TRUE,FALSE);
                    if(dialogue.playerPosition[2].x>40.0){dialogue.playerPosition[2].x-=5.0;dialogue.playerPosition[2].y+=4.0;}
                }
                if(dialogue.playerIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[1].x,dialogue.playerPosition[1].y-80.0,characterScale(dialogue.playerIds[1],1.0),0.0,portraitGraphs[dialogue.playerIds[1]][dialogue.playerExpressions[1]],TRUE,FALSE);
                    if(dialogue.playerPosition[1].x>40.0){dialogue.playerPosition[1].x-=5.0;dialogue.playerPosition[1].y+=4.0;}
                }
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y+dialogue.playerOffset,characterScale(playerCharacter,1.0),0.0,portraitGraphs[playerCharacter][dialogue.playerExpressions[0]],TRUE,FALSE);
            }
            else
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y,characterScale(playerCharacter,1.0),0.0,portraitGraphs[dialogue.playerIds[0]][dialogue.playerExpressions[0]],TRUE,FALSE);
            SetDrawBright(254,254,254);
            if(dialogue.playerPosition[0].x>40.0){dialogue.playerPosition[0].x-=5.0;dialogue.playerPosition[0].y+=4.0;}
        }
        if(dialogue.enemyIds[0]!=-1)
        {
            if(dialogue.enemyIds[0]==4)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x-70.0,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==5)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x-100.0,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==6)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y-50.0,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==7)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y-100.0,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==8)
            {
                if(dialogue.enemyIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[2].x,dialogue.enemyPosition[2].y-280.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[2]],TRUE,FALSE);
                    if(dialogue.enemyPosition[2].x>304.0){dialogue.enemyPosition[2].x-=5.0;dialogue.enemyPosition[2].y-=4.0;}
                }
                if(dialogue.enemyIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[1].x,dialogue.enemyPosition[1].y-90.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[1]],TRUE,FALSE);
                    if(dialogue.enemyPosition[1].x>304.0){dialogue.enemyPosition[1].x-=5.0;dialogue.enemyPosition[1].y-=4.0;}
                }
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y+dialogue.enemyOffset,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[0]],TRUE,FALSE);
            }
            else
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            if(dialogue.enemyPosition[0].x>304.0){dialogue.enemyPosition[0].x-=5.0;dialogue.enemyPosition[0].y-=4.0;}
        }
    }
    else if(dialogue.speaker==3)
    {
        if(dialogue.playerIds[0]!=-1)
        {
            SetDrawBright(128,128,128);
            if(dialogue.playerIds[0]==3)
            {
                if(dialogue.playerIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[2].x,dialogue.playerPosition[2].y-200.0,characterScale(dialogue.playerIds[2],1.0),0.0,portraitGraphs[dialogue.playerIds[2]][dialogue.playerExpressions[2]],TRUE,FALSE);
                    dialogue.playerPosition[2].x-=15.0;dialogue.playerPosition[2].y+=12.0;
                }
                if(dialogue.playerIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[1].x,dialogue.playerPosition[1].y-80.0,characterScale(dialogue.playerIds[1],1.0),0.0,portraitGraphs[dialogue.playerIds[1]][dialogue.playerExpressions[1]],TRUE,FALSE);
                    dialogue.playerPosition[1].x-=15.0;dialogue.playerPosition[1].y+=12.0;
                }
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y+dialogue.playerOffset,characterScale(playerCharacter,1.0),0.0,portraitGraphs[playerCharacter][dialogue.playerExpressions[0]],TRUE,FALSE);
            }
            else
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y,characterScale(playerCharacter,1.0),0.0,portraitGraphs[dialogue.playerIds[0]][dialogue.playerExpressions[0]],TRUE,FALSE);
            SetDrawBright(254,254,254);
            dialogue.playerPosition[0].x-=15.0;dialogue.playerPosition[0].y+=12.0;
        }
        if(dialogue.enemyIds[0]!=-1)
        {
            SetDrawBright(128,128,128);
            if(dialogue.enemyIds[0]==4)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x-70.0,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==5)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x-100.0,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==6)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y-50.0,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==7)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y-100.0,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else if(dialogue.enemyIds[0]==8)
            {
                if(dialogue.enemyIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[2].x,dialogue.enemyPosition[2].y-280.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[2]],TRUE,FALSE);
                    dialogue.enemyPosition[2].x+=15.0;dialogue.enemyPosition[2].y+=12.0;
                }
                if(dialogue.enemyIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[1].x,dialogue.enemyPosition[1].y-90.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[1]],TRUE,FALSE);
                    dialogue.enemyPosition[1].x+=15.0;dialogue.enemyPosition[1].y+=12.0;
                }
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y+dialogue.enemyOffset,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[0]],TRUE,FALSE);
            }
            else
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            SetDrawBright(254,254,254);
            dialogue.enemyPosition[0].x+=15.0;dialogue.enemyPosition[0].y+=12.0;
        }
        if((dialogue.playerIds[0]!=-1 && dialogue.playerPosition[0].x<-200.0) || (dialogue.enemyIds[0]!=-1 && dialogue.enemyPosition[0].x>584.0))
        {
            dialogue.lineStep=0;
            sceneProgress++;
            sceneFrame=0;
        }
        return;
    }
    else if(dialogue.speaker==4)
    {
        if(dialogue.playerIds[0]!=-1)
        {
            SetDrawBright(128,128,128);
            if(dialogue.playerIds[0]==3)
            {
                if(dialogue.playerIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[2].x,dialogue.playerPosition[2].y-200.0,characterScale(dialogue.playerIds[2],1.0),0.0,portraitGraphs[dialogue.playerIds[2]][dialogue.playerExpressions[2]],TRUE,FALSE);
                    if(dialogue.playerPosition[2].x>-70.0){dialogue.playerPosition[2].x-=5.0;dialogue.playerPosition[2].y+=4.0;}
                }
                if(dialogue.playerIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.playerPosition[1].x,dialogue.playerPosition[1].y-80.0,characterScale(dialogue.playerIds[1],1.0),0.0,portraitGraphs[dialogue.playerIds[1]][dialogue.playerExpressions[1]],TRUE,FALSE);
                    if(dialogue.playerPosition[1].x>-70.0){dialogue.playerPosition[1].x-=5.0;dialogue.playerPosition[1].y+=4.0;}
                }
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y+dialogue.playerOffset,characterScale(playerCharacter,1.0),0.0,portraitGraphs[playerCharacter][dialogue.playerExpressions[0]],TRUE,FALSE);
            }
            else
                drawFieldRotaGraph(dialogue.playerPosition[0].x,dialogue.playerPosition[0].y+dialogue.playerOffset,characterScale(playerCharacter,1.0),0.0,portraitGraphs[dialogue.playerIds[0]][dialogue.playerExpressions[0]],TRUE,FALSE);
            SetDrawBright(254,254,254);
            if(dialogue.playerPosition[0].x>-70.0){dialogue.playerPosition[0].x-=5.0;dialogue.playerPosition[0].y+=4.0;}
        }
        if(dialogue.enemyIds[0]!=-1)
        {
            SetDrawBright(128,128,128);
            if(dialogue.enemyIds[0]==7)
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y-100.0,1.0,0.0,bossPortraitGraphs[dialogue.enemyIds[0]][dialogue.enemyExpressions[0]],TRUE,FALSE);
            else
            {
                if(dialogue.enemyIds[2]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[2].x,dialogue.enemyPosition[2].y-280.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[2]],TRUE,FALSE);
                    if(dialogue.enemyPosition[2].x<454.0){dialogue.enemyPosition[2].x+=5.0;dialogue.enemyPosition[2].y+=4.0;}
                }
                if(dialogue.enemyIds[1]!=-1)
                {
                    drawFieldRotaGraph(dialogue.enemyPosition[1].x,dialogue.enemyPosition[1].y-90.0,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[1]],TRUE,FALSE);
                    if(dialogue.enemyPosition[1].x<454.0){dialogue.enemyPosition[1].x+=5.0;dialogue.enemyPosition[1].y+=4.0;}
                }
                drawFieldRotaGraph(dialogue.enemyPosition[0].x,dialogue.enemyPosition[0].y+dialogue.enemyOffset,dialogue.scale,0.0,bossPortraitGraphs[7][dialogue.enemyExpressions[0]],TRUE,FALSE);
            }
            SetDrawBright(254,254,254);
            if(dialogue.enemyPosition[0].x<454.0){dialogue.enemyPosition[0].x+=5.0;dialogue.enemyPosition[0].y+=4.0;}
        }
    }
    if(dialogueTitleTimer!=0)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,dialogueTitleAlpha);
        drawFieldRotaGraph(320.0,352.0,1.0,0.0,stageNameGraphs[sceneMode],TRUE,FALSE);
        if(dialogueTitleTimer>=240)
        {
            if(dialogueTitleAlpha<255) dialogueTitleAlpha+=15;
        }
        else if(dialogueTitleTimer<=60) dialogueTitleAlpha-=5;
        dialogueTitleTimer--;
    }
    SetDrawBlendMode(DX_BLENDMODE_ALPHA,128);
    drawFieldRotaGraph(192.0,376.0,1.0,0.0,overlayGraphs[5],TRUE,FALSE);
    SetDrawBlendMode(DX_BLENDMODE_ADD,255);
    drawFieldRotaGraph(192.0,376.0,1.0,0.0,overlayGraphs[5],TRUE,FALSE);
    drawFieldRotaGraph(192.0,376.0,1.0,0.0,overlayGraphs[5],TRUE,FALSE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    if(suppressMusicBanner==0 && dialogue.waitFrames!=0)
    {
        dialogue.waitFrames--;
        if(dialogue.waitFrames==0) dialogue.lineStep++;
        else
        {
            if(dialogue.playerOffset!=999.0 && dialogue.playerOffset<100.0)dialogue.playerOffset+=5.0;
            if(dialogue.enemyOffset!=999.0 && dialogue.enemyOffset<100.0){dialogue.enemyOffset+=5.0;dialogue.scale-=0.005;}
            return;
        }
    }
    char line1[44]="";
    char line2[44]="";

    switch(dialogue.event)
    {
    case 0:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"あー、蒸し暑いわね");
                strcpy(line2,"この川は泳げるほど深いのかな");
                break;
            case 2:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=85;
                    enemyIndex=allocateSpecialEnemy(0);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=172.0;
                    enemies[enemyIndex].y=-40.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                }
                break;
            case 3:
                dialogue.enemyIds[0]=0;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"ちょっと");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"遊んでいかない？");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"水遊びできるのね？");
                strcpy(line2,"あんたも一緒に涼みなさい");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"水じゃなくてさ");
                strcpy(line2,"勝負しようよ");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そういえばさっき会ったのはあんたじゃない");
                strcpy(line2,"えっと、緑の猫…じゃなくて狸？");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"でもアイツのところの狐は赤くなかったわね");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"何を言ってるのか分からないけど、遊んでくれ");
                strcpy(line2,"るんだよね？");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"緑は未熟って感じよね");
                strcpy(line2,"黄葉して狐色になりなさいよ");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"もみじになれって？");
                strcpy(line2,"私は鹿じゃないのに");
                break;
            case 12:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"もみじは白い犬じゃなかった？");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"何色でもいいから、そろそろいくよ！");
                if(dialogue.frame==0)playMusic(2,1);
                break;
            case 14:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"こんな川あったっけな");
                strcpy(line2,"変な奴が潜んでそうだ");
                break;
            case 2:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=85;
                    enemyIndex=allocateSpecialEnemy(0);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=172.0;
                    enemies[enemyIndex].y=-40.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                }
                break;
            case 3:
                dialogue.enemyIds[0]=0;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そこの人間");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"勝負しなさい");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"お、やはり変な奴が現れたな");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"初対面なのに失礼ね");
                strcpy(line2,"絶対倒してやる");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"変な奴じゃなくて馬鹿狸だったか");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"馬鹿狸じゃなくて化け狸よ");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"そうだ、あの海について教えてくれないか？");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"私に勝てば教えてあげる");
                strcpy(line2,"嘘ではないよ");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そうか、ならいいぜ");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"ずいぶん余裕ね");
                strcpy(line2,"少しは覚悟した方がいいんじゃない？");
                if(dialogue.frame==0)playMusic(2,1);
                break;
            case 13:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"神奈子様は海の中へ行けと仰っていましたが…");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"一体何があるというのでしょう");
                break;
            case 3:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=85;
                    enemyIndex=allocateSpecialEnemy(0);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=172.0;
                    enemies[enemyIndex].y=-40.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                }
                break;
            case 4:
                dialogue.enemyIds[0]=0;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"ちょっと");
                break;
            case 5:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"遊ぼうよ");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"まさかこんなムジナが雨を降らすとは思えませ");
                strcpy(line2,"んし");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"ムジナじゃなくて狸よ");
                strcpy(line2,"それに雨を降らすことだって簡単に");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"へーそうですか");
                strcpy(line2,"もっとましな嘘をつきなさい");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"狸なのは本当だって");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"雨を降らすのは嘘だと");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"いいや降らせてみせる");
                strcpy(line2,"あの山頂に火を灯して…");
                break;
            case 12:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"こら、やめなさい");
                strcpy(line2,"やはり妖怪は危険ですね");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"雨のしょぼしょぼ降る昼に…");
                if(dialogue.frame==0)playMusic(2,1);
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"雨のしょぼしょぼ降る昼に…");
                strcpy(line2,"狸が化かすき気をつけよ！");
                break;
            case 15:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 1:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"やっぱり緑は未熟ね");
                strcpy(line2,"人間も狸も");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"勝つ覚悟をしておいて良かったぜ");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"風が出てきましたね");
                strcpy(line2,"私たちの勝利です");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 2:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"これが海なのね");
                strcpy(line2,"気持ち良さそうだわ");
                break;
            case 2:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    enemyIndex=allocateSpecialEnemy(1);
                    enemies[enemyIndex].update=36;
                    enemies[enemyIndex].x=172.0;
                    enemies[enemyIndex].y=-40.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                    enemies[enemyIndex].counter[0]=0;
                }
                break;
            case 3:
                dialogue.enemyIds[0]=1;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あら、赤い魚は久々ねえ");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"さっきの弾幕にエビでも混ざってたのかなあ");
                strcpy(line2,"めでたいめでたい");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"一応まだ人間のつもりなんだけど");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"人間ってあまり食べたことないんだよねえ");
                strcpy(line2,"あなた、おいしいの？");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"私はまずまずってとこかなー");
                strcpy(line2,"魔法を使う人間は美味しいらしいわね");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"緑色の髪をした人間もかなり美味と聞いたわ");
                strcpy(line2,"この近くにいるんじゃない？");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"何だかうずうずしてきちゃった");
                strcpy(line2,"あなたを食べてみて良い？");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"じゃあ私は失礼するわ");
                strcpy(line2,"さようなら");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"逃げるってことはやっぱり美味しいのね？");
                break;
            case 12:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"別に逃げてないわよ");
                strcpy(line2,"私は海の中に行かなきゃいけないの");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"それなら私が手伝ってあげる！");
                if(dialogue.frame==0)playMusic(4,1);
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"深海、渦売り場へ参りまーす");
                break;
            case 15:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"穏やかな海…");
                strcpy(line2,"嵐の前の静けさか");
                break;
            case 2:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    enemyIndex=allocateSpecialEnemy(1);
                    enemies[enemyIndex].update=36;
                    enemies[enemyIndex].x=172.0;
                    enemies[enemyIndex].y=-40.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                    enemies[enemyIndex].counter[0]=0;
                }
                break;
            case 3:
                dialogue.enemyIds[0]=1;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなた、碧い海に青い服って見難いねえ");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"まあ、私も青い服着てるんだけどね");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"ああ、普段は黒い服なんだけどな");
                strcpy(line2,"なんか青い方がそれっぽいじゃん？");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"って、そんなことはどうでもいいんだ");
                strcpy(line2,"この海の秘密とか知らないか？");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そうねえ…");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"実は私、９人姉妹なのよ");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"お前のことなんか知りたくないんだ");
                strcpy(line2,"なんというか、すごいことが出来る妖怪とかさ");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"私で良ければ見せてあげるけど");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"お前は何も出来なさそうだから遠慮しとくぜ");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"そうまで言われたらやるしかないわね");
                if(dialogue.frame==0)playMusic(4,1);
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"一旦巻き込まれれば最後");
                strcpy(line2,"海の無限階段へようこそ！");
                break;
            case 14:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"いよいよ海です");
                strcpy(line2,"どんな妖怪が潜んでいるのでしょう");
                break;
            case 2:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    enemyIndex=allocateSpecialEnemy(1);
                    enemies[enemyIndex].update=36;
                    enemies[enemyIndex].x=172.0;
                    enemies[enemyIndex].y=-40.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                    enemies[enemyIndex].counter[0]=0;
                }
                break;
            case 3:
                dialogue.enemyIds[0]=1;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"こんな妖怪だよー");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"うーん、普通…");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"目立った装身具も無いし");
                strcpy(line2,"髪型は馬鹿っぽいし");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"風采が上がらなくて褒めるところが無い感じね");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"あはは…そう？");
                strcpy(line2,"結構気に入ってたんだけどなあ…");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"もっと身だしなみに気を付けて");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"う、うん");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"では失礼します");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"ちょっと、これだけ酷いこと言っておいて");
                strcpy(line2,"逃げようっていうの？");
                if(dialogue.frame==0)playMusic(4,1);
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"この渦巻いた怒り");
                strcpy(line2,"弾幕にして見せてやるわ！");
                break;
            case 13:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 3:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"渦に巻き込まれた方が楽だったかな");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"海に凄い奴っていないもんなのかな");
                strcpy(line2,"ちょっと残念だぜ");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"さて、もっと沖へ出てみましょう");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 4:
        switch(dialogue.lineStep)
        {
        case 1:
            dialogue.enemyIds[0]=2;
            dialogue.speaker=2;
            dialogue.enemyExpressions[0]=0;
            strcpy(line1,"ん…");
            break;
        case 2:
            dialogue.speaker=2;
            dialogue.enemyExpressions[0]=0;
            strcpy(line1,"うみのもくず？");
            break;
        case 3:
            dialogue.speaker=3;
            break;
        }
        break;
    case 5:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そろそろ海に潜らなきゃ…って、誰よあんた");
                break;
            case 2:
                dialogue.enemyIds[0]=3;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そこのお前、早く引き返せ");
                if(dialogue.frame==0)playMusic(6,1);
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"間もなく空は黒く、海は白くなるだろう");
                strcpy(line2,"赤い服を着て目立とうとしたところで無駄だ");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"海の中なら関係ないわよね");
                strcpy(line2,"さようならっと");
                break;
            case 5:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"馬鹿者");
                strcpy(line2,"それほど重要な仕事なのか");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"行かなきゃアイツに叱られんのよ");
                strcpy(line2,"それに、ちょっと泳いでみたいかなーって");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"増えすぎた個体数を減らすために自ら命を絶つ");
                strcpy(line2,"これは利口なのか愚かなのか");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"ちょっと、自殺なんてしないわよ");
                strcpy(line2,"別に人間も妖怪も増えてないし");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"陸にいるお前には分からなくて当然か");
                strcpy(line2,"幻想郷は今、ベビーブームを迎えた");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"海は危険な妖怪その他で飽和状態");
                strcpy(line2,"人間が行くべき場所ではない");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"人間の子供は大人しく地上を這い廻っていろ！");
                break;
            case 12:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"うひょー");
                strcpy(line2,"海で泳ぐなんて初めてだぜ");
                break;
            case 2:
                dialogue.enemyIds[0]=3;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"やめろ");
                if(dialogue.frame==0)playMusic(6,1);
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"んお？");
                strcpy(line2,"何だ？");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"もうすぐ大雨、大波がお前を襲う");
                strcpy(line2,"今のうちに撤退しろ");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"随分偉そうな奴だな");
                strcpy(line2,"空は晴れてるから大丈夫だろ");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"私の予知によってどれほどの命が救われたか…");
                strcpy(line2,"数えたことは無いが");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"私はこれから海に潜るんだ");
                strcpy(line2,"だから雨も波も関係ないぜ");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"はい、予知はずれだな");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"…");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"…");
                strcpy(line2,"では、代わりに私がお前を襲う！");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"あまり波を甘く見るなよ！");
                break;
            case 12:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そういえば水着で来れば良かったですね");
                break;
            case 2:
                dialogue.enemyIds[0]=3;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"海を泳いではいけない");
                if(dialogue.frame==0)playMusic(6,1);
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"お前は激しい風雨に見舞われるだろう");
                strcpy(line2,"更には大津波も");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"今は晴れているじゃないですか");
                strcpy(line2,"晴れた日には、よだは来ないんですよ");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"それに私は山の神です");
                strcpy(line2,"雨にも風にも負けません");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"…好きにすれば良い");
                strcpy(line2,"大量の妖怪に襲われても構わないのならな");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"クラゲの妖怪ですか");
                strcpy(line2,"それは痛そうですね");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"海底では今、続々と妖怪が発生している");
                strcpy(line2,"原因は不明だ");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"妖怪退治なら任せて下さい");
                strcpy(line2,"ついでにあなたも倒してあげます");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"山の人間よ");
                strcpy(line2,"あまり海をなめない方が良い！");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"あなたこそ、山の神をなめないでください！");
                break;
            case 12:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 6:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"あれ、晴れてきたわね");
                strcpy(line2,"さっきのが犯人？まさかね");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"おお、確かに波は甘くないな");
                strcpy(line2,"さっきの弾幕もしょっぱかったぜ");
                break;
            case 2:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"海をなめると塩辛いです");
                strcpy(line2,"イカの妖怪でも大量発生したのでしょうか");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"…");
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"…");
                strcpy(line2,"ちょっと怖いです");
                break;
            case 4:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 7:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"えっと、ここはどこ？");
                break;
            case 2:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(4);
                    enemies[enemyIndex].update=73;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=488.0;
                    enemies[enemyIndex].value[0]=0.0;
                    enemies[enemyIndex].value[1]=100.0;
                    enemies[enemyIndex].value[2]=160.0;
                    enemies[enemyIndex].value[3]=40.0;
                    bossState.specialDisplayValue=0;
                }
                break;
            case 3:
                dialogue.enemyIds[0]=4;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"ここはそこ");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"ああ、そこなのね");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"雨を大量に降らせたのはあんた？");
                strcpy(line2,"やめてほしいんだけど");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"雨？この海のことですか？");
                strcpy(line2,"それなら御母堂様達が創られましたわ");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"誰よそいつ");
                strcpy(line2,"どこにいるのよ");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"ずっと、そこにいますよ");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"ああ、そこにいるのね");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"この大水どうにかしてって伝えといてよ");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"どうにか、と言いますと？");
                strcpy(line2,"もっと拡大してほしいのですか？");
                break;
            case 12:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"この海を無くせって言ってんのよ！");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"何故でしょう。こんなにも素晴らしい深世海を");
                strcpy(line2,"創ってくださったのに");
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"あんなにも大量の輝かしい命が生まれたのに");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"水だけじゃなく妖怪も溢れさせる気なの？");
                break;
            case 16:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"あんた達、何が目的なのよ");
                strcpy(line2,"まさか侵略？");
                break;
            case 17:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"御母堂様は海のように心の広い方です");
                strcpy(line2,"他人に危害を加えることなど決してありません");
                break;
            case 18:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"この大水でどれだけの人が迷惑してるか分かっ");
                strcpy(line2,"てんの？");
                break;
            case 19:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"海が何故人を困らせるのでしょう");
                strcpy(line2,"理解できません");
                break;
            case 20:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"もういいわ！");
                strcpy(line2,"私が直接会って始末してくるから！");
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたは御母堂様にはお会いできません");
                if(dialogue.frame==0)playMusic(8,1);
                break;
            case 22:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"この夢のような深海を永遠に彷徨いなさい");
                break;
            case 23:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"ついに海底にたどり着いたわけだが");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"暗くて何があるのか分からないぜ");
                break;
            case 3:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(4);
                    enemies[enemyIndex].update=73;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=488.0;
                    enemies[enemyIndex].value[0]=0.0;
                    enemies[enemyIndex].value[1]=100.0;
                    enemies[enemyIndex].value[2]=160.0;
                    enemies[enemyIndex].value[3]=40.0;
                    bossState.specialDisplayValue=0;
                }
                break;
            case 4:
                dialogue.enemyIds[0]=4;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"何も見えないのなら何も無い");
                break;
            case 5:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"何も無いのに何か在ると思ってしまう");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"真実が現実なら幻想もまた現実");
                strcpy(line2,"真実を突き詰めると幻想が見えてくる");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"何だ何だ？");
                strcpy(line2,"独り言か？私が見えていないのか？");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"あなたには私が見えるのですか？");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"ああ、立派なカタツムリが見えるぜ");
                strcpy(line2,"耳が良さそうだな");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"他人には聞こえない音が聞こえるわ");
                strcpy(line2,"幻聴力なら世海一ね");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"海底に面白い奴っていないのか？");
                strcpy(line2,"いなきゃ困るんだが");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あら、私が面白そうに見えません？");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"どっちかと言うと面黒いって感じかな");
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"どうせなら紫色が良かったわ");
                strcpy(line2,"上品で幻想的な色じゃない？");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"紫とか縁起の悪い色は嫌いだぜ");
                break;
            case 16:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"誰もいないようだし、もっと奥に行ってみるか");
                break;
            case 17:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"この先は…");
                strcpy(line2,"進んではいけません");
                break;
            case 18:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"御母堂様、御令嬢様に御迷惑が掛かります");
                break;
            case 19:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"おおお？随分と偉そうな奴らだな");
                strcpy(line2,"ますます行きたくなったぜ");
                break;
            case 20:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"御令嬢様が能力を使うまでもない");
                strcpy(line2,"私があなたを追い返す");
                if(dialogue.frame==0)playMusic(8,1);
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"幻の弾幕、あなたは見ることが出来る？");
                break;
            case 22:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"深海です。暗いです。怖いです。");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"でも神様はこんなことに動じてはいけません");
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"もっと堂々と！");
                strcpy(line2,"もっと強気に！");
                break;
            case 4:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(4);
                    enemies[enemyIndex].update=73;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=488.0;
                    enemies[enemyIndex].value[0]=0.0;
                    enemies[enemyIndex].value[1]=100.0;
                    enemies[enemyIndex].value[2]=160.0;
                    enemies[enemyIndex].value[3]=40.0;
                    bossState.specialDisplayValue=0;
                }
                break;
            case 5:
                dialogue.enemyIds[0]=4;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"こんな処に人間か");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"出ましたね！");
                strcpy(line2,"そこの妖怪、勝負です！");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"これまた好戦的な人間ね");
                strcpy(line2,"それとも妖怪？");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"私は神の東風谷早苗！");
                strcpy(line2,"大雨の犯人を倒しに来たわ！");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"大雨…");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"神奈子様は深海に犯人がいると仰った");
                strcpy(line2,"つまり、あなたが犯人ね！");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"…そうです");
                strcpy(line2,"私が大雨を降らせた張本人です");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたは私を倒してどうしたいの？");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"今すぐに雨を降らすのを止めて、海を無くしな");
                strcpy(line2,"さい！");
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"それは出来ません");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"なぜですか？神である私に逆らうとどうなるか");
                strcpy(line2,"分かっているのですか？");
                break;
            case 16:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"どうなるの？");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"そりゃもう、末代まで祟られますよ");
                break;
            case 18:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"あら怖い");
                strcpy(line2,"でもね、私の幻の方が恐ろしいわ");
                if(dialogue.frame==0)playMusic(8,1);
                break;
            case 19:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"神の力で、勝つのよ！早苗！");
                break;
            case 20:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"海面を挟んで自分が二人");
                strcpy(line2,"本物はどちらか、あなたに分かる？");
                break;
            case 21:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 8:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"魔理沙に早苗？それに私？");
                strcpy(line2,"夢でも見ていたのかしら");
                break;
            case 2:
                dialogue.enemyIds[0]=4;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"私の創りだした幻の弾幕をあなたの夢の中に放");
                strcpy(line2,"り込んだのよ");
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"ややこしいことするのね");
                strcpy(line2,"そんなだから弱いのよ");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたは強い");
                strcpy(line2,"御令嬢様の遊び相手になれるかもしれない");
                break;
            case 5:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"海恵堂へ案内しましょう");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"遊びに行くわけじゃないんだけど");
                break;
            case 7:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"霊夢と早苗が襲ってきたな");
                break;
            case 2:
                dialogue.enemyIds[0]=4;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたのアストラル体を通して幻を見せたのよ");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたは強い");
                strcpy(line2,"御令嬢様のお相手には十分でしょう");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"海恵堂へ案内します");
                strcpy(line2,"さあ、こちらへ");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"どんな奴なのか楽しみだぜ");
                break;
            case 6:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"第二、第三の私が目の前に！");
                strcpy(line2,"ついに分霊を習得しました！");
                break;
            case 2:
                dialogue.enemyIds[0]=4;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"幻想を鏡に映せば現実が見えました");
                strcpy(line2,"少しぼやけていましたが");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"しかしあなたはお強い…");
                strcpy(line2,"本当に神様でいらしたのですね");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そうです私は神様です");
                strcpy(line2,"さあ、雨と海を無くしなさい！");
                break;
            case 5:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"…実は、海を創ったのは私ではないのです");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"え？");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"御母堂様をご紹介致します。神様であるあなた");
                strcpy(line2,"なら直接話をされた方がよろしいでしょう");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"まだ犯人がいるのですね");
                strcpy(line2,"望むところです！");
                break;
            case 9:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 9:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あら、あなたはだーれ？");
                break;
            case 2:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"あんた達を倒しに来た巫女よ");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そう。帰ってくれる？");
                break;
            case 4:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あら、あなたはだーれ？");
                break;
            case 2:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"ただの魔法使い、霧雨魔理沙だぜ！");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そう。帰ってくれる？");
                break;
            case 4:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あら、あなたはだーれ？");
                break;
            case 2:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"私は山の神！東風谷早苗よ！");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そう。帰ってくれる？");
                break;
            case 4:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 10:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"住居侵入罪");
                break;
            case 2:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"あ、ここって家だったの");
                strcpy(line2,"あんたは誰？");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"海恵堂で働くメイドよ");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"メイド？どこかで聞いたわね");
                break;
            case 5:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"お母様に仕えているから「マーメイド」なんて");
                strcpy(line2,"呼ばれるわ");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"母のメイドでマーメイド？");
                strcpy(line2,"じゃあ、悪魔のメイドは？");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"「魔ーメイド」？");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"あんた、時間を止めたり遅くしたりって出来る");
                strcpy(line2,"の？");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"今あなたが渡ってきた廊下は、泳ぐ者の時間を");
                strcpy(line2,"進めるわ");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"お母様が創り出した妖精は、この廊下を通って");
                strcpy(line2,"一人前になっていくの");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"体は大人で頭は子供のバカ妖精ってこと？");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"いいや、この廊下を進むだけでこの世の厳しさ");
                strcpy(line2,"を学べるのよ");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"老化とローカ、つまり時間と世間を知る廊下と");
                strcpy(line2,"いうわけね");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"へえ、そんな賢い妖精さんなのね");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"でも妖精なんか、酸素と水を貰う為に倒しちゃ");
                strcpy(line2,"ったわ。海じゃ呼吸できないのよ");
                break;
            case 16:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"今度は殺人罪？");
                strcpy(line2,"深海も物騒になっちゃって…");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"物騒なのはあんたでしょ？");
                strcpy(line2,"この海を造ったのはこの家のボスって聞いたわ");
                break;
            case 18:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"「お母様」だっけ？");
                strcpy(line2,"そいつはどこにいるのよ");
                break;
            case 19:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あれ、ずっとそこにいるじゃない");
                break;
            case 20:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"だから、そこってどこなのか教えなさいよ！");
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"命を粗末にし、海を愛せない、そんな人間には");
                strcpy(line2,"海より冥土がお似合いね");
                if(dialogue.frame==0)playMusic(10,1);
                break;
            case 22:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"呪いの歌声で地に沈むか、儚い泡となり天に召");
                strcpy(line2,"すか、どっちが良い？");
                break;
            case 23:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"他人の家で暴れないでよ");
                break;
            case 2:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"妖精が水と空気を落とすから面白いんだ");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなた、魔法使いなのに水中呼吸できないのね");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"空は飛べるんだがな");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"で、お前は誰だ？");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"海恵堂で働く海のメイド");
                strcpy(line2,"略して「マーメイド」よ");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"さっきの奴が御令嬢様って呼んでた奴か？");
                strcpy(line2,"なんかイメージと違うな");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"悪かったわね");
                strcpy(line2,"これでもメイドのトップなんだけど");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"あの紫カタツムリもメイドの一員か？");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"香澄のこと？");
                strcpy(line2,"香澄はメイドじゃないわ。無職？");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"無色か。確かに透けてたな");
                break;
            case 12:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"ほいで、この海を造ったのもお前か？");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"それはお母様と姫様よ");
                strcpy(line2,"まあ、協力はしたけどね");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"海の造り方を教えてくれないか？");
                strcpy(line2,"塩ならあるぜ");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"企業秘密");
                break;
            case 16:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"なんで海を創りたいのよ");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"なんかほら、海で泳ぐと楽しいじゃん？");
                break;
            case 18:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"それだけの理由？");
                strcpy(line1,"ふざけないでくれる？");
                break;
            case 19:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"私たちにはちゃんとした目的があるのよ！");
                break;
            case 20:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"遊び半分で海を創ろうだなんて、お母様と私が");
                strcpy(line2,"絶対に許さないわ！");
                if(dialogue.frame==0)playMusic(10,1);
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"人生最後の晴れ舞台、精一杯踊りなさい！");
                break;
            case 22:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなた、さっきから妖精を倒しまくってるけど");
                strcpy(line2,"それでも自称神様なの？");
                break;
            case 2:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"酸素ボンベ代わりに良いですね");
                strcpy(line2,"幻想郷の海はダイビングに最適です");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"酸素ばかり吸ってたらそのうち酸素中毒になる");
                strcpy(line2,"わよ");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"水も妖精さんから頂いていますよ");
                strcpy(line2,"海で真水を飲むなんて贅沢です");
                break;
            case 5:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あら、あれが水だと思ってたの？");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"お湯でしたっけ？");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"一酸化二水素。猛毒ね。");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたの体は見る見るうちに錆ついて、風化し");
                strcpy(line2,"ていくの");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"毒…？");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"そう言われてみると、ちょっと胸が苦しいかも");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"毒の妖精を生み出すなんて…");
                strcpy(line2,"もしや、この海と大雨も毒？");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"さあ、どうでしょう");
                strcpy(line2,"少なくとも私達にとっては天国よ");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"毒でも毒でなくても、雨と海は困ります");
                strcpy(line2,"今すぐこの大水を消し去りなさい！");
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"海は私達の母なのよ");
                strcpy(line2,"蔑ろになんて出来るわけないじゃない");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたにも親はいるんでしょう？");
                break;
            case 16:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"海じゃないですけどね");
                break;
            case 17:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"空と陸…だったら面白いけど");
                break;
            case 18:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"…");
                break;
            case 19:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"…");
                strcpy(line2,"いつまでも喋ってはいられません");
                break;
            case 20:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"雨を止ませ、天に赤い日差しを！");
                strcpy(line2,"海を涸らし、地に緑の草木を！");
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"じゃあ私は、あなたの顔を海より麗しい真っ青");
                strcpy(line2,"にしてあげる");
                if(dialogue.frame==0)playMusic(10,1);
                break;
            case 22:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"海を嫌う人間など、冷たい岩の上で干からびて");
                strcpy(line2,"仕舞え！");
                break;
            case 23:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 20:
        switch(dialogue.lineStep)
        {
        case 1:
            dialogue.speaker=2;
            strcpy(line1,"早く泡の中に入りなさいよ！");
            strcpy(line2,"泡から出ると死ぬんだから！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 2:
            dialogue.speaker=2;
            strcpy(line1,"泡の外には空気が無いってこと、分かってる？");
            strcpy(line2,"早く泡の中に入りなさいよ！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 3:
            dialogue.speaker=2;
            strcpy(line1,"泡の外には空気が無いってこと、分かってる？");
            strcpy(line2,"早く泡の中に入りなさいよ！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            dialogue.lineStep=2;
            break;
        }
        break;
    case 21:
        switch(dialogue.lineStep)
        {
        case 1:
            dialogue.speaker=2;
            strcpy(line1,"早く泡の中に入りなさいよ！");
            strcpy(line2,"いつまで待たせるのよ！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 2:
            dialogue.speaker=2;
            strcpy(line1,"何も怖くないでしょ？");
            strcpy(line2,"早く泡の中に入りなさいよ！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 3:
            dialogue.speaker=2;
            strcpy(line1,"何も怖くないでしょ？");
            strcpy(line2,"早く泡の中に入りなさいよ！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            dialogue.lineStep=2;
            break;
        }
        break;
    case 22:
        switch(dialogue.lineStep)
        {
        case 1:
            dialogue.speaker=2;
            strcpy(line1,"早く泡の中に入りなさいよ！");
            strcpy(line2,"休憩なんて卑怯ね！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 2:
            dialogue.speaker=2;
            strcpy(line1,"もしかして水の流れに酔ってきた？");
            strcpy(line2,"泡の中の方が楽だから、早く入りなさいよ！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 3:
            dialogue.speaker=2;
            strcpy(line1,"もしかして水の流れに酔ってきた？");
            strcpy(line2,"泡の中の方が楽だから、早く入りなさいよ！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            dialogue.lineStep=2;
            break;
        }
        break;
    case 23:
        switch(dialogue.lineStep)
        {
        case 1:
            dialogue.speaker=2;
            strcpy(line1,"早く泡の中に入りなさいよ！");
            strcpy(line2,"勝手に始めても良いわけ？");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 2:
            dialogue.speaker=2;
            strcpy(line1,"泡の外はまるで宇宙のよう");
            strcpy(line2,"死にたくないなら早く泡の中に入りなさい！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            break;
        case 3:
            dialogue.speaker=2;
            strcpy(line1,"泡の外はまるで宇宙のよう");
            strcpy(line2,"死にたくないなら早く泡の中に入りなさい！");
            if(markBubblesContainingPlayer()!=0)
            {
                dialogue.speaker=3;
                dialogue.lineStep=0;
            }
            dialogue.lineStep=2;
            break;
        }
        break;
    case 11:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"さあさあ、あんたの「お母様」とやらを見せて");
                strcpy(line2,"よね");
                break;
            case 2:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"うう、やり直し！やり直しよ！");
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"馬鹿なこと言わないの！");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"はいはい！あっちよ！あっち！");
                strcpy(line2,"さっさと行きなさいよ！");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"どーもありがと、負けメイドさん");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"……");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"……絶対仕返ししてやるから");
                break;
            case 8:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"さあ、海の造り方を教えてくれ");
                break;
            case 2:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"なんでこんな人間に負けなきゃいけないの？");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"どうして…");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そういえば、お前の「お母様」はどこにいるん");
                strcpy(line2,"だ？");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"とりあえず廊下を進んでみるか");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"お母様、姫様、私にリベンジの機会を…");
                break;
            case 7:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"泡に包まれていると、なんだか元気になってき");
                strcpy(line2,"ました");
                break;
            case 2:
                dialogue.enemyIds[0]=5;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"こんな人間に負けるなんて…");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"悔しい…");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"あ、そうだ、犯人がまだ見つかっていません");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"この人魚じゃなさそうですし、もっと向こう");
                strcpy(line2,"に行ってみましょう");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"いつか必ずこの雪辱を…");
                break;
            case 7:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 12:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"ここ、なのかな");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"早く犯人を見つけ出して帰らなきゃ");
                break;
            case 3:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(6);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=120.0;
                }
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"赤、それは『物』の目的地");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 5:
                dialogue.enemyIds[0]=6;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"この星は、青から生まれ、緑を経て、ようやく");
                strcpy(line2,"赤になろうとしています");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたも未来を目指す赤い『物』の一員");
                strcpy(line2,"そんな者がこの青い海にご用ですか？");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"ついに来たわねボス！");
                strcpy(line2,"さっさとこの大水を元に戻しなさい");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"まあ、水を全部無くせとは言わないけどさ");
                strcpy(line2,"ちょっと命令されててね…");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"先程の闘いを拝見致しました");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"生彩に富み、躍動感の溢れる弾幕でした");
                strcpy(line2,"その振る舞いは、快晴時の真っ赤な太陽のよう");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"赤、赤って言うけど、服の色だけじゃないの");
                strcpy(line2,"今の私は紫（むらさき）に乗っ取られてるしー");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"『未来の赤』と『過去の青』をつなぐ紫");
                strcpy(line2,"しかしそれは、『現在の緑』とは相反する存在");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"その紫（むらさき）という者は、現在に生きて");
                strcpy(line2,"いるのですか？");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"よく分かんないけど、たぶんまだ死んでないん");
                strcpy(line2,"じゃないかなー");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"その紫（むらさき）という者に、海を無くせと");
                strcpy(line2,"頼まれたのですね？");
                break;
            case 16:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そうよ。このままだと幻想郷がオーバーフロー");
                strcpy(line2,"しちゃうんだってさ");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"大水を元に戻すまで地上に帰れないんだから、");
                strcpy(line2,"早くしてよ。深海って結構息苦しい…");
                break;
            case 18:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"海を元に戻すことはできません");
                strcpy(line2,"既に多くの者の棲家になっているのですから");
                break;
            case 19:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"代わりに私達の安全が脅かされてるんですけど");
                break;
            case 20:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"全ての者は海から生み出されたのです");
                strcpy(line2,"何を恐れる必要があるのでしょう");
                break;
            case 21:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"そういう事じゃなくてさあ…");
                strcpy(line2,"結界が破れそうなのよ");
                break;
            case 22:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"結界が決壊、ですか");
                break;
            case 23:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"水に棲めない生き物だっているし");
                break;
            case 24:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"それに私は未来を生きる赤い巫女なんでしょ");
                strcpy(line2,"青い海で生活する時代は過ぎ去ったのよ！");
                break;
            case 25:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"せっかく今は紫色なのですから、一周して海に");
                strcpy(line2,"戻るのも良いでしょう。私達は歓迎します");
                if(dialogue.frame==0)playMusic(12,1);
                break;
            case 26:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたの体には赤い海が巡っているのですから");
                break;
            case 27:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"「お母様」って奴はどこにいるんだ");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"さすがに地上が恋しくなってきたぜ");
                break;
            case 3:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(6);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=120.0;
                }
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"青、それは『物』の出発地");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 5:
                dialogue.enemyIds[0]=6;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"この星は、青から生まれ、緑を経て、ようやく");
                strcpy(line2,"赤になろうとしています");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたはそんな時代に生きる青い『物』の一員");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"やっと見つけたぜ");
                strcpy(line2,"この海を造ったのはお前だろ？");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"そうです");
                strcpy(line2,"どうかしましたか？");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"私に海の造り方を教えてくれ");
                strcpy(line2,"色々と参考にしようと思ってさ");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"無闇に海を創りだすことは危険です");
                strcpy(line2,"『物』の棲家となるのですから");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"お前は無闇に海を造ってないって言うのか？");
                strcpy(line2,"結構迷惑してる奴いたぜ？");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"何も害はありません");
                strcpy(line2,"みんな海から生まれたのですから");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"実際、あなたも楽しんでいるのでしょう？");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"まあな");
                strcpy(line2,"初めて海を見て興奮しちゃったぜ");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたからは青い光がかすかに滲み出ています");
                strcpy(line2,"それは今にも消えそうな霧雨のよう");
                break;
            case 16:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"青い人間ならば、海が無害であることは分かる");
                strcpy(line2,"でしょう");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"青いのは服だけだが…");
                strcpy(line2,"確かにここまで来られたんだから害は無いのか");
                break;
            case 18:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"でも海じゃ息が出来ないんだよな");
                strcpy(line2,"みんなはそれを心配してるんだ");
                break;
            case 19:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"地上がなくなった訳ではありません");
                strcpy(line2,"住み分ければ良いだけです");
                break;
            case 20:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そうは言っても森が海に浸かった所もあるし…");
                strcpy(line2,"お前ちょっとやり過ぎじゃないか？");
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"そんなことはないと信じています");
                break;
            case 22:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"「信じています」ってどういうことだ？");
                break;
            case 23:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"まあそれはいいでしょう");
                strcpy(line1,"そろそろお帰りください");
                break;
            case 24:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"待て待て、お前何か隠してるだろ？");
                break;
            case 25:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたが知ったところでどうにもなりません");
                if(dialogue.frame==0)playMusic(12,1);
                break;
            case 26:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"さあ、お帰りください");
                strcpy(line2,"母に生まれ、海に埋まれた大地のもとへ");
                break;
            case 27:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"ついについに？");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"ここに犯人がいるんですね！");
                break;
            case 3:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(6);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=120.0;
                }
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"緑、それは『物』の通過点");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 5:
                dialogue.enemyIds[0]=6;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"この星は、青から生まれ、緑を経て、赤を目指");
                strcpy(line2,"して時を過ごしています");
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"そんな今を生きるあなたは、緑の『物』の一員");
                strcpy(line2,"わざわざ海の底までようこそ");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"ええ、わざわざ来てやりました");
                strcpy(line2,"雨とお前を消し去るために！");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"緑は最も現実に近い色");
                strcpy(line2,"あなたからは外の世界の気配を感じます");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"外からここまでいらっしゃったのですね");
                strcpy(line2,"さぞお疲れでしょう。お茶をお出しします");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"そんな物いりません");
                strcpy(line2,"水は十分に頂きました。妖精さんから");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"訊く！なぜ雨を降らせた！");
                strcpy(line2,"なぜ海を造った！");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"なにか問題がありましたか？");
                strcpy(line2,"多くの命も生まれ、とても喜ばしいことです");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"勝手に雨を降らされては困ります");
                strcpy(line2,"雨は私たちが降らす物なのですよ？");
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"水が大量に増えたのですから当然雨も増えるで");
                strcpy(line2,"しょう。恵みの雨です。");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"では海を無くしなさい！今すぐに！");
                break;
            case 16:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"増えてしまった命を消すことはできません");
                strcpy(line2,"よって海も消せません");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"退く気はないようですね…");
                break;
            case 18:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"私は山の神、東風谷早苗！");
                strcpy(line2,"幻想郷のトップとしてお前を倒します！");
                break;
            case 19:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"神？なるほど、そういうことですか");
                break;
            case 20:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"先ほどから感じる緑色の風は、あなたが仕える");
                strcpy(line2,"神の力だったのですね");
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたは虎の威を借る狐にもなれていない");
                break;
            case 22:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"神になりたいのなら、命を捨てなさい");
                strcpy(line2,"命を操る者に自らの命は不要です");
                break;
            case 23:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"私は神！故郷も常識も全て捨ててきた！");
                strcpy(line2,"今さら命などに未練は…無い！");
                break;
            case 24:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"命を捨てられれば、海と命が無い世界を作るこ");
                strcpy(line2,"とも可能でしょう");
                if(dialogue.frame==0)playMusic(12,1);
                break;
            case 25:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"無事神になれたら、の話ですが");
                break;
            case 26:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"あなたは命を諦らめる？");
                strcpy(line2,"それとも命を明らめる？");
                break;
            case 27:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 13:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"海底に行くはずだったのに、空を飛んでる？");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"なのに息ができないのはなんで？");
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"地球の中心って真空だったのかな");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"迷子の迷子の子巫女さん");
                break;
            case 5:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                }
                break;
            case 6:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたのおうちはどこですか");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"あー、あのへんあのへん");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"『物の無い世界』はどう？");
                strcpy(line2,"清々しいでしょ？");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"物の無い世界？");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そう");
                strcpy(line2,"今この世界に存在するのは私一人だけなの");
                break;
            case 11:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"水、空気、光、命…");
                strcpy(line2,"ぜーんぶ他の世界へ持ってっちゃったわ！");
                break;
            case 12:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"そこに何故か私が迷い込んだと");
                strcpy(line2,"妖精もいたけど");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"それにしても、どうやって入ってきたの？");
                strcpy(line2,"空間も時間もあなたの世界とは違うはずよ");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"きっと紫（ゆかり）の仕業ね");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"縁（ゆかり）？");
                strcpy(line2,"この世界に来るのは因縁、宿命だったの？");
                break;
            case 16:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"そんなの私は知らないわ！");
                strcpy(line2,"あなた何者よ！");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"何を言ってるのか分からないんだけど");
                break;
            case 18:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"…");
                break;
            case 19:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"２つの光を感じるわ");
                break;
            case 20:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"無限の未来へ時を超える赤い光");
                strcpy(line2,"無限の彼方へ空を超える紫の光");
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"時空を超える赤紫の光");
                strcpy(line2,"それは観じることのできない幻の色");
                break;
            case 22:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"生憎あんたの演説に付き合ってる時間は無いの");
                strcpy(line2,"犯人は確定したからさっさと倒すわね");
                break;
            case 23:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"何で私の邪魔をするのよ");
                strcpy(line2,"私だけのこの世界を壊さないでよ！");
                break;
            case 24:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"残念なことに私の意志は曲がらないの");
                strcpy(line2,"光のようにね");
                break;
            case 25:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"結果を無くすには、原因を亡くせ");
                strcpy(line2,"基本中の基本ね！");
                if(dialogue.frame==0)playMusic(14,1);
                break;
            case 26:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"赤るい未来に生きたいのなら");
                strcpy(line2,"そのまま真っ直ぐ引き返せ！");
                break;
            case 27:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"相変わらず深海は真っ暗だな");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"これじゃ石臼の落とし主が現れても分かりっこ");
                strcpy(line2,"ないぜ");
                break;
            case 3:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                }
                break;
            case 4:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"石臼がどうしたの？");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"海の底に臼を落とした奴がいるんだとさ");
                strcpy(line2,"そいつを待ち伏せてるんだ");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 6:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"塩を出す白い臼なら私が持ってたわ！");
                strcpy(line2,"ちょっと前にどこかに落としたのも私");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"おお、お前か！");
                strcpy(line2,"待ってたぜ");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"その石臼ってもう他には無いのか？");
                strcpy(line2,"あるなら私に貸してくれ");
                break;
            case 9:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"ある訳ないじゃない");
                strcpy(line2,"もう私には必要ないの");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"私はこの異界で一人生きていくことに決めたん");
                strcpy(line2,"だから");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"異界？");
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"ここは『死んだ物』で溢れかえっていた世界よ");
                strcpy(line2,"でもそれらは何故か活き活きしていたわ");
                break;
            case 13:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"だから私は言ったの");
                strcpy(line2,"「そんなに生きたきゃ元の世界に戻れ」って");
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"もちろん簡単に戻れる訳じゃないから私が助け");
                strcpy(line2,"てあげたの。あの『白い臼』と『黒い臼』でね");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"だからここには何も物が無いのか");
                strcpy(line2,"あれ、でも妖精はいたぜ？");
                break;
            case 16:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"黒い臼から逃げちゃったのかな");
                strcpy(line2,"光でも逃げられないのに、何でだろう");
                break;
            case 17:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"っておい、黒い臼って何だ");
                strcpy(line2,"やっぱり臼を持ってるのか？");
                break;
            case 18:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"もう黒い臼には使い道がないわ");
                break;
            case 19:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"と思ったけどやっぱりあった");
                break;
            case 20:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"今ここで使ってみせてくれ");
                break;
            case 21:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"そうね。ここは死の世界");
                strcpy(line2,"一遍死んでみるのも悪くない");
                break;
            case 22:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"白い臼が手元に無いから、もう蘇らないけどね");
                break;
            case 23:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"死ぬほど強力な武器なのか？");
                break;
            case 24:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"この世界に入り込んだ罰としてあなたの望みを");
                strcpy(line2,"叶えてあげる！");
                if(dialogue.frame==0)playMusic(14,1);
                break;
            case 25:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"この世界に光は要らない！");
                strcpy(line2,"輝く命なんかすり潰されろ！");
                break;
            case 26:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"今も地上では見知らぬ者によって雨が降らされ");
                strcpy(line2,"ています");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"黒幕は本当に海にいるの？");
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"もしかして霊夢さんだったりして");
                break;
            case 4:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"どうも、レイムです！");
                break;
            case 5:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"あ、噂をすれば！");
                break;
            case 6:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=80.0;
                }
                break;
            case 7:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"雨を降らせたのは私だよ");
                break;
            case 8:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"でもそろそろ止むと思うよ");
                strcpy(line2,"引っ越しは全部終わったから");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"霊夢さん、何でこんなことをしたんですか？");
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=2;
                strcpy(line1,"いつまで他人のフリしてればいいの？");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"あれ、霊夢さんじゃない？");
                strcpy(line2,"お前は誰だ！");
                dialogueTitleTimer=400;
                dialogueTitleAlpha=0;
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"乙姫（おとひめ）とでも名乗っておくわ");
                strcpy(line2,"この世界に住むことにしたの");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"なら、なぜ地上に雨を降らせた！");
                break;
            case 14:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"邪魔な物を片付けたのよ");
                strcpy(line2,"私には水も光も酸素も生き物も必要ない");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"どこに持っていけば良いのか迷ってたら、丁度");
                strcpy(line2,"あなたたちの世界を見つけたの");
                break;
            case 16:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"たまたま見つけたから大雨を降らせたの？");
                break;
            case 17:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"酸素が無いと息ができない");
                strcpy(line2,"水が無いと生きていけない");
                break;
            case 18:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"そんなあなたたちには最高の『プレゼント』だ");
                strcpy(line2,"と思ったの");
                break;
            case 19:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"全く嬉しくないプレゼントですね");
                strcpy(line2,"きっとあなたには友人がいないでしょう");
                break;
            case 20:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"なんて無礼な生き物なのかしら");
                break;
            case 21:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"集中豪雨の黒幕め");
                strcpy(line2,"どんなお仕置きが良いですかね");
                break;
            case 22:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"もう雨は降らないって言ったでしょ？");
                strcpy(line2,"因縁付けてないで早く帰ってよ");
                break;
            case 23:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"いいえ、帰るわけにはいきません");
                strcpy(line2,"あなたは神を怒らせたのですから");
                break;
            case 24:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"あなたは神じゃないよ");
                strcpy(line2,"光り輝く命を持ってるんだから");
                break;
            case 25:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"私は神様です");
                strcpy(line2,"証拠としてあなたに勝ってみせます");
                break;
            case 26:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"勝率ゼロだねえ");
                strcpy(line2,"奇跡は起こせるの？");
                break;
            case 27:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"奇跡なんか無くても私は勝つ！");
                strcpy(line2,"今度こそ真犯人を打ちのめす！");
                break;
            case 28:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"開けてはいけないこの世界を覗いたんだもん");
                strcpy(line2,"覚悟はできてたってことだよね");
                if(dialogue.frame==0)playMusic(14,1);
                break;
            case 29:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                strcpy(line1,"ならこっちも死ぬ気でいくよ！");
                strcpy(line2,"この世界の最後の命は果たしてどっち？");
                break;
            case 30:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 14:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"まだ続けるつもり？");
                break;
            case 2:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"あんたボロボロじゃない");
                strcpy(line2,"もう諦めなさいよ");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"油断しない方が良いよ");
                break;
            case 4:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    dialogue.speaker=4;
                    dialogue.enemyExpressions[0]=4;
                    strcpy(line1,"油断しない方が良いよ");
                }
                break;
            case 5:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=232.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=272.0;
                    enemies[enemyIndex].value[1]=50.0;
                    enemies[enemyIndex].counter[0]=1;
                    scratchCounters[3]=enemyIndex;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=152.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=112.0;
                    enemies[enemyIndex].value[1]=50.0;
                    enemies[enemyIndex].counter[0]=2;
                    scratchCounters[4]=enemyIndex;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=30.0;
                    enemies[enemyIndex].counter[0]=0;
                    scratchCounters[2]=enemyIndex;
                    enemies[scratchCounters[2]].maxHealth=9999999;
                    enemies[scratchCounters[2]].health=9999999;
                    enemies[scratchCounters[3]].maxHealth=9999999;
                    enemies[scratchCounters[3]].health=9999999;
                    enemies[scratchCounters[4]].maxHealth=9999999;
                    enemies[scratchCounters[4]].health=9999999;
                }
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"あ、３人になった！");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"ご紹介します");
                strcpy(line2,"こちら、『現在の私』と『過去の私』です");
                break;
            case 8:
                if(suppressMusicBanner==0)
                {
                    dialogue.enemyIds[0]=8;
                    dialogue.waitFrames=52;
                    dialogue.enemyOffset=-100.0;
                }
                break;
            case 9:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.speaker=2;
                    dialogue.enemyIds[1]=7;
                    dialogue.enemyExpressions[1]=0;
                    dialogue.enemyPosition[1].x=384.0;
                    dialogue.enemyPosition[1].y=408.0;
                    strcpy(line1,"どうも");
                }
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyIds[1]=7;
                dialogue.enemyExpressions[1]=0;
                strcpy(line1,"どうも");
                break;
            case 11:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.speaker=2;
                    dialogue.enemyIds[2]=7;
                    dialogue.enemyExpressions[2]=0;
                    dialogue.enemyPosition[2].x=384.0;
                    dialogue.enemyPosition[2].y=408.0;
                    strcpy(line1,"これまたどうも");
                }
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyIds[2]=7;
                dialogue.enemyExpressions[2]=0;
                strcpy(line1,"これまたどうも");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"どうもどうも");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"って、意味が分からないんだけど！");
                strcpy(line2,"みんな同じにしか見えないし！");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"パワーを回復した私からはもう逃げられないよ");
                break;
            case 16:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    dialogue.playerIds[0]=3;
                    dialogue.speaker=4;
                    dialogue.speakingCharacter=1;
                    dialogue.playerExpressions[0]=4;
                    strcpy(line1,"ちょっと待て待て！");
                    dialogue.playerOffset=0.0;
                }
                break;
            case 17:
                {
                    if(suppressMusicBanner==0)
                    {
                        dialogue.waitFrames=128;
                        int bulletIndex=allocateProjectile(32,1,0,0,0,0,255,0,41);
                        if(bulletIndex!=-1)
                        {
                            bullets[bulletIndex].counter[0]=1;
                            bullets[bulletIndex].counter[1]=0;
                            bullets[bulletIndex].x=232.0;
                            bullets[bulletIndex].y=478.0;
                            bullets[bulletIndex].value[0]=272.0;
                            bullets[bulletIndex].value[1]=224.0;
                            bullets[bulletIndex].update=189;
                            bullets[bulletIndex].clearProtection=1;
                            bullets[bulletIndex].unknown60=1;
                            scratchCounters[0]=bulletIndex;
                        }
                        bulletIndex=allocateProjectile(32,1,0,0,0,0,255,0,41);
                        if(bulletIndex!=-1)
                        {
                            bullets[bulletIndex].counter[0]=2;
                            bullets[bulletIndex].counter[1]=0;
                            bullets[bulletIndex].x=152.0;
                            bullets[bulletIndex].y=478.0;
                            bullets[bulletIndex].value[0]=112.0;
                            bullets[bulletIndex].value[1]=224.0;
                            bullets[bulletIndex].update=189;
                            bullets[bulletIndex].clearProtection=1;
                            bullets[bulletIndex].unknown60=1;
                            scratchCounters[1]=bulletIndex;
                        }
                    }
                }
                break;
            case 18:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.playerIds[1]=1;
                    dialogue.speaker=1;
                    dialogue.speakingCharacter=1;
                    dialogue.playerExpressions[1]=0;
                    dialogue.playerPosition[1].x=0.0;
                    dialogue.playerPosition[1].y=408.0;
                    strcpy(line1,"間に合ったぜ！");
                }
                break;
            case 19:
                dialogue.playerIds[1]=1;
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[1]=0;
                strcpy(line1,"間に合ったぜ！");
                break;
            case 20:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.playerIds[2]=2;
                    dialogue.speaker=1;
                    dialogue.speakingCharacter=2;
                    dialogue.playerExpressions[2]=0;
                    dialogue.playerPosition[2].x=0.0;
                    dialogue.playerPosition[2].y=408.0;
                    strcpy(line1,"敵機を３機確認！");
                }
                break;
            case 21:
                dialogue.playerIds[2]=2;
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[2]=0;
                strcpy(line1,"敵機を３機確認！");
                break;
            case 22:
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"ああ、また魔理沙と早苗の夢を見てる…");
                strcpy(line2,"早く起きないと…");
                break;
            case 23:
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[1]=7;
                strcpy(line1,"霊夢、私は本物だ！");
                strcpy(line2,"ありったけのパワーをやるから目を醒ませ！");
                break;
            case 24:
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[2]=7;
                strcpy(line1,"霊夢さん、酸素と水で溺れ死んでください！");
                break;
            case 25:
                {
                    if(suppressMusicBanner==0)
                    {
                        dialogue.waitFrames=240;
                        dialogue.speaker=4;
                        int itemSlot;
                        double theta,angle,speed;
                        for(int i=0;i<=1;i++)
                        {
                            theta=nextSequenceValue(6283.0)*0.001;
                            for(int j=0;j<=19;j++)
                            {
                                itemSlot=findItemSlot();
                                if(itemSlot!=-1)
                                {
                                    items[itemSlot].active=1;
                                    items[itemSlot].collectState=0;
                                    items[itemSlot].kind=0;
                                    items[itemSlot].count=0;
                                    items[itemSlot].moveState=0;
                                    items[itemSlot].x=bullets[scratchCounters[0]].x;
                                    if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                    else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                    items[itemSlot].y=bullets[scratchCounters[0]].y;
                                    angle=j*3.1415926535898*2.0/20.0+theta;
                                    speed=(i*12+48)/20.0;
                                    items[itemSlot].moveX=cos(angle)*speed;
                                    items[itemSlot].moveY=sin(angle)*speed;
                                    items[itemSlot].fallSpeed=-3.0;
                                }
                            }
                        }
                        {
                            itemSlot=findItemSlot();
                            if(itemSlot!=-1)
                            {
                                items[itemSlot].active=1;
                                items[itemSlot].collectState=0;
                                items[itemSlot].kind=2;
                                items[itemSlot].count=0;
                                items[itemSlot].moveState=0;
                                items[itemSlot].x=bullets[scratchCounters[0]].x;
                                if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                items[itemSlot].y=bullets[scratchCounters[0]].y;
                                angle=0.0;
                                speed=0.0;
                                items[itemSlot].moveX=cos(angle)*speed;
                                items[itemSlot].moveY=sin(angle)*speed;
                                items[itemSlot].fallSpeed=-3.0;
                            }
                        }
                        for(int i=0;i<=1;i++)
                        {
                            theta=nextSequenceValue(6283.0)*0.001;
                            for(int j=0;j<=19;j++)
                            {
                                itemSlot=findItemSlot();
                                if(itemSlot!=-1)
                                {
                                    items[itemSlot].active=1;
                                    items[itemSlot].collectState=0;
                                    items[itemSlot].kind=4;
                                    items[itemSlot].count=0;
                                    items[itemSlot].moveState=0;
                                    items[itemSlot].x=bullets[scratchCounters[1]].x;
                                    if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                    else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                    items[itemSlot].y=bullets[scratchCounters[1]].y;
                                    angle=j*3.1415926535898*2.0/20.0+theta;
                                    speed=(i*12+48)/20.0;
                                    items[itemSlot].moveX=cos(angle)*speed;
                                    items[itemSlot].moveY=sin(angle)*speed;
                                    items[itemSlot].fallSpeed=-3.0;
                                }
                            }
                        }
                        {
                            itemSlot=findItemSlot();
                            if(itemSlot!=-1)
                            {
                                items[itemSlot].active=1;
                                items[itemSlot].collectState=0;
                                items[itemSlot].kind=7;
                                items[itemSlot].count=0;
                                items[itemSlot].moveState=0;
                                items[itemSlot].x=bullets[scratchCounters[1]].x;
                                if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                items[itemSlot].y=bullets[scratchCounters[1]].y;
                                angle=0.0;
                                speed=0.0;
                                items[itemSlot].moveX=cos(angle)*speed;
                                items[itemSlot].moveY=sin(angle)*speed;
                                items[itemSlot].fallSpeed=-3.0;
                            }
                        }
                    }
                }
                break;
            case 26:
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"パワーを回復した私にはもう敵わない");
                strcpy(line2,"魔理沙、早苗、私に協力して！");
                break;
            case 27:
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[1]=3;
                strcpy(line1,"当たり前だぜ！");
                strcpy(line2,"もう攻撃はできないけど");
                break;
            case 28:
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[2]=3;
                strcpy(line1,"頑張ります！");
                strcpy(line2,"攻撃する元気は無いけど");
                break;
            case 29:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"３対３ね");
                strcpy(line2,"面白いんじゃない？");
                break;
            case 30:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                dialogue.enemyExpressions[1]=3;
                dialogue.enemyExpressions[2]=3;
                strcpy(line1,"眩い三色の人間よ");
                strcpy(line2,"光を逐うこの闇は、お前達の墓となる！");
                break;
            case 31:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"逃げ出すなら今の内だけど、どうする？");
                break;
            case 2:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"逃げるべきなのはお前の方じゃないか？");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"油断しない方が良いよ");
                break;
            case 4:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    dialogue.speaker=4;
                    dialogue.enemyExpressions[0]=4;
                    strcpy(line1,"油断しない方が良いよ");
                }
                break;
            case 5:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=232.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=272.0;
                    enemies[enemyIndex].value[1]=50.0;
                    enemies[enemyIndex].counter[0]=2;
                    scratchCounters[3]=enemyIndex;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=152.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=112.0;
                    enemies[enemyIndex].value[1]=50.0;
                    enemies[enemyIndex].counter[0]=0;
                    scratchCounters[4]=enemyIndex;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=30.0;
                    enemies[enemyIndex].counter[0]=1;
                    scratchCounters[2]=enemyIndex;
                    enemies[scratchCounters[2]].maxHealth=9999999;
                    enemies[scratchCounters[2]].health=9999999;
                    enemies[scratchCounters[3]].maxHealth=9999999;
                    enemies[scratchCounters[3]].health=9999999;
                    enemies[scratchCounters[4]].maxHealth=9999999;
                    enemies[scratchCounters[4]].health=9999999;
                }
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"三つ子だったのか");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"ご紹介します");
                strcpy(line2,"こちら、『未来の私』と『現在の私』です");
                break;
            case 8:
                if(suppressMusicBanner==0)
                {
                    dialogue.enemyIds[0]=8;
                    dialogue.waitFrames=52;
                    dialogue.enemyOffset=-100.0;
                }
                break;
            case 9:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.speaker=2;
                    dialogue.enemyIds[1]=7;
                    dialogue.enemyExpressions[1]=0;
                    dialogue.enemyPosition[1].x=384.0;
                    dialogue.enemyPosition[1].y=408.0;
                    strcpy(line1,"お世話になります");
                }
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyIds[1]=7;
                dialogue.enemyExpressions[1]=0;
                strcpy(line1,"お世話になります");
                break;
            case 11:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.speaker=2;
                    dialogue.enemyIds[2]=7;
                    dialogue.enemyExpressions[2]=0;
                    dialogue.enemyPosition[2].x=384.0;
                    dialogue.enemyPosition[2].y=408.0;
                    strcpy(line1,"よろしくねー");
                }
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyIds[2]=7;
                dialogue.enemyExpressions[2]=0;
                strcpy(line1,"よろしくねー");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"不束者ですが");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"しかし、３対１は不公平だな");
                strcpy(line2,"こっちも増員したいぜ");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"もうすぐ来そうね");
                break;
            case 16:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    dialogue.playerIds[0]=3;
                    dialogue.speaker=4;
                    dialogue.speakingCharacter=2;
                    dialogue.playerExpressions[0]=4;
                    strcpy(line1,"やっと見つけました！");
                    dialogue.playerOffset=0.0;
                }
                break;
            case 17:
                {
                    if(suppressMusicBanner==0)
                    {
                        dialogue.waitFrames=128;
                        int bulletIndex=allocateProjectile(32,1,0,0,0,0,255,0,41);
                        if(bulletIndex!=-1)
                        {
                            bullets[bulletIndex].counter[0]=2;
                            bullets[bulletIndex].counter[1]=0;
                            bullets[bulletIndex].x=232.0;
                            bullets[bulletIndex].y=478.0;
                            bullets[bulletIndex].value[0]=272.0;
                            bullets[bulletIndex].value[1]=224.0;
                            bullets[bulletIndex].update=189;
                            bullets[bulletIndex].clearProtection=1;
                            bullets[bulletIndex].unknown60=1;
                            scratchCounters[0]=bulletIndex;
                        }
                        bulletIndex=allocateProjectile(32,1,0,0,0,0,255,0,41);
                        if(bulletIndex!=-1)
                        {
                            bullets[bulletIndex].counter[0]=0;
                            bullets[bulletIndex].counter[1]=0;
                            bullets[bulletIndex].x=152.0;
                            bullets[bulletIndex].y=478.0;
                            bullets[bulletIndex].value[0]=112.0;
                            bullets[bulletIndex].value[1]=224.0;
                            bullets[bulletIndex].update=189;
                            bullets[bulletIndex].clearProtection=1;
                            bullets[bulletIndex].unknown60=1;
                            scratchCounters[1]=bulletIndex;
                        }
                    }
                }
                break;
            case 18:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.playerIds[1]=2;
                    dialogue.speaker=1;
                    dialogue.speakingCharacter=2;
                    dialogue.playerExpressions[1]=0;
                    dialogue.playerPosition[1].x=0.0;
                    dialogue.playerPosition[1].y=408.0;
                    strcpy(line1,"いきなり消えたと思ったら、こんなとこに");
                }
                break;
            case 19:
                dialogue.playerIds[1]=2;
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[1]=0;
                strcpy(line1,"いきなり消えたと思ったら、こんなとこに");
                break;
            case 20:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.playerIds[2]=0;
                    dialogue.speaker=1;
                    dialogue.speakingCharacter=0;
                    dialogue.playerExpressions[2]=0;
                    dialogue.playerPosition[2].x=0.0;
                    dialogue.playerPosition[2].y=408.0;
                    strcpy(line1,"仲間のところに逃げていたのね");
                }
                break;
            case 21:
                dialogue.playerIds[2]=0;
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[2]=0;
                strcpy(line1,"仲間のところに逃げていたのね");
                break;
            case 22:
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"なんで霊夢と早苗がいるんだ？");
                strcpy(line2,"臼は渡さないぜ？");
                break;
            case 23:
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[1]=7;
                strcpy(line1,"そんなもの要りません！");
                strcpy(line2,"パワーをあげるのであいつらを倒して下さい！");
                break;
            case 24:
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[2]=7;
                strcpy(line1,"私はもう疲れたから、魔理沙、後はよろしく");
                break;
            case 25:
                {
                    if(suppressMusicBanner==0)
                    {
                        dialogue.waitFrames=240;
                        dialogue.speaker=4;
                        int itemSlot;
                        double theta,angle,speed;
                        for(int i=0;i<=1;i++)
                        {
                            theta=nextSequenceValue(6283.0)*0.001;
                            for(int j=0;j<=19;j++)
                            {
                                itemSlot=findItemSlot();
                                if(itemSlot!=-1)
                                {
                                    items[itemSlot].active=1;
                                    items[itemSlot].collectState=0;
                                    items[itemSlot].kind=0;
                                    items[itemSlot].count=0;
                                    items[itemSlot].moveState=0;
                                    items[itemSlot].x=bullets[scratchCounters[0]].x;
                                    if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                    else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                    items[itemSlot].y=bullets[scratchCounters[0]].y;
                                    angle=j*3.1415926535898*2.0/20.0+theta;
                                    speed=(i*12+48)/20.0;
                                    items[itemSlot].moveX=cos(angle)*speed;
                                    items[itemSlot].moveY=sin(angle)*speed;
                                    items[itemSlot].fallSpeed=-3.0;
                                }
                            }
                        }
                        {
                            itemSlot=findItemSlot();
                            if(itemSlot!=-1)
                            {
                                items[itemSlot].active=1;
                                items[itemSlot].collectState=0;
                                items[itemSlot].kind=2;
                                items[itemSlot].count=0;
                                items[itemSlot].moveState=0;
                                items[itemSlot].x=bullets[scratchCounters[0]].x;
                                if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                items[itemSlot].y=bullets[scratchCounters[0]].y;
                                angle=0.0;
                                speed=0.0;
                                items[itemSlot].moveX=cos(angle)*speed;
                                items[itemSlot].moveY=sin(angle)*speed;
                                items[itemSlot].fallSpeed=-3.0;
                            }
                        }
                        for(int i=0;i<=1;i++)
                        {
                            theta=nextSequenceValue(6283.0)*0.001;
                            for(int j=0;j<=19;j++)
                            {
                                itemSlot=findItemSlot();
                                if(itemSlot!=-1)
                                {
                                    items[itemSlot].active=1;
                                    items[itemSlot].collectState=0;
                                    items[itemSlot].kind=4;
                                    items[itemSlot].count=0;
                                    items[itemSlot].moveState=0;
                                    items[itemSlot].x=bullets[scratchCounters[1]].x;
                                    if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                    else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                    items[itemSlot].y=bullets[scratchCounters[1]].y;
                                    angle=j*3.1415926535898*2.0/20.0+theta;
                                    speed=(i*12+48)/20.0;
                                    items[itemSlot].moveX=cos(angle)*speed;
                                    items[itemSlot].moveY=sin(angle)*speed;
                                    items[itemSlot].fallSpeed=-3.0;
                                }
                            }
                        }
                        {
                            itemSlot=findItemSlot();
                            if(itemSlot!=-1)
                            {
                                items[itemSlot].active=1;
                                items[itemSlot].collectState=0;
                                items[itemSlot].kind=7;
                                items[itemSlot].count=0;
                                items[itemSlot].moveState=0;
                                items[itemSlot].x=bullets[scratchCounters[1]].x;
                                if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                items[itemSlot].y=bullets[scratchCounters[1]].y;
                                angle=0.0;
                                speed=0.0;
                                items[itemSlot].moveX=cos(angle)*speed;
                                items[itemSlot].moveY=sin(angle)*speed;
                                items[itemSlot].fallSpeed=-3.0;
                            }
                        }
                    }
                }
                break;
            case 26:
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"霧雨魔理沙、フルパワー！");
                strcpy(line2,"さっさと勝負再開しようぜ！");
                break;
            case 27:
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[1]=3;
                strcpy(line1,"応援してます");
                strcpy(line2,"がんばれー");
                break;
            case 28:
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[2]=3;
                strcpy(line1,"じゃあ、私は休むから");
                strcpy(line2,"がんばれー");
                break;
            case 29:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"３対３ね");
                strcpy(line2,"面白いんじゃない？");
                break;
            case 30:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                dialogue.enemyExpressions[1]=3;
                dialogue.enemyExpressions[2]=3;
                strcpy(line1,"眩い三色の人間よ");
                strcpy(line2,"光を逐うこの闇は、お前達の墓となる！");
                break;
            case 31:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"なかなかの強さね！");
                break;
            case 2:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=2;
                strcpy(line1,"だから言ったでしょう？");
                strcpy(line2,"私はあなたに勝つって");
                break;
            case 3:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"油断しない方が良いよ");
                break;
            case 4:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    dialogue.speaker=4;
                    dialogue.enemyExpressions[0]=4;
                    strcpy(line1,"油断しない方が良いよ");
                }
                break;
            case 5:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=128;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=232.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=272.0;
                    enemies[enemyIndex].value[1]=50.0;
                    enemies[enemyIndex].counter[0]=0;
                    scratchCounters[3]=enemyIndex;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=152.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=112.0;
                    enemies[enemyIndex].value[1]=50.0;
                    enemies[enemyIndex].counter[0]=1;
                    scratchCounters[4]=enemyIndex;
                    enemyIndex=allocateSpecialEnemy(7);
                    enemies[enemyIndex].update=14;
                    enemies[enemyIndex].x=192.0;
                    enemies[enemyIndex].y=-30.0;
                    enemies[enemyIndex].value[0]=192.0;
                    enemies[enemyIndex].value[1]=30.0;
                    enemies[enemyIndex].counter[0]=2;
                    scratchCounters[2]=enemyIndex;
                    enemies[scratchCounters[2]].maxHealth=9999999;
                    enemies[scratchCounters[2]].health=9999999;
                    enemies[scratchCounters[3]].maxHealth=9999999;
                    enemies[scratchCounters[3]].health=9999999;
                    enemies[scratchCounters[4]].maxHealth=9999999;
                    enemies[scratchCounters[4]].health=9999999;
                }
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"増えた！黒幕は複数人いたのですね！");
                break;
            case 7:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"お久しぶりです");
                strcpy(line2,"『未来の私』と『過去の私』");
                break;
            case 8:
                if(suppressMusicBanner==0)
                {
                    dialogue.enemyIds[0]=8;
                    dialogue.waitFrames=52;
                    dialogue.enemyOffset=-100.0;
                }
                break;
            case 9:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.speaker=2;
                    dialogue.enemyIds[1]=7;
                    dialogue.enemyExpressions[1]=0;
                    dialogue.enemyPosition[1].x=384.0;
                    dialogue.enemyPosition[1].y=408.0;
                    strcpy(line1,"元気だったー？");
                }
                break;
            case 10:
                dialogue.speaker=2;
                dialogue.enemyIds[1]=7;
                dialogue.enemyExpressions[1]=0;
                strcpy(line1,"元気だったー？");
                break;
            case 11:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.speaker=2;
                    dialogue.enemyIds[2]=7;
                    dialogue.enemyExpressions[2]=0;
                    dialogue.enemyPosition[2].x=384.0;
                    dialogue.enemyPosition[2].y=408.0;
                    strcpy(line1,"私は大丈夫");
                }
                break;
            case 12:
                dialogue.speaker=2;
                dialogue.enemyIds[2]=7;
                dialogue.enemyExpressions[2]=0;
                strcpy(line1,"私は大丈夫");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=5;
                strcpy(line1,"はあ…");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=6;
                strcpy(line1,"３対１とはなんて卑怯なんでしょう");
                strcpy(line2,"感心してしまいます");
                break;
            case 15:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=1;
                strcpy(line1,"そちらのお仲間もいらっしゃるようですよ");
                break;
            case 16:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=64;
                    dialogue.playerIds[0]=3;
                    dialogue.speaker=4;
                    dialogue.speakingCharacter=0;
                    dialogue.playerExpressions[0]=4;
                    strcpy(line1,"待ちなさいよ犯人！");
                    dialogue.playerOffset=0.0;
                }
                break;
            case 17:
                {
                    if(suppressMusicBanner==0)
                    {
                        dialogue.waitFrames=128;
                        int bulletIndex=allocateProjectile(32,1,0,0,0,0,255,0,41);
                        if(bulletIndex!=-1)
                        {
                            bullets[bulletIndex].counter[0]=0;
                            bullets[bulletIndex].counter[1]=0;
                            bullets[bulletIndex].x=232.0;
                            bullets[bulletIndex].y=478.0;
                            bullets[bulletIndex].value[0]=272.0;
                            bullets[bulletIndex].value[1]=224.0;
                            bullets[bulletIndex].update=189;
                            bullets[bulletIndex].clearProtection=1;
                            bullets[bulletIndex].unknown60=1;
                            scratchCounters[0]=bulletIndex;
                        }
                        bulletIndex=allocateProjectile(32,1,0,0,0,0,255,0,41);
                        if(bulletIndex!=-1)
                        {
                            bullets[bulletIndex].counter[0]=1;
                            bullets[bulletIndex].counter[1]=0;
                            bullets[bulletIndex].x=152.0;
                            bullets[bulletIndex].y=478.0;
                            bullets[bulletIndex].value[0]=112.0;
                            bullets[bulletIndex].value[1]=224.0;
                            bullets[bulletIndex].update=189;
                            bullets[bulletIndex].clearProtection=1;
                            bullets[bulletIndex].unknown60=1;
                            scratchCounters[1]=bulletIndex;
                        }
                    }
                }
                break;
            case 18:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.playerIds[1]=0;
                    dialogue.speaker=1;
                    dialogue.speakingCharacter=0;
                    dialogue.playerExpressions[1]=0;
                    dialogue.playerPosition[1].x=0.0;
                    dialogue.playerPosition[1].y=408.0;
                    strcpy(line1,"逃げたって無駄なんだから");
                }
                break;
            case 19:
                dialogue.playerIds[1]=0;
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[1]=0;
                strcpy(line1,"逃げたって無駄なんだから");
                break;
            case 20:
                if(suppressMusicBanner==0)
                {
                    dialogue.waitFrames=1;
                    dialogue.playerIds[2]=1;
                    dialogue.speaker=1;
                    dialogue.speakingCharacter=1;
                    dialogue.playerExpressions[2]=0;
                    dialogue.playerPosition[2].x=0.0;
                    dialogue.playerPosition[2].y=408.0;
                    strcpy(line1,"やっと追い詰めたぜ");
                }
                break;
            case 21:
                dialogue.playerIds[2]=1;
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[2]=0;
                strcpy(line1,"やっと追い詰めたぜ");
                break;
            case 22:
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"霊夢さんと魔理沙さん？");
                strcpy(line2,"私と一緒に闘ってくれるんですか？");
                break;
            case 23:
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[1]=7;
                strcpy(line1,"面倒臭いからあんたが倒してくれると助かるわ");
                strcpy(line2,"これはプレゼントよ");
                break;
            case 24:
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[2]=7;
                strcpy(line1,"つまらない物だが私からも贈り物だぜ");
                break;
            case 25:
                {
                    if(suppressMusicBanner==0)
                    {
                        dialogue.waitFrames=240;
                        dialogue.speaker=4;
                        int itemSlot;
                        double theta,angle,speed;
                        for(int i=0;i<=1;i++)
                        {
                            theta=nextSequenceValue(6283.0)*0.001;
                            for(int j=0;j<=19;j++)
                            {
                                itemSlot=findItemSlot();
                                if(itemSlot!=-1)
                                {
                                    items[itemSlot].active=1;
                                    items[itemSlot].collectState=0;
                                    items[itemSlot].kind=0;
                                    items[itemSlot].count=0;
                                    items[itemSlot].moveState=0;
                                    items[itemSlot].x=bullets[scratchCounters[0]].x;
                                    if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                    else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                    items[itemSlot].y=bullets[scratchCounters[0]].y;
                                    angle=j*3.1415926535898*2.0/20.0+theta;
                                    speed=(i*12+48)/20.0;
                                    items[itemSlot].moveX=cos(angle)*speed;
                                    items[itemSlot].moveY=sin(angle)*speed;
                                    items[itemSlot].fallSpeed=-3.0;
                                }
                            }
                        }
                        {
                            itemSlot=findItemSlot();
                            if(itemSlot!=-1)
                            {
                                items[itemSlot].active=1;
                                items[itemSlot].collectState=0;
                                items[itemSlot].kind=2;
                                items[itemSlot].count=0;
                                items[itemSlot].moveState=0;
                                items[itemSlot].x=bullets[scratchCounters[0]].x;
                                if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                items[itemSlot].y=bullets[scratchCounters[0]].y;
                                angle=0.0;
                                speed=0.0;
                                items[itemSlot].moveX=cos(angle)*speed;
                                items[itemSlot].moveY=sin(angle)*speed;
                                items[itemSlot].fallSpeed=-3.0;
                            }
                        }
                        for(int i=0;i<=1;i++)
                        {
                            theta=nextSequenceValue(6283.0)*0.001;
                            for(int j=0;j<=19;j++)
                            {
                                itemSlot=findItemSlot();
                                if(itemSlot!=-1)
                                {
                                    items[itemSlot].active=1;
                                    items[itemSlot].collectState=0;
                                    items[itemSlot].kind=4;
                                    items[itemSlot].count=0;
                                    items[itemSlot].moveState=0;
                                    items[itemSlot].x=bullets[scratchCounters[1]].x;
                                    if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                    else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                    items[itemSlot].y=bullets[scratchCounters[1]].y;
                                    angle=j*3.1415926535898*2.0/20.0+theta;
                                    speed=(i*12+48)/20.0;
                                    items[itemSlot].moveX=cos(angle)*speed;
                                    items[itemSlot].moveY=sin(angle)*speed;
                                    items[itemSlot].fallSpeed=-3.0;
                                }
                            }
                        }
                        {
                            itemSlot=findItemSlot();
                            if(itemSlot!=-1)
                            {
                                items[itemSlot].active=1;
                                items[itemSlot].collectState=0;
                                items[itemSlot].kind=7;
                                items[itemSlot].count=0;
                                items[itemSlot].moveState=0;
                                items[itemSlot].x=bullets[scratchCounters[1]].x;
                                if(items[itemSlot].x<0.0)items[itemSlot].x=0.0;
                                else if(items[itemSlot].x>384.0)items[itemSlot].x=384.0;
                                items[itemSlot].y=bullets[scratchCounters[1]].y;
                                angle=0.0;
                                speed=0.0;
                                items[itemSlot].moveX=cos(angle)*speed;
                                items[itemSlot].moveY=sin(angle)*speed;
                                items[itemSlot].fallSpeed=-3.0;
                            }
                        }
                    }
                }
                break;
            case 26:
                dialogue.speaker=1;
                dialogue.speakingCharacter=2;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"酸素満タン、水満タン");
                strcpy(line2,"心も満ちるプレゼント、ありがたいです");
                break;
            case 27:
                dialogue.speaker=1;
                dialogue.speakingCharacter=0;
                dialogue.playerExpressions[1]=3;
                strcpy(line1,"早苗が初めて活躍する時が来たわね");
                break;
            case 28:
                dialogue.speaker=1;
                dialogue.speakingCharacter=1;
                dialogue.playerExpressions[2]=3;
                strcpy(line1,"やっとだな");
                break;
            case 29:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=0;
                strcpy(line1,"３対３ね");
                strcpy(line2,"面白いんじゃない？");
                break;
            case 30:
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=3;
                dialogue.enemyExpressions[1]=3;
                dialogue.enemyExpressions[2]=3;
                strcpy(line1,"眩い三色の人間よ");
                strcpy(line2,"光を逐うこの闇は、お前達の墓となる！");
                break;
            case 31:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    case 15:
        switch(playerCharacter)
        {
        case 0:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=0;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"勝ちましたー");
                break;
            case 2:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"負けました…");
                break;
            case 3:
                dialogue.speaker=2;
                strcpy(line1,"で、私に何をさせるつもりなの？");
                strcpy(line2,"水を全部元に戻せば良い？");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"うーん、それよりも…");
                strcpy(line2,"お酒を増やしなさい");
                break;
            case 5:
                dialogue.speaker=2;
                strcpy(line1,"え？");
                strcpy(line2,"お酒を増やす？");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"あんたなら簡単にできるんでしょ");
                strcpy(line2,"お金でも良いわ");
                break;
            case 7:
                dialogue.speaker=2;
                strcpy(line1,"まあ、それでいいのなら");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"やってくれるのね？");
                strcpy(line2,"じゃあ早く私のところに来てよ");
                break;
            case 9:
                dialogue.speaker=2;
                strcpy(line1,"別に現地に行かなくても増やせるよ");
                strcpy(line2,"ほら");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"ここでお酒呑んだってつまらないじゃない");
                strcpy(line2,"おもてなししてやるから一緒に来なさいよ");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"当然食材はあんたが調達するんだからね");
                break;
            case 12:
                dialogue.speaker=2;
                strcpy(line1,"時空を超えて何しに来たのかと思ったら、");
                strcpy(line2,"こんなくだらないこと言いに来たのね");
                break;
            case 13:
                dialogue.speaker=2;
                strcpy(line1,"気に入ったわ！");
                strcpy(line2,"私を『龍宮城』へ連れてってよ！");
                break;
            case 14:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"みんなで呑むお酒は時を忘れるほど楽しいわ");
                strcpy(line2,"独りぼっちの世界になんて籠ってちゃダメよ");
                break;
            case 15:
                dialogue.speaker=2;
                strcpy(line1,"やっぱり命は面白い！");
                strcpy(line2,"寿命の限り未来を生きてやろうじゃない！");
                break;
            case 16:
                dialogue.speaker=3;
                break;
            }
            break;
        case 1:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=1;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"で、臼は使ったのか？");
                strcpy(line2,"霊夢と早苗が消えたけど、もしかして…");
                break;
            case 2:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"使ったよ…弾幕として");
                strcpy(line2,"さっきの２人に危害は加えてないから大丈夫");
                break;
            case 3:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"あー、なんかすり潰してたな");
                strcpy(line2,"そういうのが見たかった訳じゃないんだが");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"でもお前の弾幕を見れて良かった");
                strcpy(line2,"地上に来てみんなと遊ぼうぜ");
                break;
            case 5:
                dialogue.speaker=2;
                strcpy(line1,"地上？あなたの棲み家のこと？");
                strcpy(line2,"私はもう他人と関わりたくないんだけど");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"ダークな過去でもあるのか知らないが、独りで");
                strcpy(line2,"過ごす人生なんて死んでるのと一緒だぜ");
                break;
            case 7:
                dialogue.speaker=2;
                strcpy(line1,"異界に生きる者はみな死んでいるのよ");
                break;
            case 8:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=7;
                strcpy(line1,"臼から生まれたベビー達がお母さんを呼んでる");
                strcpy(line2,"行ってやらないと");
                break;
            case 9:
                dialogue.speaker=2;
                strcpy(line1,"海琴や恵がいるじゃない");
                strcpy(line2,"あなた、しつこいよ");
                break;
            case 10:
                dialogue.speaker=2;
                strcpy(line1,"…私の臼が欲しいだけなんでしょ");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"ああそうだ。最初からそう言ってるじゃないか");
                break;
            case 12:
                dialogue.speaker=2;
                strcpy(line1,"あなたには使いこなせないから無駄");
                strcpy(line2,"ただの塩しか出せないよ");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"それで十分。弾幕はミネラルパワーだ！");
                strcpy(line2,"炎天下には塩添加の弾幕ってね！");
                break;
            case 14:
                dialogue.speaker=2;
                strcpy(line1,"真夏の熱中症予防に塩分補給は重要だよね");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"だよねー。だから、臼くれ！");
                break;
            case 16:
                dialogue.speaker=2;
                strcpy(line1,"実は、臼の最後の使い道を探してたの");
                strcpy(line2,"あなたの命をすり潰そうかとも思ったけど…");
                break;
            case 17:
                dialogue.speaker=2;
                strcpy(line1,"強いあなたに協力できるのなら…");
                break;
            case 18:
                dialogue.speaker=3;
                break;
            }
            break;
        case 2:
            switch(dialogue.lineStep)
            {
            case 1:
                dialogue.playerIds[0]=2;
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"黒幕を倒しました！");
                strcpy(line2,"霊夢さんと魔理沙さんのおかげです！");
                break;
            case 2:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=4;
                strcpy(line1,"って、あれ？２人がいない？");
                break;
            case 3:
                dialogue.enemyIds[0]=7;
                dialogue.speaker=2;
                dialogue.enemyExpressions[0]=4;
                strcpy(line1,"赤と青の方には元の世界に帰って頂きました…");
                break;
            case 4:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"…あなたって意外とそこまで性格悪くない？");
                strcpy(line2,"３対１で闘うことも出来たんじゃないの？");
                break;
            case 5:
                dialogue.speaker=2;
                strcpy(line1,"やっぱり失礼ね、あなた");
                break;
            case 6:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=0;
                strcpy(line1,"人や物を自在に操る…");
                strcpy(line2,"あなたの力は神の力に匹敵します");
                break;
            case 7:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"重罪人ではありますが、更生した暁には幻想郷");
                strcpy(line2,"で暮らすことを私が許可します");
                break;
            case 8:
                dialogue.speaker=2;
                strcpy(line1,"私を何かに利用したいんでしょ？");
                strcpy(line2,"正直に言ってよ");
                break;
            case 9:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"とんでもない！私がそんな風に見えますか？");
                strcpy(line2,"私はあなたの才能を輝かせようとしているだけ");
                break;
            case 10:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"私も元々は幻想郷の外で巫女をしておりました");
                strcpy(line2,"ところが幻想郷にやって来てからというもの…");
                break;
            case 11:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"人妖問わず世界中から信頼を受ける賢人となり");
                strcpy(line2,"なんと現在では神にまでなってしまったのです");
                break;
            case 12:
                dialogue.speaker=2;
                strcpy(line1,"だから、あなたは神ではないし、賢人でもない");
                break;
            case 13:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=1;
                strcpy(line1,"さあ、幻想郷で最強になりましょう！");
                strcpy(line2,"私のように！");
                break;
            case 14:
                dialogue.speaker=2;
                strcpy(line1,"あーもう！しつこい悪徳宗教家は私が潰す！");
                strcpy(line2,"まずは緑のお前と、仲間の赤と青だ！");
                break;
            case 15:
                dialogue.speaker=1;
                dialogue.playerExpressions[0]=3;
                strcpy(line1,"プレゼントのお返しは弾幕で致しましょう");
                strcpy(line2,"水も光も酸素も生き物も大量の幻想郷でね");
                break;
            case 16:
                dialogue.speaker=2;
                strcpy(line1,"２度目の弾幕勝負、次こそ絶対に勝つ！");
                strcpy(line2,"有為転変は世の習いだ！");
                break;
            case 17:
                dialogue.speaker=3;
                break;
            }
            break;
        }
        break;
    }
    DrawStringToHandle(56,373,line1,color,dialogueFont,0,FALSE);
    DrawStringToHandle(58,375,line1,color,dialogueFont,0,FALSE);
    DrawStringToHandle(56,375,line1,color,dialogueFont,0,FALSE);
    DrawStringToHandle(58,373,line1,color,dialogueFont,0,FALSE);
    DrawStringToHandle(57,374,line1,GetColor(255,255,255),dialogueFont,0,FALSE);
    DrawStringToHandle(56,393,line2,color,dialogueFont,0,FALSE);
    DrawStringToHandle(58,395,line2,color,dialogueFont,0,FALSE);
    DrawStringToHandle(56,395,line2,color,dialogueFont,0,FALSE);
    DrawStringToHandle(58,393,line2,color,dialogueFont,0,FALSE);
    DrawStringToHandle(57,394,line2,GetColor(255,255,255),dialogueFont,0,FALSE);
    if(suppressMusicBanner==0 && dialogue.waitFrames==0)
    {
        if(CheckStatePadOrKey(configpad.shot)==1 || CheckStatePadOrKey(configpad.skip)!=0)
        {
            dialogue.lineStep++;
            dialogue.frame=0;
        }
        else dialogue.frame++;
    }
}

