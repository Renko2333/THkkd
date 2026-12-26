#include "../all_bindings.h"

void updateBossEffects()
{
    if (bossState.effectMode == 2) {
        approachValue(&bossState.effectX,enemies[bossState.specialIndex].x,20.0);
        approachValue(&bossState.effectY,enemies[bossState.specialIndex].y,20.0);
        bossState.effectScale -= bossState.effectDecay;
    } else if (bossState.effectMode == 1) {
        approachValue(&bossState.effectX,enemies[bossState.specialIndex].x,20.0);
        approachValue(&bossState.effectY,enemies[bossState.specialIndex].y,20.0);
        approachValue(&bossState.effectScale,1.01,24.0);
        if (bossState.effectScale >= 1.0) {
            bossState.effectMode = 2;
            bossState.effectScale = 1.0;
        }
    }
    if (bossState.introMode == 2 || bossState.introMode == 4) {
        bossState.introOffset -= 6.0;
        bossState.introAngle += 0.052;
    } else if (bossState.introMode == 1) {
        bossState.introPercent += 2.0;
        bossState.introOffset -= bossState.introVelocity;
        bossState.introVelocity *= bossState.introDamping;
        bossState.introDamping -= 0.002;
        if (bossState.introPercent >= 100.0) {
            bossState.introMode = 2;
            bossState.introPercent = 100.0;
            bossState.introAngle = 1.5707963267949;
        }
    } else if (bossState.introMode == 3) {
        approachValue(&bossState.introPercent,0.0,40.0);
        bossState.introOffset -= 6.0;
        bossState.introAngle += 0.052;
    }
}

void startSceneMovies(int rewind)
{
    switch (sceneMode) {
    case 0:
    case 2:
        if (rewind)
            SeekMovieToGraph(sceneGraphs[0], 0);
        PlayMovieToGraph(sceneGraphs[0], 1, 0);
        break;
    case 1:
        if (rewind)
            SeekMovieToGraph(sceneGraphs[2], 0);
        switch (backgroundCounters[0]) {
        case 0:
            PlayMovieToGraph(sceneGraphs[2], 1, 0);
            break;
        case 1:
            PlayMovieToGraph(sceneGraphs[2], 1, 0);
            PlayMovieToGraph(sceneGraphs[3], 1, 0);
            break;
        case 2:
            PlayMovieToGraph(sceneGraphs[3], 1, 0);
            break;
        case 3:
            PlayMovieToGraph(sceneGraphs[3], 1, 0);
            PlayMovieToGraph(sceneGraphs[4], 1, 0);
            break;
        case 4:
            PlayMovieToGraph(sceneGraphs[4], 1, 0);
            break;
        case 5:
            PlayMovieToGraph(sceneGraphs[4], 1, 0);
            PlayMovieToGraph(sceneGraphs[5], 1, 0);
            break;
        }
        break;
    }
}

void pauseSceneMovies()
{
    switch (sceneMode) {
    case 0:
    case 2:
        PauseMovieToGraph(sceneGraphs[0],0);
        break;
    case 1:
        PauseMovieToGraph(sceneGraphs[2],0);
        PauseMovieToGraph(sceneGraphs[3],0);
        PauseMovieToGraph(sceneGraphs[4],0);
        break;
    }
}

void drawStageBackground0()
{
    drawFieldGraph(0,0,sceneGraphs[0],0);
}

void drawStageBackground1()
{
    switch(backgroundCounters[0]) {
    case 0:
        drawFieldGraph(0,0,sceneGraphs[2],0);
        break;
    case 1:
        setScaledDrawBright(0.1,0.7,1.0);
        drawFieldGraph(0,0,sceneGraphs[3],1);
        SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
        SetDrawBlendMode(1,backgroundCounters[1]);
        drawFieldGraph(0,0,sceneGraphs[2],0);
        SetDrawBlendMode(0,255);
        break;
    case 2:
        setScaledDrawBright(0.1,0.7,1.0);
        drawFieldGraph(0,0,sceneGraphs[3],1);
        SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
        break;
    case 3:
        setScaledDrawBright(0.1,0.7,1.0);
        drawFieldGraph(0,0,sceneGraphs[4],0);
        SetDrawBlendMode(1,backgroundCounters[1]);
        drawFieldGraph(0,0,sceneGraphs[3],1);
        SetDrawBlendMode(0,255);
        SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
        break;
    case 4:
        setScaledDrawBright(0.1,0.7,1.0);
        drawFieldGraph(0,0,sceneGraphs[4],0);
        SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
        break;
    case 5:
        setScaledDrawBright(0.1,0.7,1.0);
        drawFieldGraph(0,0,sceneGraphs[3],1);
        SetDrawBlendMode(1,backgroundCounters[1]);
        drawFieldGraph(0,0,sceneGraphs[4],0);
        SetDrawBlendMode(0,255);
        SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
        break;
    }
}

void drawStageBackground2()
{
    if(suppressMusicBanner==0 && GetMovieStateToGraph(sceneGraphs[0])==0)
        startSceneMovies(1);
    setScaledDrawBright(0.8,1.0,1.0);
    drawFieldGraph(0,0,sceneGraphs[0],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground2Variant()
{
    drawFieldGraph(0,0,sceneGraphs[1],0);
}

void drawBossBackground2Default()
{
    setScaledDrawBright(0.8,0.2,0.5);
    drawFieldGraph(0,0,sceneGraphs[2],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground7Sub3()
{
    setScaledDrawBright(0.4,0.2,0.3);
    drawFieldGraph(0,0,sceneGraphs[2],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawStageBackground3()
{
    drawFieldGraph(0,(int)backgroundValues[0],sceneGraphs[0],0);
}

void drawBossBackground5Default()
{
    setScaledDrawBright(0.3,0.3,0.3);
    drawFieldGraph(-160,-80,sceneGraphs[3],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground7Sub6()
{
    SetDrawBlendMode(2,76);
    drawFieldGraph(-160,-80,sceneGraphs[3],0);
    SetDrawBlendMode(0,255);
}

void drawBossBackground6Variant()
{
    setScaledDrawBright(0.3,0.3,0.3);
    drawFieldGraph(-160,-80,sceneGraphs[4],0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground7Sub7()
{
    SetDrawBlendMode(2,255);
    setScaledDrawBright(backgroundValues[7],backgroundValues[8],backgroundValues[9]);
    drawFieldGraph((int)backgroundValues[2],(int)backgroundValues[3],sceneGraphs[3],0);
    setScaledDrawBright(1.0,1.0,1.0);
    SetDrawBlendMode(0,255);
}

void updateScenery()
{
    switch(sceneMode) {
    case 0:
        backgroundValues[0]+=2.5;
        backgroundValues[1]+=2.5;
        if(backgroundValues[0]>=648.0) backgroundValues[0]-=848.0;
        if(backgroundValues[1]>=648.0) backgroundValues[1]-=848.0;
        break;
    case 1:
        backgroundValues[0]+=0.02;
        switch(backgroundCounters[0]) {
        case 1:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=2; backgroundCounters[1]=1920;
                DeleteGraph(sceneGraphs[2],0);
            }
            break;
        case 2:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=3; backgroundCounters[1]=255;
                SeekMovieToGraph(sceneGraphs[4],0);
                PlayMovieToGraph(sceneGraphs[4],1,0);
            }
            break;
        case 3:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=4; backgroundCounters[1]=1920;
                PauseMovieToGraph(sceneGraphs[3],0);
            }
            break;
        case 4:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=5; backgroundCounters[1]=255;
                SeekMovieToGraph(sceneGraphs[3],0);
                PlayMovieToGraph(sceneGraphs[3],1,0);
            }
            break;
        case 5:
            if(--backgroundCounters[1]==0) {
                backgroundCounters[0]=2; backgroundCounters[1]=1920;
                PauseMovieToGraph(sceneGraphs[4],0);
            }
            break;
        }
        break;
    case 3:
        if(bossState.specialCounter==2) {
            backgroundValues[1]+=0.0065;
            backgroundValues[2]=sin(backgroundValues[1])*192.0;
        } else if(subMode==0 && sceneFrame>=450 && sceneFrame<=949) {
            backgroundValues[0]-=(sceneFrame-450)/2500.0;
        } else if(sceneFrame>=950 && backgroundValues[0]>-1552.0) {
            backgroundValues[0]-=0.2;
        }
        break;
    case 4:
        setFieldViewport(backgroundValues[5],backgroundValues[6]);
        break;
    case 5:
        if(bossState.specialCounter==2) {
            if(sceneProgress==1) {
                backgroundValues[5]+=0.0065;
                backgroundValues[6]=sin(backgroundValues[5])*192.0;
            }
        } else {
            approachValue(&backgroundValues[0],192.0-(player.x-192.0)*1.2,40.0);
            approachValue(&backgroundValues[1],backgroundValues[0],40.0);
            approachValue(&backgroundValues[2],backgroundValues[4]-(player.y-224.0)*0.02,40.0);
            approachValue(&backgroundValues[3],backgroundValues[2],40.0);
            setFieldViewport(backgroundValues[1],backgroundValues[3]);
        }
        break;
    case 6:
        if(bossState.specialCounter==2) {
            backgroundValues[4]-=0.002;
            backgroundValues[2]=cos(backgroundValues[4])*500.0+192.0-1075.0;
            backgroundValues[3]=sin(backgroundValues[4])*500.0+224.0-1075.0;
        } else if(subMode<=1 && sceneProgress<=3) {
            if(backgroundValues[0]<768.0) backgroundValues[0]+=1.2;
            else {
                backgroundValues[0]-=1536.0;
                backgroundCounters[0]=-nextSequenceValue(300);
            }
            if(backgroundValues[1]<768.0) backgroundValues[1]+=1.2;
            else {
                backgroundValues[1]-=1536.0;
                backgroundCounters[1]=-nextSequenceValue(300);
            }
            if(--backgroundCounters[2]==0) {
                backgroundCounters[2]=60;
                int color;
                do { color=nextSequenceValue(5); } while(color==backgroundCounters[3]);
                backgroundCounters[3]=color;
            }
        } else {
            backgroundValues[5]+=0.0039;
            backgroundValues[6]+=0.0055;
            double angle, radius, distance;
            radius=sin(backgroundValues[5])*40.0+50.0;
            distance=sqrt((player.x-192.0)*(player.x-192.0)+(player.y-224.0)*(player.y-224.0))*0.2;
            angle=atan2(224.0-player.y,192.0-player.x);
            setFieldViewport(cos(angle)*distance+192.0+cos(backgroundValues[6])*radius,
                             sin(angle)*distance+224.0+sin(backgroundValues[6])*radius);
        }
        break;
    case 7:
        switch(subMode) {
        case 0:
            backgroundValues[0]+=2.5;
            backgroundValues[1]+=2.5;
            if(backgroundValues[0]>=648.0) backgroundValues[0]-=848.0;
            if(backgroundValues[1]>=648.0) backgroundValues[1]-=848.0;
            break;
        case 1: backgroundValues[0]+=0.02; break;
        case 4:
            backgroundValues[1]+=0.0065;
            backgroundValues[2]=sin(backgroundValues[1])*192.0;
            break;
        case 7:
            backgroundValues[4]-=0.002;
            backgroundValues[2]=cos(backgroundValues[4])*500.0+192.0-1075.0;
            backgroundValues[3]=sin(backgroundValues[4])*500.0+224.0-1075.0;
            break;
        }
        break;
    }
}

void loadSceneGraphics(int scene)
{
    int graph;
    for (int i = 0; i <= 7; i++)
        DeleteGraph(sceneGraphs[i], 0);
    switch (scene) {
    case -1:
        sceneGraphs[0] = LoadGraph("dat/img/back/back000.jpg",0);
        sceneGraphs[1] = LoadGraph("dat/img/back/back001.png",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back002.png",0);
        break;
    case 0:
        backgroundValues[0] = -200.0;
        backgroundValues[1] = 224.0;
        sceneGraphs[0] = LoadGraph("dat/img/back/back100.wmv",0);
        sceneGraphs[1] = LoadGraph("dat/img/back/back110.jpg",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back111.png",0);
        sceneGraphs[3] = LoadGraph("dat/img/back/back112.png",0);
        break;
    case 1:
        sceneGraphs[0] = LoadGraph("dat/img/back/back210.jpg",0);
        sceneGraphs[1] = LoadGraph("dat/img/back/back211.png",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back200.wmv",0);
        sceneGraphs[3] = LoadGraph("dat/img/back/back201.wmv",0);
        sceneGraphs[4] = LoadGraph("dat/img/back/back201.wmv",0);
        break;
    case 2:
        sceneGraphs[0] = LoadGraph("dat/img/back/back300.wmv",0);
        sceneGraphs[1] = LoadGraph("dat/img/back/back310.jpg",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back311.png",0);
        break;
    case 3:
        sceneGraphs[0] = LoadGraph("dat/img/back/back400.jpg",0);
        sceneGraphs[1] = LoadGraph("dat/img/back/back410.jpg",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back411.jpg",0);
        backgroundValues[0] = 0.0;
        backgroundValues[1] = 0.0;
        backgroundValues[2] = sin(backgroundValues[1]) * 192.0;
        break;
    case 4:
        backgroundPanelCount = 0;
        graph = LoadGraph("dat/img/back/back500.jpg",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,124,40,1);
        graph = LoadGraph("dat/img/back/back501.jpg",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,324,40,1);
        graph = LoadGraph("dat/img/back/back502.jpg",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,524,40,1);
        graph = LoadGraph("dat/img/back/back500.jpg",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,124,440,1);
        graph = LoadGraph("dat/img/back/back501.jpg",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,324,440,1);
        graph = LoadGraph("dat/img/back/back502.jpg",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,600,-500,-700,524,440,1);
        graph = LoadGraph("dat/img/back/back503.jpg",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,24,340,1);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,24,140,1);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,624,340,1);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,1,800,600,-500,-700,624,140,1);
        backgroundValues[0] = 0.0;
        backgroundValues[1] = 0.0;
        backgroundValues[2] = 0.0;
        backgroundValues[3] = 0.0;
        backgroundValues[4] = sin(backgroundValues[2]) * 60.0;
        backgroundValues[5] = cos(backgroundValues[0]) * backgroundValues[4] + 192.0;
        backgroundValues[6] = sin(backgroundValues[0]) * backgroundValues[4] + 224.0;
        backgroundValues[10] = 1.0;
        backgroundValues[11] = 1.0;
        backgroundValues[12] = 1.0;
        sceneGraphs[0] = LoadGraph("dat/img/back/back510.jpg",0);
        sceneGraphs[1] = LoadGraph("dat/img/back/back002.png",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp",0);
        break;
    case 5:
        backgroundPanelCount = 0;
        graph = LoadGraph("dat/img/back/back600.png",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,324,-40,3);
        graph = LoadGraph("dat/img/back/back601.png",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,-476,-40,3);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,-276,-40,3);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,-76,-40,3);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,124,-40,3);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,524,-40,3);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,724,-40,3);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,924,-40,3);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,2,800,500,-500,-700,1124,-40,3);
        backgroundValues[0] = 192.0 - (player.x - 192.0) * 1.2;
        backgroundValues[1] = backgroundValues[0];
        backgroundValues[4] = -150.0;
        backgroundValues[2] = backgroundValues[4] - (player.y - 224.0) * 0.02;
        backgroundValues[3] = backgroundValues[2];
        sceneGraphs[1] = LoadGraph("dat/img/back/back002.png",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp",0);
        sceneGraphs[3] = LoadGraph("dat/img/back/back610.jpg",0);
        sceneGraphs[4] = LoadGraph("dat/img/back/back510.jpg",0);
        sceneGraphs[5] = LoadGraph("dat/img/back/back410.jpg",0);
        sceneGraphs[6] = LoadGraph("dat/img/back/back411.jpg",0);
        backgroundValues[1] = 0.0;
        backgroundValues[2] = sin(backgroundValues[1]) * 192.0;
        break;
    case 6:
        sceneGraphs[0] = LoadGraph("dat/img/back/back700.png",0);
        sceneGraphs[5] = LoadGraph("dat/img/back/back700.png",0);
        backgroundValues[0] = 0.0;
        backgroundValues[1] = -768.0;
        backgroundCounters[0] = -nextSequenceValue(300);
        backgroundCounters[1] = -nextSequenceValue(300);
        backgroundCounters[2] = 60;
        backgroundCounters[3] = nextSequenceValue(5);
        sceneGraphs[4] = LoadGraph("dat/img/back/back610.jpg",0);
        if (playerCharacter == 0) {
            sceneGraphs[3] = LoadGraph("dat/img/back/back710.png",0);
            backgroundValues[7] = 0.3;
            backgroundValues[8] = 0.3;
            backgroundValues[9] = 0.3;
        } else if (playerCharacter == 1) {
            sceneGraphs[3] = LoadGraph("dat/img/back/back712.png",0);
            backgroundValues[7] = 0.7;
            backgroundValues[8] = 0.7;
            backgroundValues[9] = 0.7;
        } else {
            sceneGraphs[3] = LoadGraph("dat/img/back/back711.png",0);
            backgroundValues[7] = 0.5;
            backgroundValues[8] = 0.5;
            backgroundValues[9] = 0.5;
        }
        backgroundValues[4] = GetRand(6283) * 0.001;
        backgroundValues[2] = cos(backgroundValues[4]) * 500.0 + 192.0 - 1075.0;
        backgroundValues[3] = sin(backgroundValues[4]) * 500.0 + 224.0 - 1075.0;
        sceneGraphs[1] = LoadGraph("dat/img/back/back002.png",0);
        sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp",0);
        backgroundPanelCount = 0;
        graph = LoadGraph("dat/img/back/back701.bmp",0);
        addBackgroundPanel(graph,512,0,0,512,512,100,100,0,200,0,-200,-400,324,234,8);
        backgroundValues[5] = 0.0;
        backgroundValues[6] = 0.0;
        break;
    case 7:
        switch (subMode) {
        case 0:
            backgroundValues[0] = -200.0;
            backgroundValues[1] = 224.0;
            sceneGraphs[1] = LoadGraph("dat/img/back/back110.jpg",0);
            sceneGraphs[2] = LoadGraph("dat/img/back/back111.png",0);
            sceneGraphs[3] = LoadGraph("dat/img/back/back112.png",0);
            break;
        case 1:
            backgroundValues[0] = 0.0;
            sceneGraphs[0] = LoadGraph("dat/img/back/back210.jpg",0);
            sceneGraphs[1] = LoadGraph("dat/img/back/back211.png",0);
            break;
        case 2:
            sceneGraphs[1] = LoadGraph("dat/img/back/back310.jpg",0);
            break;
        case 3:
            sceneGraphs[2] = LoadGraph("dat/img/back/back311.png",0);
            break;
        case 4:
            sceneGraphs[1] = LoadGraph("dat/img/back/back410.jpg",0);
            sceneGraphs[2] = LoadGraph("dat/img/back/back411.jpg",0);
            break;
        case 5:
            sceneGraphs[0] = LoadGraph("dat/img/back/back510.jpg",0);
            sceneGraphs[1] = LoadGraph("dat/img/back/back002.png",0);
            sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp",0);
            if (playerCharacter == 0) {
                backgroundValues[10] = 0.4;
                backgroundValues[11] = 0.1;
                backgroundValues[12] = 0.1;
            } else if (playerCharacter == 1) {
                backgroundValues[10] = 0.1;
                backgroundValues[11] = 0.1;
                backgroundValues[12] = 0.4;
            } else {
                backgroundValues[10] = 0.1;
                backgroundValues[11] = 0.4;
                backgroundValues[12] = 0.1;
            }
            break;
        case 6:
            sceneGraphs[3] = LoadGraph("dat/img/back/back610.jpg",0);
            break;
        case 7:
            if (playerCharacter == 0) {
                sceneGraphs[3] = LoadGraph("dat/img/back/back710.png",0);
                backgroundValues[7] = 0.15;
                backgroundValues[8] = 0.15;
                backgroundValues[9] = 0.15;
            } else if (playerCharacter == 1) {
                sceneGraphs[3] = LoadGraph("dat/img/back/back712.png",0);
                backgroundValues[7] = 0.3;
                backgroundValues[8] = 0.3;
                backgroundValues[9] = 0.3;
            } else {
                sceneGraphs[3] = LoadGraph("dat/img/back/back711.png",0);
                backgroundValues[7] = 0.15;
                backgroundValues[8] = 0.15;
                backgroundValues[9] = 0.15;
            }
            sceneGraphs[1] = LoadGraph("dat/img/back/back002.png",0);
            sceneGraphs[2] = LoadGraph("dat/img/back/back520.bmp",0);
            backgroundValues[4] = GetRand(6283) * 0.001;
            backgroundValues[2] = cos(backgroundValues[4]) * 500.0 + 192.0 - 1075.0;
            backgroundValues[3] = sin(backgroundValues[4]) * 500.0 + 224.0 - 1075.0;
            break;
        }
        break;
    }
}

void drawBossBackground0()
{
    setScaledDrawBright(0.02,0.1,0.0);
    drawFieldGraph(0,0,sceneGraphs[1],1);
    double rate=backgroundValues[0]<=0.0?0.0:backgroundValues[0]/648.0;
    setScaledDrawBright(rate*0.55,0.3,0.1-rate*0.1);
    drawFieldRotaGraph(192.0,backgroundValues[0],1.0,0.0,sceneGraphs[2],1,0);
    rate=backgroundValues[1]<=0.0?0.0:backgroundValues[1]/648.0;
    setScaledDrawBright(rate*0.55,0.3,0.1-rate*0.1);
    drawFieldRotaGraph(192.0,backgroundValues[1],1.0,0.0,sceneGraphs[3],1,0);
    SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
}

void drawBossBackground1()
{
    setScaledDrawBright(0.1,0.1,0.5);
    drawFieldGraph(0,0,sceneGraphs[0],1);
    setScaledDrawBright(1.0,1.0,1.0);
    SetDrawBlendMode(2,255);
    drawFieldRotaGraph(192.0,224.0,1.2,backgroundValues[0],sceneGraphs[1],1,0);
    SetDrawBlendMode(0,255);
    SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
}

void drawBossBackground3()
{
    SetDrawBlendMode(2,64);
    drawFieldRotaGraph(192.0+backgroundValues[2],224.0,1.024,0.0,sceneGraphs[1],0,0);
    drawFieldRotaGraph(192.0-backgroundValues[2],224.0,1.024,0.0,sceneGraphs[2],0,0);
    SetDrawBlendMode(0,255);
}

void drawBossBackground4()
{
    setScaledDrawBright(backgroundValues[10],backgroundValues[11],backgroundValues[12]);
    drawFieldRotaGraph(192.0,224.0,1.0,0.0,sceneGraphs[0],0,0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground5First()
{
    SetDrawBlendMode(2,64);
    drawFieldRotaGraph(192.0+backgroundValues[6],224.0,1.024,0.0,sceneGraphs[5],0,0);
    drawFieldRotaGraph(192.0-backgroundValues[6],224.0,1.024,0.0,sceneGraphs[6],0,0);
    SetDrawBlendMode(0,255);
}

void drawBossBackground5Later()
{
    setScaledDrawBright(0.5,0.5,0.5);
    drawFieldRotaGraph(192.0,224.0,1.0,0.0,sceneGraphs[4],0,0);
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground6Phase17()
{
    setScaledDrawBright(backgroundValues[7],backgroundValues[8],backgroundValues[9]);
    if(playerCharacter==2) {
        drawFieldRotaGraph(192.0,144.0,12.0,-sceneFrame*0.0033,bulletGraphs[18][0],1,0);
        drawFieldRotaGraph(192.0,304.0,12.0,-sceneFrame*0.006,bulletGraphs[18][0],1,0);
        drawFieldRotaGraph(232.0,224.0,12.0,sceneFrame*0.005,bulletGraphs[18][0],1,0);
        drawFieldRotaGraph(152.0,224.0,12.0,sceneFrame*0.008,bulletGraphs[18][0],1,0);
    } else {
        drawFieldRotaGraph(192.0,224.0,6.0,-sceneFrame*0.0033,bulletGraphs[18][0],1,0);
        drawFieldRotaGraph(192.0,224.0,4.0,sceneFrame*0.005,bulletGraphs[18][0],1,0);
    }
    setScaledDrawBright(1.0,1.0,1.0);
}

void drawBossBackground6Default()
{
    SetDrawBlendMode(1,32);
    drawFieldGraph((int)backgroundValues[2],(int)backgroundValues[3],sceneGraphs[3],0);
    if(sceneProgress!=16)
        drawFieldRotaGraph(157.0,174.0,1.0,0.0,bossPortraitGraphs[7][0],1,0);
    SetDrawBlendMode(0,255);
}

void drawBackgroundOverlay()
{
    SetDrawBlendMode(2,255);
    if(bossState.effectMode!=0) {
        drawFieldRotaGraph(bossState.effectX,bossState.effectY,bossState.effectScale,sceneFrame*0.5,bossColorGraphs[1],1,0);
        drawFieldRotaGraph(bossState.effectX,bossState.effectY,bossState.effectScale,sceneFrame*0.5,bossColorGraphs[1],1,0);
    }
    if(bossState.introMode==2) {
        if(bossState.introVariant==0)
            drawFieldRotaGraph(enemies[bossState.specialIndex].x,enemies[bossState.specialIndex].y,1.0+sin(bossState.introAngle)*0.14,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
        else {
            for(int i=2;i<=4;i++) {
                if(enemies[scratchCounters[i]].active==1)
                    drawFieldRotaGraph(enemies[scratchCounters[i]].x,enemies[scratchCounters[i]].y,1.0+sin(bossState.introAngle)*0.14,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
            }
        }
    } else if(bossState.introMode==1) {
        if(bossState.introVariant==0)
            drawFieldRotaGraph(enemies[bossState.specialIndex].x,enemies[bossState.specialIndex].y,bossState.introPercent*0.01+0.0014*bossState.introPercent,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
        else {
            drawFieldRotaGraph(enemies[scratchCounters[2]].x,enemies[scratchCounters[2]].y,bossState.introPercent*0.01+0.0014*bossState.introPercent,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
            drawFieldRotaGraph(enemies[scratchCounters[3]].x,enemies[scratchCounters[3]].y,bossState.introPercent*0.01+0.0014*bossState.introPercent,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
            drawFieldRotaGraph(enemies[scratchCounters[4]].x,enemies[scratchCounters[4]].y,bossState.introPercent*0.01+0.0014*bossState.introPercent,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
        }
    } else if(bossState.introMode==4) {
        drawFieldRotaGraph(scratchValues[0],scratchValues[1],1.0+sin(bossState.introAngle)*0.14,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
    } else if(bossState.introMode==3) {
        drawFieldRotaGraph(enemies[bossState.specialIndex].x,enemies[bossState.specialIndex].y,bossState.introPercent*0.01+0.0014*bossState.introPercent,degreesToRadians(bossState.introOffset),bossColorGraphs[0],1,0);
    }
    SetDrawBlendMode(0,255);
}

void drawStageBackground4()
{
    drawBackgroundPanels();
}

void drawStageBackground5()
{
    drawBackgroundPanels();
}

void drawStageBackground6()
{
    if(subMode<=1 && sceneProgress<=3) {
        switch(backgroundCounters[3]) {
        case 0: setScaledDrawBright(1.0,0.2,0.2); break;
        case 1: setScaledDrawBright(1.0,1.0,0.0); break;
        case 2: setScaledDrawBright(0.2,1.0,0.2); break;
        case 3: setScaledDrawBright(0.0,1.0,1.0); break;
        case 4: setScaledDrawBright(0.2,0.2,1.0); break;
        case 5: setScaledDrawBright(1.0,0.0,1.0); break;
        }
        drawFieldGraph(backgroundCounters[0],(int)backgroundValues[0],sceneGraphs[0],0);
        drawFieldGraph(backgroundCounters[1],(int)backgroundValues[1],sceneGraphs[5],0);
        setScaledDrawBright(1.0,1.0,1.0);
    } else drawBackgroundPanels();
}

void drawScenery()
{
    if(saveData.showBackground!=0)
    {
        SetDrawArea((int)shakeState.screenOffsetX+32,(int)shakeState.screenOffsetY+16,(int)shakeState.screenOffsetX+416,(int)shakeState.screenOffsetY+464);
        if(bossState.specialCounter==2 || sceneMode==7)
        {
            switch(sceneMode)
            {
            case 0: drawBossBackground0();break;
            case 1: drawBossBackground1();break;
            case 2:
                if(subMode==1) drawBossBackground2Variant();
                else drawBossBackground2Default();
                break;
            case 3: drawBossBackground3();break;
            case 4: drawBossBackground4();break;
            case 5:
                if(subMode==1)
                {
                    if(sceneProgress==1) drawBossBackground5First();
                    else drawBossBackground5Later();
                }
                else drawBossBackground5Default();
                break;
            case 6:
                if(subMode==1) drawBossBackground6Variant();
                else if(sceneProgress==17) drawBossBackground6Phase17();
                else drawBossBackground6Default();
                break;
            case 7:
                switch(subMode)
                {
                case 0: drawBossBackground0();break;
                case 1: drawBossBackground1();break;
                case 2: drawBossBackground2Variant();break;
                case 3: drawBossBackground7Sub3();break;
                case 4: drawBossBackground3();break;
                case 5: drawBossBackground4();break;
                case 6: drawBossBackground7Sub6();break;
                case 7: drawBossBackground7Sub7();break;
                }
                break;
            }
        }
        else
        {
            switch(sceneMode)
            {
            case 0: drawStageBackground0();break;
            case 1: drawStageBackground1();break;
            case 2: drawStageBackground2();break;
            case 3: drawStageBackground3();break;
            case 4: drawStageBackground4();break;
            case 5: drawStageBackground5();break;
            case 6: drawStageBackground6();break;
            }
        }
        SetDrawArea(0,0,640,480);
    }
    if(suppressMusicBanner==0) updateBossEffects();
    drawBackgroundOverlay();
}

