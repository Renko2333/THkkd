#include <math.h>
#include "../modules/pool-primitives/pool.h"
#include "../shared_state.h"
#include "../all_bindings.h"

extern PlayerAttack moving[80];
extern SmallPlayerAttack small[20];

int findSmallSlot() {
    for (int i = 0; i < 20; i++) {
        if (small[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findVertical56Slot() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findVertical40Slot() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findVertical32Slot() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findAngledSlot() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findDriftingSlot() {
    for (int i = 0; i < 80; i++) {
        if (moving[i].active == 0) {
            return i;
        }
    }
    return -1;
}

int findRisingSlot() {
    for (int i = 0; i < 16; i++) {
        if (moving[i].active == 0) {
            return i;
        }
    }
    return -1;
}

void updateSmallVertical() {
    for (int i = 0; i < 20; i++) {
        if (small[i].active == 1) {
            small[i].y -= 24.0;
            if (small[i].y < -56.0) {
                small[i].active = 0;
            }
        }
    }
}

void updateVertical56() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 1) {
            moving[i].y -= 24.0;
            if (moving[i].y < -56.0) {
                moving[i].active = 0;
            }
        }
    }
}

void updateVertical40() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 1) {
            moving[i].y -= 24.0;
            if (moving[i].y < -40.0) {
                moving[i].active = 0;
            }
        }
    }
}

void updateVertical32() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 1) {
            moving[i].y -= 24.0;
            if (moving[i].y < -32.0) {
                moving[i].active = 0;
            }
        }
    }
}

void updateAngled() {
    for (int i = 0; i < 40; i++) {
        if (moving[i].active == 1) {
            moving[i].x += cos(moving[i].angle) * 24.0;
            moving[i].y += sin(moving[i].angle) * 24.0;
            if (moving[i].y < -48.0 || moving[i].x < -48.0 || moving[i].x > 432.0) {
                moving[i].active = 0;
            }
        }
    }
}

void updateDrifting() {
    for (int i = 0; i < 80; i++) {
        if (moving[i].active == 1) {
            moving[i].x += moving[i].move;
            moving[i].y -= 24.0;
            if (moving[i].y < -46.0) {
                moving[i].active = 0;
            }
        }
    }
}

void updateRising() {
    for (int i = 0; i < 16; i++) {
        if (moving[i].active == 1) {
            moving[i].y -= moving[i].move;
            if (moving[i].count++ <= 7) {
                moving[i].scale += 0.24;
            } else {
                moving[i].scale -= 0.04;
            }
            if (moving[i].scale < 0.04) {
                moving[i].active = 0;
            }
        }
    }
}

void fireSmallShots()
{
    player.shotFrame++;
    if(player.shotFrame%3!=0) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<=1;i++) {
        index=findSmallSlot();
        if(index!=-1) {
            small[index].active=1;
            small[index].x=smallShotX[i]+player.x;
            small[index].y=player.y-36.0;
            small[index].damage=selectCharacter(30-powerLevel*3,30-powerLevel*3,36-powerLevel*4);
        }
    }
    soundRequests[10]=1;
}

void fireVertical56Shots()
{
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<powerLevel;i++) {
        index=findVertical56Slot();
        if(index!=-1) {
            moving[index].active=1;
            moving[index].x=options[i].x;
            moving[index].y=options[i].y-24.0;
            moving[index].damage=6;
        }
    }
    soundRequests[10]=1;
}

void fireVertical40Shots()
{
    if(player.shotFrame%5!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<powerLevel;i++) {
        index=findVertical40Slot();
        if(index!=-1) {
            moving[index].active=1;
            moving[index].angle=player.animationFrame*0.08;
            moving[index].x=options[i].x;
            moving[index].y=options[i].y;
            moving[index].damage=10;
        }
    }
    soundRequests[10]=1;
}

void fireVertical32Shots()
{
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    for(int i=0;i<powerLevel;i++) {
        index=findVertical32Slot();
        if(index!=-1) {
            moving[index].active=1;
            moving[index].x=options[i].x;
            moving[index].y=options[i].y;
            moving[index].damage=6;
        }
    }
    soundRequests[10]=1;
}

void fireAngledShots()
{
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    double direction=3.1415926535898*3.0/2.0+options[0].historyAux[0];
    for(int i=0;i<powerLevel;i++) {
        index=findAngledSlot();
        if(index!=-1) {
            moving[index].active=1;
            moving[index].x=options[i].x;
            moving[index].y=options[i].y;
            moving[index].angle=direction;
            moving[index].move=24.0;
            moving[index].damage=6;
        }
    }
    soundRequests[10]=1;
}

void fireDriftingShots()
{
    if(CheckStatePadOrKey(configpad.slow)==0) return;
    if(player.shotFrame%3!=1) return;
    int powerLevel=(int)floor(player.power*0.01);
    int index;
    double move;
    if(powerLevel>=4) move=-0.36;
    else if(powerLevel==3) move=-0.24;
    else if(powerLevel==2) move=-0.12;
    else move=0.0;
    for(int i=0;i<powerLevel;i++) {
        index=findDriftingSlot();
        if(index!=-1) {
            moving[index].active=1;
            moving[index].x=player.x;
            moving[index].y=player.y-16.0;
            moving[index].move=move;
            move+=0.24;
            moving[index].damage=5;
            moving[index].count=(int)floor((player.shotFrame%180)/60.0);
        }
    }
    soundRequests[10]=1;
}

void fireRisingShots()
{
    if(CheckStatePadOrKey(configpad.slow)) {
        if(player.shotFrame%60!=0) return;
        if(player.power<100) return;
        int index=findRisingSlot();
        if(index!=-1) {
            moving[index].active=1;
            moving[index].x=player.x;
            moving[index].y=player.y;
            moving[index].move=0.0;
            moving[index].damage=player.bombTimer!=0
                ? (int)floor(player.power*0.01)
                : (int)floor(player.power*0.1)+10;
            moving[index].scale=0.16;
            moving[index].count=0;
        }
    } else {
        if(player.shotFrame%12!=0) return;
        int powerLevel=(int)floor(player.power*0.01);
        int i=(int)floor((player.animationFrame%48)/12.0);
        if(i>=powerLevel) return;
        int index=findRisingSlot();
        if(index!=-1) {
            moving[index].active=1;
            moving[index].x=options[i].x;
            moving[index].y=options[i].y;
            moving[index].move=10.0;
            moving[index].damage=3;
            moving[index].scale=0.16;
            moving[index].count=0;
        }
    }
    soundRequests[10]=1;
}

void updateOptionPositions()
{
    int i;
    double radius;
    int numOptions=(int)floor(player.power*0.01);
    switch(playerCharacter*10+playerShot) {
    case 0:
    case 1:
    case 11:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].rate,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondRate,5.0);
                options[i].x=player.x+options[i].currentOffsetX;
                options[i].y=player.y+options[i].currentOffsetY;
            }
        } else {
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].distance,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondDistance,5.0);
                options[i].x=player.x+options[i].currentOffsetX;
                options[i].y=player.y+options[i].currentOffsetY;
            }
        }
        break;
    case 2: {
        double angle;
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                angle=player.animationFrame*0.02+i*3.1415926535898*options[0].distance;
                if(options[i].currentOffsetX>48.0) options[i].currentOffsetX-=1.0;
                if(options[i].currentOffsetY<32.0) options[i].currentOffsetY+=1.0;
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=player.y-fabs(sin(angle))*options[i].currentOffsetY;
            }
        } else {
            for(i=0;i<numOptions;i++) {
                angle=player.animationFrame*0.02+i*3.1415926535898*options[0].distance;
                if(options[i].currentOffsetX<192.0) options[i].currentOffsetX+=1.0;
                if(options[i].currentOffsetY<32.0) options[i].currentOffsetY+=1.0;
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=player.y-fabs(sin(angle))*options[i].currentOffsetY;
            }
        }
        break;
    }
    case 10:
        if(CheckStatePadOrKey(configpad.slow)==0) {
            for(i=0;i<numOptions;i++) {
                if(i==0) {
                    approachValue(&options[i].x,player.x,40.0);
                    approachValue(&options[i].y,player.y+32.0,40.0);
                } else {
                    approachValue(&options[i].x,options[i-1].x,40.0);
                    approachValue(&options[i].y,options[i-1].y+16.0,40.0);
                }
            }
        }
        break;
    case 12:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].rate,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondRate,5.0);
                double angle=3.1415926535898/2.0+options[0].historyAux[0]+options[i].currentOffsetX;
                options[i].x=cos(angle)*options[i].currentOffsetY+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetY+player.y;
            }
        } else {
            if(CheckStatePadOrKey(configpad.down)) {
                if(CheckStatePadOrKey(configpad.left))
                    approachValue(&options[0].historyAux[0],0.6,20.0);
                else if(CheckStatePadOrKey(configpad.right))
                    approachValue(&options[0].historyAux[0],-0.6,20.0);
                else
                    approachValue(&options[0].historyAux[0],0.0,10.0);
            } else {
                if(CheckStatePadOrKey(configpad.left))
                    approachValue(&options[0].historyAux[0],1.2,35.0);
                else if(CheckStatePadOrKey(configpad.right))
                    approachValue(&options[0].historyAux[0],-1.2,35.0);
            }
            for(i=0;i<numOptions;i++) {
                approachValue(&options[i].currentOffsetX,options[i].distance,5.0);
                approachValue(&options[i].currentOffsetY,options[i].secondDistance,5.0);
                double angle=3.1415926535898/2.0+options[0].historyAux[0]+options[i].currentOffsetX;
                options[i].x=cos(angle)*options[i].currentOffsetY+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetY+player.y;
            }
        }
        break;
    case 20:
        options[0].historyAux[0]+=0.018;
        options[0].historyAux[1]+=sin(options[0].historyAux[2])*0.015+0.025;
        options[0].historyAux[2]+=0.01;
        radius=sin(options[0].historyAux[1])*256.0;
        for(i=0;i<=2;i++) {
            double angle=i*3.1415926535898*2.0/3.0+options[0].historyAux[0];
            options[i].x=32.0+player.x+cos(angle)*radius;
            options[i].y=16.0+player.y+sin(angle)*radius;
        }
        break;
    case 21:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++)
                approachValue(&options[i].currentOffsetY,options[i].secondRate,5.0);
        } else {
            for(i=0;i<numOptions;i++)
                approachValue(&options[i].currentOffsetY,options[i].secondDistance,5.0);
        }
        break;
    case 22:
        if(CheckStatePadOrKey(configpad.slow)) {
            for(i=0;i<numOptions;i++) {
                double angle=player.animationFrame*options[i].rate+3.1415926535898/2.0;
                approachValue(&options[i].currentOffsetX,0.0,5.0);
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetX+player.y;
            }
        } else {
            for(i=0;i<numOptions;i++) {
                double angle=player.animationFrame*options[i].rate+3.1415926535898/2.0;
                approachValue(&options[i].currentOffsetX,options[i].distance,5.0);
                options[i].x=cos(angle)*options[i].currentOffsetX+player.x;
                options[i].y=sin(angle)*options[i].currentOffsetX+player.y;
            }
        }
        break;
    }
}

void updateHomingShots()
{
    for(int i=0;i<=3;i++) {
        for(int j=19;j>=1;j--) {
            options[i].historyX[j]=options[i].historyX[j-1];
            options[i].historyY[j]=options[i].historyY[j-1];
            options[i].historyAux[j]=options[i].historyAux[j-1];
        }
        int first=0;
        for(int k=0;k<20;k++) {
            int index=i*20+k;
            if(moving[index].active==1) {
                if(moving[index].count!=0) {
                    moving[index].count--;
                    continue;
                }
                if(first==0) {
                    first=1;
                    int target=options[i].targetEnemy;
                    if(enemies[target].active!=0 && enemies[target].serial==options[i].targetSerial &&
                       enemyInsidePlayfield(target))
                        moving[index].angle=atan2(enemies[target].y-moving[index].y,enemies[target].x-moving[index].x);
                    moving[index].x+=cos(moving[index].angle)*moving[index].move;
                    moving[index].y+=sin(moving[index].angle)*moving[index].move;
                    options[i].historyX[0]=moving[index].x;
                    options[i].historyY[0]=moving[index].y;
                    options[i].historyAux[0]=moving[index].angle;
                    if(moving[index].x< -20.0 || moving[index].x>404.0 || moving[index].y< -20.0 || moving[index].y>468.0)
                        moving[index].active=0;
                } else {
                    moving[index].x=options[i].historyX[k];
                    moving[index].y=options[i].historyY[k];
                    moving[index].angle=options[i].historyAux[k];
                }
            }
        }
    }
}

void fireHomingShots()
{
    if(player.animationFrame%20!=0) return;
    int index,n,totalCount;
    int enemyCounter=0;
    int powerLevel=(int)floor(player.power*0.01);
    int i=(int)floor((player.animationFrame%80)/20.0);
    if(i>=powerLevel) return;
    for(index=i*20;index<i*20+20;index++)
        if(moving[index].active!=0) return;
    for(index=i*20;index<i*20+20;index++) {
        moving[index].active=1;
        moving[index].damage=7;
        moving[index].move=8.0;
        moving[index].count=index-i*20;
        if(index==i*20) {
            switch(i) {
            case 0:
                for(n=0;n<80;n++)
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) break;
                break;
            case 1:
                for(n=79;n>=0;n--)
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) break;
                break;
            case 2:
                totalCount=countEnemiesInsidePlayfield();
                for(n=0;n<80;n++) {
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) {
                        enemyCounter++;
                        if(enemyCounter>=(int)floor(totalCount/2.0)) break;
                    }
                }
                break;
            case 3:
                totalCount=countEnemiesInsidePlayfield();
                for(n=79;n>=0;n--) {
                    if(enemies[n].active==1 && enemyInsidePlayfield(n)) {
                        enemyCounter++;
                        if(enemyCounter>=(int)floor(totalCount/2.0)) break;
                    }
                }
                break;
            }
            moving[index].x=options[i].x;
            moving[index].y=options[i].y;
            if(n>=0 && n<80) {
                moving[index].angle=atan2(enemies[n].y-moving[index].y,enemies[n].x-moving[index].x);
                options[i].targetSerial=enemies[n].serial;
            } else {
                moving[index].angle=-3.1415926535898/2.0;
                options[i].targetSerial=-1;
            }
            options[i].targetEnemy=n;
            options[i].historyX[0]=moving[index].x;
            options[i].historyY[0]=moving[index].y;
            options[i].historyAux[0]=moving[index].angle;
        } else {
            moving[index].x=options[i].historyX[0];
            moving[index].y=options[i].historyY[0];
            moving[index].angle=options[i].historyAux[0];
        }
    }
    soundRequests[10]=1;
}

void updatePlayerShots()
{
    updateSmallVertical();
    switch(playerCharacter*10+playerShot) {
    case 0: updateVertical56(); break;
    case 1: updateHomingShots(); break;
    case 2: updateVertical40(); break;
    case 10: updateVertical32(); break;
    case 12: updateAngled(); break;
    case 20: updateDrifting(); break;
    case 22: updateRising(); break;
    }
}

void firePlayerShots()
{
    if(CheckStatePadOrKey(configpad.shot)==0 || dialogue.lineStep!=0) {
        player.shotFrame=0;
    } else {
        fireSmallShots();
        switch(playerCharacter*10+playerShot) {
        case 0: fireVertical56Shots(); break;
        case 1: fireHomingShots(); break;
        case 2: fireVertical40Shots(); break;
        case 10: fireVertical32Shots(); break;
        case 11: break;
        case 12: fireAngledShots(); break;
        case 20: fireDriftingShots(); break;
        case 21: break;
        case 22: fireRisingShots(); break;
        }
    }
}

void updatePlayerAttacks()
{
    updateOptionPositions();
    updatePlayerShots();
    firePlayerShots();
}

int smallShotX[2]={-12,12};
