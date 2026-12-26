#include "../shared_state.h"
#include "../all_bindings.h"

void activateBomb()
{
    player.bombs--;
    player.state=0;
    player.bombTimer=bombDuration[playerCharacter*3+playerShot];
    player.bombNameX=-384.0;
    player.bombNameY=128.0;
    bossState.phaseBomb=1;
    switch(playerCharacter*10+playerShot) {
    case 0:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].x=player.x;
        bombEffects[0].y=player.y;
        bombEffects[0].scaleOrAngle=0.0;
        bombEffects[0].radiusOrScale=0.1;
        bombEffects[0].unknown48=0.0;
        bombEffects[0].brightnessGreen=14.0;
        bombEffects[0].alpha=255.0;
        bombEffects[0].angle=sin(bombEffects[0].unknown48)*bombEffects[0].brightnessGreen;
        break;
    case 1:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].centerX=player.x;
        bombEffects[0].centerY=player.y;
        bombEffects[0].scaleOrAngle=3.1415926535898/4.0;
        bombEffects[0].radiusOrScale=128.0;
        bombEffects[0].unknown48=10.0;
        bombEffects[0].brightnessGreen=0.0;
        bombEffects[0].alpha=10.0;
        bombEffects[0].angle=0.18;
        bombEffects[0].commonScale=1.0;
        break;
    case 2:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].x=player.x;
        bombEffects[0].y=player.y;
        bombEffects[0].scaleOrAngle=0.0;
        bombEffects[0].radiusOrScale=0.0;
        break;
    case 10:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].scaleOrAngle=0.0;
        bombEffects[1].scaleOrAngle=2.0;
        bombEffects[0].unknown48=0.0;
        bombEffects[0].brightnessGreen=0.0;
        bombEffects[0].alpha=0.0;
        bombEffects[0].angle=0.0;
        break;
    case 11:
        player.invulnerabilityTimer=player.bombTimer+60;
        setMovementScale(0.1);
        startScreenShake(4,bombDuration[4]);
        break;
    case 12:
        player.invulnerabilityTimer=player.bombTimer+60;
        setMovementScale(0.3);
        startScreenShake(4,bombDuration[5]);
        break;
    case 20:
        player.invulnerabilityTimer=player.bombTimer+60;
        setMovementScale(0.3);
        startScreenShake(4,bombDuration[6]);
        break;
    case 21:
        player.invulnerabilityTimer=player.bombTimer+20;
        break;
    case 22:
        player.invulnerabilityTimer=player.bombTimer+20;
        bombEffects[0].x=player.x;
        bombEffects[0].y=player.y;
        bombEffects[0].scaleOrAngle=0.0;
        bombEffects[0].radiusOrScale=0.0;
        bombEffects[0].stripeColumn=32;
        break;
    }
}

void updateBomb()
{
    int i,j;
    if(player.bombs!=0 && (player.state==0 || player.state==1 || (player.state==2 && player.stateFrame>=40)) &&
       player.bombTimer==0 && CheckStatePadOrKey(configpad.bomb)==1 && dialogue.lineStep==0)
        activateBomb();
    if(player.bombTimer==0) return;
    if(bossState.phaseDuration-bossState.phaseSeconds>bossState.damageDelay)
        bossState.phaseBomb=1;
    if(player.bombTimer>=30) {
        if(player.bombNameY<428.0) {
            if(player.bombNameX<0.0)
                approachValue(&player.bombNameX,1.0,12.0);
            else
                approachValue(&player.bombNameY,429.0,12.0);
        }
    } else {
        approachValue(&player.bombNameX,-384.0,20.0);
    }
    if(player.bombTimer>bombDuration[playerCharacter*3+playerShot]-32)
        drawBrightness=(player.bombTimer-(bombDuration[playerCharacter*3+playerShot]-32))*6+63;
    else if(player.bombTimer<32)
        drawBrightness=(32-player.bombTimer)*6+63;
    switch(playerCharacter*10+playerShot) {
        double y,x;
    case 0:
        if(player.bombTimer<=40) {
            bombEffects[0].brightnessGreen*=0.707;
            bombEffects[0].alpha-=6.2;
        } else {
            bombEffects[0].scaleOrAngle+=bombEffects[0].radiusOrScale;
            bombEffects[0].radiusOrScale*=0.96;
            bombEffects[0].unknown48+=0.043;
        }
        bombEffects[0].angle=sin(bombEffects[0].unknown48)*bombEffects[0].brightnessGreen;
        break;
    case 1: {
        double angle,rad,theta;
        if(player.bombTimer<=bombDuration[1]-10) {
            bombEffects[0].angle+=0.0001;
            if(player.bombTimer<=19) bombEffects[0].commonScale-=0.05;
        }
        for(j=0;j<80;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                angle=atan2(enemies[j].y-bombEffects[0].centerY,enemies[j].x-bombEffects[0].centerX);
                bombEffects[0].centerX+=cos(angle)*bombEffects[0].alpha;
                bombEffects[0].centerY+=sin(angle)*bombEffects[0].alpha;
                break;
            }
        }
        for(i=0;i<=7;i++) {
            theta=i*3.1415926535898/4.0+bombEffects[0].scaleOrAngle;
            rad=sin(bombEffects[0].brightnessGreen)*bombEffects[0].radiusOrScale;
            bombEffects[i].x=cos(theta)*rad+bombEffects[0].centerX;
            bombEffects[i].y=sin(theta)*rad+bombEffects[0].centerY;
        }
        bombEffects[0].scaleOrAngle+=bombEffects[0].angle;
        bombEffects[0].brightnessGreen+=0.05;
        break;
    }
    case 2:
        bombEffects[0].y-=2.0;
        bombEffects[0].scaleOrAngle-=0.07;
        if(player.bombTimer>=bombDuration[2]-20)
            bombEffects[0].radiusOrScale+=0.05;
        else if(player.bombTimer<=19)
            bombEffects[0].radiusOrScale-=0.05;
        break;
    case 10:
        if(player.bombTimer>=bombDuration[3]-19)
            bombEffects[0].unknown48+=12.75;
        else if(player.bombTimer<=19)
            bombEffects[0].unknown48-=12.75;
        x=cos(bombEffects[0].brightnessGreen)*128.0;
        y=sin(bombEffects[0].brightnessGreen)*128.0;
        bombEffects[0].x=player.x+x;
        bombEffects[0].y=player.y+y;
        bombEffects[1].x=player.x-x;
        bombEffects[1].y=player.y-y;
        bombEffects[0].brightnessGreen-=0.1;
        bombEffects[0].scaleOrAngle+=0.00714;
        bombEffects[1].scaleOrAngle-=0.00714;
        break;
    case 11:
        for(i=0;i<30;i++) {
            if(bombEffects[i].active==1) {
                bombEffects[i].y-=32.0;
                bombEffects[i].scaleOrAngle+=bombEffects[i].radiusOrScale;
                bombEffects[i].radiusOrScale*=0.6;
                if(bombEffects[i].y< -256.0) bombEffects[i].active=0;
            }
        }
        if(player.bombTimer>=20) {
            for(i=0;i<30;i++) {
                if(bombEffects[i].active==0) {
                    bombEffects[i].active=1;
                    bombEffects[i].x=player.x;
                    bombEffects[i].y=player.y;
                    bombEffects[i].scaleOrAngle=0.6;
                    bombEffects[i].radiusOrScale=0.4;
                    break;
                }
            }
        }
        break;
    case 12:
        bombEffects[0].stripeColumn=(int)floor((player.x+32.0)/64.0);
        bombEffects[0].stripeRow=(int)floor(player.y/64.0);
        break;
    case 20:
        for(i=0;i<30;i++) {
            if(bombEffects[i].active==1) {
                bombEffects[i].x+=bombEffects[i].radiusOrScale;
                bombEffects[i].y+=bombEffects[i].unknown48;
                if(bombEffects[i].x< -32.0) bombEffects[i].active=0;
            }
        }
        if(player.bombTimer>=40) {
            for(i=0;i<30;i++) {
                if(bombEffects[i].active==0) {
                    bombEffects[i].active=1;
                    bombEffects[i].x=416.0;
                    y=nextSequenceValue(128.0)-64.0;
                    bombEffects[i].y=player.y+y;
                    bombEffects[i].scaleOrAngle=sin(player.bombTimer*0.1)*0.2+3.1415926535898;
                    bombEffects[i].radiusOrScale=cos(bombEffects[i].scaleOrAngle)*16.0;
                    bombEffects[i].unknown48=sin(bombEffects[i].scaleOrAngle)*16.0;
                    bombEffects[i].brightnessGreen=255.0-fabs(y)*3.0;
                    break;
                }
            }
        }
        break;
    case 21:
        for(i=0;i<30;i++) {
            if(bombEffects[i].active==1) {
                bombEffects[i].y+=bombEffects[i].scaleOrAngle;
                if(bombEffects[i].y< -90.0) bombEffects[i].active=0;
            }
        }
        if(player.bombTimer>=20 && player.bombTimer%4!=0) {
            for(i=0;i<30;i++) {
                if(bombEffects[i].active==0) {
                    bombEffects[i].active=1;
                    bombEffects[i].x=nextSequenceValue(400.0)+(-8.0);
                    bombEffects[i].y=538.0;
                    bombEffects[i].scaleOrAngle=(player.bombTimer-bombDuration[7])*0.07-17.0;
                    bombEffects[i].radiusOrScale=90.0;
                    break;
                }
            }
        }
        break;
    case 22:
        if(player.bombTimer>=bombDuration[8]-99) {
            bombEffects[0].scaleOrAngle+=bombEffects[0].radiusOrScale;
            bombEffects[0].radiusOrScale+=0.00015;
        } else if(player.bombTimer>=bombDuration[8]-119) {
            bombEffects[0].scaleOrAngle*=1.147;
            if(player.bombTimer==bombDuration[8]-100)
                startScreenShake(4,player.bombTimer);
        } else if(player.bombTimer<=20) {
            bombEffects[0].scaleOrAngle*=0.85;
            if(player.bombTimer==20) bombEffects[0].stripeColumn=16;
        } else if(player.bombTimer==bombDuration[8]-120) {
            bombEffects[0].stripeColumn=20;
        }
        break;
    }
}

void processBombHits()
{
    int i, j, k;
    if(player.bombTimer==0) return;
    switch(playerCharacter*10+playerShot) {
        int x, y;
        double theta, rad;
        Point center, corners[4];
        int columnDamage[7], rowDamage[7];
    case 0:
        for(i=0;i<=3;i++) {
            theta=i*3.1415926535898/2.0+bombEffects[0].angle+3.1415926535898/4.0;
            rad=bombEffects[0].scaleOrAngle*50.0*sqrt(2.0);
            corners[i].x=cos(theta)*rad+bombEffects[0].x;
            corners[i].y=sin(theta)*rad+bombEffects[0].y;
        }
        for(j=0;j<80;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                center.x=enemies[j].x;
                center.y=enemies[j].y;
                if(circleIntersectsQuad(corners,center,enemyCollisionExtent(enemies[j].kind)*0.5))
                    damageEnemy(j,24);
            }
        }
        for(k=0;k<3000;k++) {
            if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                center.x=bullets[k].x;
                center.y=bullets[k].y;
                if(circleIntersectsQuad(corners,center,0.0))
                    clearProjectile(k,0);
            }
        }
        break;
    case 1:
        for(i=0;i<=7;i++) {
            for(j=0;j<80;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].commonScale*32.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                        damageEnemy(j,20);
                }
            }
            for(k=0;k<3000;k++) {
                if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].commonScale*32.0)
                        clearProjectile(k,0);
                }
            }
        }
        break;
    case 2:
        for(j=0;j<80;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                double dx=bombEffects[0].x-enemies[j].x;
                double dy=bombEffects[0].y-enemies[j].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].radiusOrScale*128.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                    damageEnemy(j,24);
            }
        }
        for(k=0;k<3000;k++) {
            if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                double dx=bombEffects[0].x-bullets[k].x;
                double dy=bombEffects[0].y-bullets[k].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].radiusOrScale*128.0)
                    clearProjectile(k,0);
            }
        }
        break;
    case 10:
        for(i=0;i<=1;i++) {
            for(j=0;j<80;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].scaleOrAngle*64.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                        damageEnemy(j,48);
                }
            }
            for(k=0;k<3000;k++) {
                if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].scaleOrAngle*64.0)
                        clearProjectile(k,0);
                }
            }
        }
        break;
    case 11:
        for(i=0;i<30;i++) {
            for(j=0;j<80;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j) && bombEffects[i].active==1) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].scaleOrAngle*128.0)
                        damageEnemy(j,2);
                }
            }
            for(k=0;k<3000;k++) {
                if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].scaleOrAngle*128.0)
                        clearProjectile(k,0);
                }
            }
        }
        break;
    case 12:
        for(i=0;i<=6;i++) {
            columnDamage[i]=7-abs(bombEffects[0].stripeColumn-i);
            rowDamage[i]=7-abs(bombEffects[0].stripeRow-i);
        }
        for(j=0;j<80;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                x=(int)floor((enemies[j].x+32.0)/64.0);
                y=(int)floor(enemies[j].y/64.0);
                damageEnemy(j,columnDamage[x]+rowDamage[y]);
            }
        }
        clearAllProjectiles(0);
        break;
    case 20:
        for(i=0;i<30;i++) {
            for(j=0;j<80;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j) && bombEffects[i].active==1) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].scaleOrAngle*16.0)
                        damageEnemy(j,8);
                }
            }
            for(k=0;k<3000;k++) {
                if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].scaleOrAngle*16.0)
                        clearProjectile(k,0);
                }
            }
        }
        break;
    case 21:
        for(i=0;i<30;i++) {
            for(j=0;j<80;j++) {
                if(enemies[j].active==1 && enemyInsidePlayfield(j) && bombEffects[i].active==1) {
                    double dx=bombEffects[i].x-enemies[j].x;
                    double dy=bombEffects[i].y-enemies[j].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].radiusOrScale)
                        damageEnemy(j,12);
                }
            }
            for(k=0;k<3000;k++) {
                if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                    double dx=bombEffects[i].x-bullets[k].x;
                    double dy=bombEffects[i].y-bullets[k].y;
                    double distance=sqrt(dx*dx+dy*dy);
                    if(distance<=bombEffects[i].radiusOrScale)
                        clearProjectile(k,0);
                }
            }
        }
        break;
    case 22:
        for(j=0;j<80;j++) {
            if(enemies[j].active==1 && enemyInsidePlayfield(j)) {
                double dx=bombEffects[0].x-enemies[j].x;
                double dy=bombEffects[0].y-enemies[j].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].scaleOrAngle*100.0+enemyCollisionExtent(enemies[j].kind)*0.5)
                    damageEnemy(j,bombEffects[0].stripeColumn);
            }
        }
        for(k=0;k<3000;k++) {
            if(bullets[k].active==1 && bulletInsidePlayfield(k)) {
                double dx=bombEffects[0].x-bullets[k].x;
                double dy=bombEffects[0].y-bullets[k].y;
                double distance=sqrt(dx*dx+dy*dy);
                if(distance<=bombEffects[0].scaleOrAngle*100.0)
                    clearProjectile(k,0);
            }
        }
        break;
    }
}

void updateBombState()
{
    updateBomb();
}

void drawBombCaption()
{
    if(player.bombTimer==0)return;
    {
        DrawStringToHandle((int)player.bombNameX+33,(int)player.bombNameY+17,player.bombName,GetColor(0,0,0),bombNameFont,0,FALSE);
        DrawStringToHandle((int)player.bombNameX+32,(int)player.bombNameY+16,player.bombName,GetColor(240,240,240),bombNameFont,0,FALSE);
    }
}

void drawBombEffect()
{
    int i;
    double light;
    if(player.bombTimer==0)return;
    {
        switch(playerCharacter*10+playerShot)
        {
        case 0:
            SetDrawBlendMode(DX_BLENDMODE_ADD,(int)bombEffects[0].alpha);
            drawFieldRotaGraph(bombEffects[0].x,bombEffects[0].y,bombEffects[0].scaleOrAngle,bombEffects[0].angle,bombGraphs[0][0],TRUE,FALSE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 1:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<=7;i++)
                drawFieldRotaGraph(bombEffects[i].x,bombEffects[i].y,bombEffects[0].commonScale,0.0,bombGraphs[0][1],TRUE,FALSE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 2:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            drawFieldRotaGraph(bombEffects[0].x,bombEffects[0].y,bombEffects[0].radiusOrScale,bombEffects[0].scaleOrAngle,bombGraphs[0][2],TRUE,FALSE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 10:
            for(i=0;i<=1;i++)
            {
                SetDrawBlendMode(DX_BLENDMODE_ADD,(int)(bombEffects[0].unknown48*0.3));
                drawFieldRotaGraph(bombEffects[i].x,bombEffects[i].y,bombEffects[i].scaleOrAngle*1.4,-player.bombTimer*0.1,bombGraphs[1][0],TRUE,FALSE);
                SetDrawBlendMode(DX_BLENDMODE_ADD,(int)(bombEffects[0].unknown48*0.6));
                drawFieldRotaGraph(bombEffects[i].x,bombEffects[i].y,bombEffects[i].scaleOrAngle,-player.bombTimer*0.1,bombGraphs[1][0],TRUE,FALSE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 11:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<30;i++)
                if(bombEffects[i].active==1)
                    drawFieldRotaGraph(bombEffects[i].x,bombEffects[i].y,bombEffects[i].scaleOrAngle,0.0,bombGraphs[1][1],TRUE,FALSE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 12:
            if(player.bombTimer>bombDuration[5]-25)
                SetDrawBlendMode(DX_BLENDMODE_ADD,(bombDuration[5]-player.bombTimer)*10);
            else if(player.bombTimer<25)
                SetDrawBlendMode(DX_BLENDMODE_ADD,player.bombTimer*10);
            else
                SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<=6;i++)
            {
                light=255-abs(bombEffects[0].stripeColumn-i)*64;
                if(player.bombTimer%6==0) light*=1.5;
                if(light<0.0)light=0.0;
                DrawBox(i*64,16,i*64+64,464,GetColor((int)(light*0.1),(int)(light*0.3),(int)light),TRUE);
                light=255-abs(bombEffects[0].stripeRow-i)*64;
                if(player.bombTimer%6==3) light*=1.5;
                if(light<0.0)light=0.0;
                DrawBox(32,i*64+16,416,i*64+80,GetColor((int)(light*0.3),(int)(light*0.1),(int)light),TRUE);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 20:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<30;i++)
                if(bombEffects[i].active==1)
                {
                    SetDrawBright(32,(int)bombEffects[i].brightnessGreen,32);
                    drawFieldRotaGraph(bombEffects[i].x,bombEffects[i].y,1.0,bombEffects[i].scaleOrAngle,bombGraphs[2][0],TRUE,FALSE);
                }
            SetDrawBright(254,254,254);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 21:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            for(i=0;i<30;i++)
                if(bombEffects[i].active==1)
                    DrawCircle((int)bombEffects[i].x+32,(int)bombEffects[i].y+16,(int)bombEffects[i].radiusOrScale,GetColor(48,221,96),TRUE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        case 22:
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            drawFieldRotaGraph(bombEffects[0].x,bombEffects[0].y,bombEffects[0].scaleOrAngle,player.animationFrame*0.1,bombGraphs[2][2],TRUE,FALSE);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            break;
        }
    }
}

// Present before the duration table in all three releases. Use unknown.
int unreferencedPair[2] = {6};
int bombDuration[9]={320,280,280,280,280,300,360,340,340};
