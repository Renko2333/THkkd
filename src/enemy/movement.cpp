#include "../all_bindings.h"

// Handler labels track real selector identity. Field names remain current-round evidence names.

void enemyBehavior00(int)
{
}

void enemyBehavior01(int index)
{
    if(enemies[index].count<=100) {
        enemies[index].x+=(enemies[index].counter[0]==0?2:-2);
        enemies[index].y+=4-enemies[index].count/20;
    } else if(enemies[index].count==150) {
        if(difficulty==0 && enemies[index].kind>=2) return;
        if(enemies[index].counter[0]==0)
            createProjectileSpread(0,0,255,0,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),0.2,selectDifficulty(1.1,1.3,1.6,1.6,0.0,0.0),0.0,0,0,1,41);
        else
            createProjectileSpread(0,0,0,204,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),0.2,selectDifficulty(1.1,1.3,1.6,1.6,0.0,0.0),0.0,0,0,1,41);
    } else if(enemies[index].count>=170) {
        enemies[index].x+=(enemies[index].counter[0]==0?enemies[index].unknown72+1.0:-enemies[index].unknown72-1.0);
        enemies[index].y-=0.7;
        enemies[index].unknown72+=0.09;
        if(enemies[index].x>404.0 || enemies[index].x<-20.0) enemies[index].active=0;
    }
    nextSequenceValue(1);
}

void enemyBehavior02(int index)
{
    if(enemies[index].count<=enemies[index].counter[0]*2) {
        enemies[index].x+=enemies[index].unknown72;
        enemies[index].y+=enemies[index].unknown80;
    } else if(enemies[index].count==50) {
        scratchValues[0]=2.0;
        scratchValues[1]=0.95;
        createProjectileSpread(0,0,221,34,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(2,3,9,11,0,0),selectDifficulty(0.7,0.45,0.22,0.2,0.0,0.0),selectDifficulty(1.1,1.3,2.0,2.2,0.0,0.0),0.0,0,1,1,41);
    } else if(enemies[index].count>=160) {
        enemies[index].x+=enemies[index].value[0];
        enemies[index].y+=1.0;
        if(enemies[index].x<=-20.0 || 404.0<=enemies[index].x) enemies[index].active=0;
    }
    nextSequenceValue(1);
}

void enemyBehavior03(int index)
{
    enemies[index].x=enemies[index].value[0]+sin(enemies[index].value[1])*20.0;
    enemies[index].y+=0.9;
    enemies[index].value[1]+=enemies[index].value[2];
    if(enemies[index].y>468.0) enemies[index].active=0;
    if(difficulty<=1) {
        if(enemies[index].count==80) {
            scratchValues[0]=2.0;
            scratchValues[1]=0.95;
            if(enemies[index].kind==0)
                createProjectileSpread(3,0,255,34,34,0,255,enemies[index].x,enemies[index].y,1,selectDifficulty(0.8,0.7,0.0,0.0,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
            else
                createProjectileSpread(3,0,34,34,255,0,255,enemies[index].x,enemies[index].y,2,selectDifficulty(0.8,0.7,0.0,0.0,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
        }
    } else if(enemies[index].count==14 || enemies[index].count==80) {
        scratchValues[0]=2.0;
        scratchValues[1]=0.95;
        if(enemies[index].kind==0)
            createProjectileSpread(3,0,255,34,34,0,255,enemies[index].x,enemies[index].y,7,selectDifficulty(0.0,0.0,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
        else
            createProjectileSpread(3,0,34,34,255,0,255,enemies[index].x,enemies[index].y,6,selectDifficulty(0.0,0.0,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
    }
    nextSequenceValue(1);
}

void enemyBehavior04(int index)
{
    enemies[index].x=enemies[index].value[0]+sin(enemies[index].value[1])*20.0;
    enemies[index].value[0]-=enemies[index].value[2]*30.0;
    enemies[index].y+=0.9;
    enemies[index].value[1]+=enemies[index].value[2];
    if(enemies[index].x<-50.0 || 434.0<enemies[index].x) enemies[index].active=0;
    if(difficulty<=1) {
        if(enemies[index].count==120) {
            scratchValues[0]=2.0;
            scratchValues[1]=0.95;
            if(enemies[index].value[2]>0.0)
                createProjectileSpread(0,0,255,119,0,0,255,enemies[index].x,enemies[index].y,1,selectDifficulty(0.8,0.7,0.0,0.0,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
            else
                createProjectileSpread(0,0,34,255,34,0,255,enemies[index].x,enemies[index].y,2,selectDifficulty(0.8,0.7,0.0,0.0,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
        }
    } else if(enemies[index].count==14 || enemies[index].count==80) {
        scratchValues[0]=2.0;
        scratchValues[1]=0.95;
        if(enemies[index].value[2]>0.0)
            createProjectileSpread(0,0,255,119,0,0,255,enemies[index].x,enemies[index].y,7,selectDifficulty(0.0,0.0,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
        else
            createProjectileSpread(0,0,34,255,34,0,255,enemies[index].x,enemies[index].y,6,selectDifficulty(0.0,0.0,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
    }
    nextSequenceValue(1);
}

void enemyBehavior05(int index)
{
    enemies[index].x=enemies[index].value[0]+sin(enemies[index].value[1])*20.0;
    if(enemies[index].y<=100.0 || enemies[index].y>=138.0) enemies[index].y+=0.9;
    else {
        enemies[index].y+=0.4;
        enemies[index].value[0]-=enemies[index].value[2]*80.0;
    }
    enemies[index].value[1]+=enemies[index].value[2];
    if(enemies[index].y>468.0) enemies[index].active=0;
}

void enemyBehavior06(int index)
{
    enemies[index].x-=enemies[index].value[2]*50.0;
    enemies[index].y=enemies[index].value[0]+sin(enemies[index].value[1])*20.0;
    if(enemies[index].count>100 && (enemies[index].x<-20.0 || 404.0<enemies[index].x)) enemies[index].active=0;
    enemies[index].value[1]+=enemies[index].value[2];
    enemies[index].value[0]+=0.4;
    if(difficulty<=1) {
        if(enemies[index].count==76) {
            scratchValues[0]=2.0;
            scratchValues[1]=0.95;
            if(enemies[index].kind==0)
                createProjectileSpread(10,0,255,34,34,0,255,enemies[index].x,enemies[index].y,2,selectDifficulty(0.55,0.4,0.0,0.0,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
            else
                createProjectileSpread(10,0,0,255,0,0,255,enemies[index].x,enemies[index].y,2,selectDifficulty(0.55,0.4,0.0,0.0,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
        }
    } else if(enemies[index].count==36) {
        scratchValues[0]=2.0;
        scratchValues[1]=0.95;
        if(enemies[index].kind==0)
            createProjectileSpread(10,0,255,34,34,0,255,enemies[index].x,enemies[index].y,5,selectDifficulty(0.0,0.0,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
        else
            createProjectileSpread(10,0,0,255,0,0,255,enemies[index].x,enemies[index].y,5,selectDifficulty(0.0,0.0,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.3,1.8,2.0,0.0,0.0),0.0,0,1,1,41);
    }
}

void enemyBehavior07(int index)
{
    enemies[index].x+=enemies[index].unknown72;
    enemies[index].y+=1.8;
    if(enemies[index].y>=468.0) enemies[index].active=0;
    if(enemies[index].count==92) {
        if(difficulty>=2) {
            scratchValues[0]=2.0;
            scratchValues[1]=0.93;
            createProjectileSpread(3,0,0,204,204,0,255,enemies[index].x,enemies[index].y,selectDifficulty(2,2,4,6,0,0),selectDifficulty(0.78,0.52,0.26,0.17,0.0,0.0),selectDifficulty(1.7,1.9,1.9,2.1,0.0,0.0),0.0,0,1,1,41);
        }
        createProjectileSpread(3,0,0,204,204,0,255,enemies[index].x,enemies[index].y,selectDifficulty(2,4,3,5,0,0),selectDifficulty(0.78,0.52,0.26,0.17,0.0,0.0),selectDifficulty(1.7,1.9,1.9,2.1,0.0,0.0),0.0,0,0,1,41);
    }
}

void enemyBehavior08(int index)
{
    enemies[index].x+=0.9;
    enemies[index].y+=enemies[index].unknown80;
    enemies[index].unknown80+=0.015;
    if(enemies[index].y>=468.0) enemies[index].active=0;
    if((difficulty>=2 && enemies[index].count==60) || enemies[index].count==170) {
        scratchCounters[0]=0;
        scratchCounters[1]=120;
        createProjectileSpread(10,0,255,17,119,0,255,enemies[index].x,enemies[index].y,selectDifficulty(9,13,31,39,0,0),6.2831853071796/selectDifficulty(9,13,31,39,0,0),selectDifficulty(1.3,1.6,2.2,2.5,0.0,0.0),0.0,0,2,1,41);
    }
}

void enemyBehavior09(int index)
{
    enemies[index].x-=0.9;
    enemies[index].y+=enemies[index].unknown80;
    enemies[index].unknown80+=0.015;
    if(enemies[index].y>=468.0) enemies[index].active=0;
    if((difficulty>=2 && enemies[index].count==80) || enemies[index].count==170) {
        scratchCounters[0]=0;
        scratchCounters[1]=120;
        createProjectileSpread(10,0,17,119,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(9,13,31,39,0,0),6.2831853071796/selectDifficulty(9,13,31,39,0,0),selectDifficulty(1.3,1.6,2.2,2.5,0.0,0.0),0.0,0,2,1,41);
    }
}

void enemyBehavior10(int index)
{
    if(enemies[index].count<=80) enemies[index].y+=3.0;
    else {
        enemies[index].y-=3.0;
        if(enemies[index].y<-20.0) enemies[index].active=0;
    }
    if(enemies[index].count==80 && difficulty>=2)
        createProjectileSpread(10,2,0,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,2.0,1.5707963267949,1,0,0,41);
}

void enemyBehavior11(int index)
{
    if(enemies[index].count<=80) enemies[index].x+=2.0;
    else if(enemies[index].count<=110) enemies[index].y+=2.0;
    else {
        enemies[index].x-=3.0;
        if(enemies[index].x<-30.0) enemies[index].active=0;
    }
    if((enemies[index].count==30 && difficulty>=2) || enemies[index].count==110) {
        if(difficulty>=1) {
            if(difficulty>=2) {
                scratchCounters[0]=0; scratchCounters[1]=45;
                createProjectileSpread(0,1,0,255,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,2,0,41);
            }
            scratchCounters[0]=0; scratchCounters[1]=30;
            createProjectileSpread(0,1,0,255,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,2,0,41);
        }
        scratchCounters[0]=0; scratchCounters[1]=15;
        createProjectileSpread(0,1,0,255,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,2,0,41);
        createProjectileSpread(0,1,0,255,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,0,0,41);
    }
}

void enemyBehavior12(int index)
{
    if(enemies[index].count<=80) enemies[index].x-=2.0;
    else if(enemies[index].count<=110) enemies[index].y+=2.0;
    else {
        enemies[index].x+=3.0;
        if(enemies[index].x>414.0) enemies[index].active=0;
    }
    if((enemies[index].count==30 && difficulty>=2) || enemies[index].count==110) {
        if(difficulty>=1) {
            if(difficulty>=2) {
                scratchCounters[0]=0; scratchCounters[1]=45;
                createProjectileSpread(0,1,255,128,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,2,0,41);
            }
            scratchCounters[0]=0; scratchCounters[1]=30;
            createProjectileSpread(0,1,255,128,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,2,0,41);
        }
        scratchCounters[0]=0; scratchCounters[1]=15;
        createProjectileSpread(0,1,255,128,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,2,0,41);
        createProjectileSpread(0,1,255,128,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.3,0.25,0.2,0.18,0.0,0.0),selectDifficulty(1.1,1.5,2.0,2.0,0.0,0.0),0.0,0,0,0,41);
    }
}

void enemyBehavior13(int index)
{
    enemies[index].y+=enemies[index].unknown80;
    if(enemies[index].y>480.0) enemies[index].active=0;
    if(enemies[index].count%selectDifficulty(29,25,13,8,0,0)==0 && enemies[index].y<454.0) {
        createProjectileSpread(0,0,204,204,0,0,255,enemies[index].x,enemies[index].y,2,1.5707963267949,difficulty*0.4+1.5,-1.5707963267949,1,0,1,41);
        createProjectileSpread(0,0,0,204,204,0,255,enemies[index].x,enemies[index].y,2,1.5707963267949,difficulty*0.4+1.5,1.5707963267949,1,0,1,41);
        if(difficulty>=1) {
            createProjectileSpread(0,0,204,0,204,0,255,enemies[index].x,enemies[index].y,2,3.1415926535898,difficulty*0.4+1.5,1.5707963267949,1,0,1,41);
            if(difficulty>=2)
                createProjectileSpread(0,0,34,34,255,0,255,enemies[index].x,enemies[index].y,2,3.1415926535898,difficulty*0.4+1.5,0.0,1,0,1,41);
        }
    }
}

void enemyBehavior14(int index)
{
    approachValue(&enemies[index].x,enemies[index].value[0],20.0);
    approachValue(&enemies[index].y,enemies[index].value[1],20.0);
}

void enemyBehavior15(int index)
{
    approachValue(&enemies[index].x,scratchValues[0],30.0);
    approachValue(&enemies[index].y,scratchValues[1],30.0);
    if(enemies[index].count==scratchCounters[0] || enemies[index].count==scratchCounters[1] || enemies[index].count==scratchCounters[2]) {
        double aim=atan2(player.y-enemies[index].y,player.x-enemies[index].x);
        double vx=cos(aim)*scratchValues[3];
        double vy=sin(aim)*scratchValues[3];
        double aimDegrees=radiansToDegrees(aim);
        int bulletSlot;
        double directionDegrees, angle;
        for(int i=0;i<=scratchCounters[4];i++) {
            bulletSlot=allocateProjectile(10,0,0,255,10,0,255,1,41);
            if(bulletSlot!=-1) {
                bullets[bulletSlot].update=12;
                bullets[bulletSlot].x=enemies[index].x;
                bullets[bulletSlot].y=enemies[index].y;
                directionDegrees=i*scratchValues[2]+aimDegrees;
                angle=degreesToRadians(directionDegrees);
                bullets[bulletSlot].angle=angle;
                bullets[bulletSlot].moveX=cos(angle)*2.0;
                bullets[bulletSlot].moveY=sin(angle)*2.0;
                bullets[bulletSlot].value[0]=vx;
                bullets[bulletSlot].value[1]=vy;
                bullets[bulletSlot].value[2]=aim;
                bullets[bulletSlot].value[3]=0.99;
                bullets[bulletSlot].count=0;
            }
        }
    } else if(enemies[index].count==scratchCounters[3]) {
        enemies[index].count=0;
        double targetX;
        if(player.x<120.0) targetX=120.0;
        else if(player.x>264.0) targetX=264.0;
        else targetX=player.x;
        if(targetX<enemies[index].x) scratchValues[0]=enemies[index].x-nextSequenceValue(80.0)+20.0;
        else scratchValues[0]=enemies[index].x+nextSequenceValue(80.0)-20.0;
        if(scratchValues[0]<60.0) scratchValues[0]=60.0+nextSequenceValue(30.0);
        else if(scratchValues[0]>324.0) scratchValues[0]=324.0-nextSequenceValue(30.0);
        scratchValues[1]=40.0+nextSequenceValue(70.0);
    }
}

void enemyBehavior16(int index)
{
    if(enemies[index].count>=150) {
        approachValue(&enemies[index].x,scratchValues[0],18.0);
        approachValue(&enemies[index].y,scratchValues[1],18.0);
    } else {
        approachValue(&enemies[index].x,scratchValues[0],30.0);
        approachValue(&enemies[index].y,scratchValues[1],30.0);
    }
    if(enemies[index].count==150 || enemies[index].count==200) {
        double aim=atan2(player.y-enemies[index].y,player.x-enemies[index].x);
        double vx=cos(aim)*scratchValues[3];
        double vy=sin(aim)*scratchValues[3];
        double aimDegrees=radiansToDegrees(aim);
        int bulletSlot;
        double directionDegrees, angle;
        for(int j=0;j<=1;j++) {
            for(int i=0;i<=scratchCounters[0];i++) {
                bulletSlot=allocateProjectile(10,0,0,255,10,0,255,1,41);
                if(bulletSlot!=-1) {
                    bullets[bulletSlot].update=12;
                    bullets[bulletSlot].x=enemies[index].x;
                    bullets[bulletSlot].y=enemies[index].y;
                    directionDegrees=i*360/(scratchCounters[0]+1)+aimDegrees;
                    angle=degreesToRadians(directionDegrees);
                    bullets[bulletSlot].angle=angle;
                    bullets[bulletSlot].moveX=cos(angle)*3.5;
                    bullets[bulletSlot].moveY=sin(angle)*3.5;
                    bullets[bulletSlot].value[0]=vx;
                    bullets[bulletSlot].value[1]=vy;
                    bullets[bulletSlot].value[2]=aim;
                    bullets[bulletSlot].value[3]=j!=0?0.985:0.93;
                    bullets[bulletSlot].count=0;
                }
            }
        }
    } else if(enemies[index].count==155) {
        if(scratchValues[0]<=192.0) scratchValues[0]=242.0+nextSequenceValue(80.0);
        else scratchValues[0]=142.0-nextSequenceValue(80.0);
        scratchValues[1]=35.0+nextSequenceValue(40.0);
    } else if(enemies[index].count==270) {
        enemies[index].count=0;
        double targetX;
        if(player.x<120.0) targetX=120.0;
        else if(player.x>264.0) targetX=264.0;
        else targetX=player.x;
        if(targetX<enemies[index].x) scratchValues[0]=enemies[index].x-nextSequenceValue(80.0)+20.0;
        else scratchValues[0]=enemies[index].x+nextSequenceValue(80.0)-20.0;
        if(scratchValues[0]<60.0) scratchValues[0]=60.0+nextSequenceValue(30.0);
        else if(scratchValues[0]>324.0) scratchValues[0]=324.0-nextSequenceValue(30.0);
        scratchValues[1]=35.0+nextSequenceValue(40.0);
    }
}

void enemyBehavior17(int index)
{
    approachValue(&enemies[index].x,enemies[index].value[0],enemies[index].value[2]);
    approachValue(&enemies[index].y,enemies[index].value[1],enemies[index].value[3]);
}

void enemyBehavior18(int index)
{
    enemies[index].x+=enemies[index].unknown72;
    if(enemies[index].count>=8) {
        if(enemies[index].count==8 && enemies[index].counter[0]!=0) {
            double speed=selectDifficulty(1.3,1.6,2.7,3.2,0.0,0.0);
            scratchValues[0]=(nextSequenceValue(100.0)-50.0)*0.001;
            for(int i=0;i<=7;i++) {
                scratchCounters[0]=-i*2;
                if(enemies[index].kind==1)
                    createProjectileSpread(10,0,0,0,255,2,(int)(255.0-i*255/7.0),enemies[index].x,enemies[index].y,1,0.0,speed,1.5707963267949,1,15,0,41);
                else
                    createProjectileSpread(10,0,0,255,0,2,(int)(255.0-i*255/7.0),enemies[index].x,enemies[index].y,1,0.0,speed,1.5707963267949,1,15,0,41);
            }
        }
        if(enemies[index].x>404.0 || enemies[index].x<-20.0) enemies[index].active=0;
    }
}

void enemyBehavior19(int index)
{
    enemies[index].x+=enemies[index].unknown72;
    if(enemies[index].count>=20) {
        if(enemies[index].counter[1]==0 && enemies[index].x>=192.0) {
            enemies[index].counter[1]=1;
            double speed=selectDifficulty(1.5,1.9,4.0,5.0,0.0,0.0);
            scratchValues[0]=0.0;
            for(int i=0;i<=7;i++) {
                scratchCounters[0]=-i;
                createProjectileSpread(10,0,255,0,0,2,(int)(255.0-i*255/7.0),enemies[index].x,enemies[index].y,selectDifficulty(1,1,5,7,0,0),selectDifficulty(0.25,0.2,0.14,0.1,0.0,0.0),speed,0.0,0,15,0,41);
            }
        }
        if(enemies[index].x>404.0 || enemies[index].x<-20.0) enemies[index].active=0;
    }
}

void enemyBehavior20(int index)
{
    enemies[index].x+=enemies[index].unknown72;
    if(enemies[index].count>=20) {
        if(enemies[index].count==30 && ((difficulty==0 && enemies[index].kind<=1) || (difficulty==1 && enemies[index].kind<=2) || (difficulty==2 && enemies[index].kind<=3) || difficulty==3)) {
            double speed=selectDifficulty(1.5,1.9,3.0,3.8,0.0,0.0);
            scratchValues[0]=nextSequenceValue(1)!=0?0.0:3.1415926535898;
            int count=selectDifficulty(4,8,18,28,0,0);
            for(int i=0;i<=count;i++) {
                scratchCounters[0]=-i;
                createProjectileSpread(15,0,255,32,255,2,255,enemies[index].x,enemies[index].y,1,0.0,speed,0.0,0,16,0,41);
            }
        }
        if(enemies[index].x>404.0 || enemies[index].x<-20.0) enemies[index].active=0;
    }
}

void enemyBehavior21(int index)
{
    if(enemies[index].count<=30)
        approachValue(&enemies[index].y,120.0,20.0);
    else if(enemies[index].count>=900) {
        approachValue(&enemies[index].y,-40.0,20.0);
        if(enemies[index].y<-30.0) enemies[index].active=0;
    } else if(enemies[index].count%scratchCounters[0]==0) {
        createProjectileSpread(10,0,0,0,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(5,7,15,19,0,0),selectDifficulty(0.31,0.25,0.11,0.08,0.0,0.0),selectDifficulty(1.1,1.4,2.0,2.2,0.0,0.0),0.0,0,1,1,41);
    }
}

void enemyBehavior22(int index)
{
    if(enemies[index].counter[0]==0) {
        approachValue(&enemies[index].x,enemies[index].value[0],20.0);
        approachValue(&enemies[index].y,enemies[index].value[1],20.0);
    } else enemies[index].x+=enemies[index].value[2];
}

void enemyBehavior23(int index)
{
    if(enemies[index].count>=scratchCounters[1]+40) {
        if(enemies[index].count==scratchCounters[1]+40) enemies[index].unknown44=0;
        int frame=enemies[index].count%140;
        if(frame==0 || frame==12 || frame==24 || (difficulty>=2 && (frame==36 || frame==48))) {
            if(frame==0) enemies[index].value[2]=atan2(player.y-enemies[index].y,player.x-enemies[index].x);
            createProjectileSpread(1,2,0,0,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(3,3,13,13,0,0),selectDifficulty(0.52,0.52,0.2,0.2,0.0,0.0),2.0,enemies[index].value[2],1,0,1,41);
        }
    } else if(enemies[index].count==scratchCounters[1]) {
        createEffect(12,GetColor(0,0,255),enemies[index].x,enemies[index].y);
        enemies[index].unknown44=3;
        enemies[index].unknown48=0;
        enemies[index].unknown52=0;
    } else {
        approachValue(&enemies[index].x,enemies[index].value[0],20.0);
        approachValue(&enemies[index].y,enemies[index].value[1],20.0);
    }
}

void enemyBehavior24(int index)
{
    enemies[index].y+=enemies[index].unknown80;
    enemies[index].unknown80-=0.03;
    if(enemies[index].y<=-20.0) enemies[index].active=0;
    if(enemies[index].count==100-difficulty*10) {
        enemies[index].unknown80=-3.0;
        if(difficulty>=1 || enemies[index].counter[1]%2!=0) {
            if(enemies[index].counter[0]!=0)
                createProjectileSpread(0,0,255,96,32,0,255,enemies[index].x,enemies[index].y,selectDifficulty(5,7,9,11,0,0),selectDifficulty(0.52,0.32,0.22,0.18,0.0,0.0),selectDifficulty(1.5,1.8,2.0,2.0,0.0,0.0),0.0,0,0,1,41);
            else
                createProjectileSpread(0,0,240,140,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(6,8,10,12,0,0),selectDifficulty(0.52,0.32,0.22,0.18,0.0,0.0),selectDifficulty(1.5,1.8,2.0,2.0,0.0,0.0),0.0,0,0,1,41);
        }
    }
}

void enemyBehavior25(int index)
{
    enemies[index].x=sin(enemies[index].value[0])*128.0+192.0;
    enemies[index].y+=1.5;
    enemies[index].value[0]+=0.03;
    if(enemies[index].y>=460.0) enemies[index].active=0;
    if(enemies[index].count==20)
        createProjectileSpread(11,1,255,0,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(2,5,7,9,0,0),selectDifficulty(0.68,0.34,0.15,0.12,0.0,0.0),1.5,0.0,0,0,1,41);
    else if(enemies[index].count==60 && difficulty>=2)
        createProjectileSpread(10,2,255,0,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,3,11,13,0,0),selectDifficulty(0.5,0.34,0.32,0.25,0.0,0.0),2.0,1.5707963267949,1,0,1,41);
}

void enemyBehavior26(int index)
{
    enemies[index].value[0]+=enemies[index].value[1];
    double angle=degreesToRadians(enemies[index].value[0]);
    enemies[index].x=enemies[index].value[2]+cos(angle)*128.0;
    enemies[index].y=sin(angle)*128.0+(-10.0);
    if(enemies[index].count==28 || (difficulty>=2 && enemies[index].count==56)) {
        for(int i=0;i<=selectDifficulty(0,2,3,4,0,0);i++) {
            scratchCounters[0]=0; scratchCounters[1]=10;
            createProjectileSpread(10,0,0,i*64,255-i*32,0,255,enemies[index].x,enemies[index].y,3,0.25,selectDifficulty(1.3-i*0.4,2.0-i*0.5,2.2-i*0.6,2.4-i*0.5,0.0,0.0),0.0,0,2,1,41);
        }
    }
    if(enemies[index].y<=-20.0) enemies[index].active=0;
}

void enemyBehavior27(int index)
{
    enemies[index].value[0]+=enemies[index].value[1];
    double angle=degreesToRadians(enemies[index].value[0]);
    enemies[index].x=enemies[index].value[2]+cos(angle)*128.0;
    enemies[index].y=sin(angle)*128.0+(-10.0);
    if(enemies[index].count==68 || (difficulty>=2 && enemies[index].count==120)) {
        for(int i=0;i<=selectDifficulty(0,2,3,4,0,0);i++) {
            scratchCounters[0]=0; scratchCounters[1]=10;
            createProjectileSpread(10,0,i*64,255-i*32,0,0,255,enemies[index].x,enemies[index].y,3,0.25,selectDifficulty(1.3-i*0.4,2.0-i*0.5,2.2-i*0.6,2.4-i*0.5,0.0,0.0),0.0,0,2,1,41);
        }
    }
    if(enemies[index].x<-20.0 || 404.0<enemies[index].x) enemies[index].active=0;
}

void enemyBehavior28(int index)
{
    if(enemies[index].count<=100) {
        enemies[index].y+=enemies[index].value[0];
        enemies[index].value[0]*=0.95;
        if(enemies[index].count==100) enemies[index].health=(int)ceil(enemies[index].health*0.01);
    } else if((enemies[index].count>=128 && enemies[index].count<=158) || (enemies[index].count>=224 && enemies[index].count<=256)) {
        if(enemies[index].count%8==0)
            createProjectileSpread(11,0,0,0,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(5,9,11,11,0,0),selectDifficulty(0.3,0.18,0.14,0.14,0.0,0.0),selectDifficulty(1.3,1.8,2.0,2.0,0.0,0.0)+1.0,1.5707963267949,1,0,1,41);
    } else if((enemies[index].count>=180 && enemies[index].count<=200) || (enemies[index].count>=260 && enemies[index].count<=280)) {
        if(enemies[index].count%5==0)
            createProjectileSpread(11,0,255,128,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(6,10,12,12,0,0),selectDifficulty(0.3,0.14,0.12,0.12,0.0,0.0),selectDifficulty(1.3,1.8,2.0,2.0,0.0,0.0)+2.0,1.5707963267949,1,0,1,41);
    } else if(enemies[index].count>=430) {
        enemies[index].x+=1.0;
        enemies[index].y-=1.5;
        if(enemies[index].y<=-20.0) enemies[index].active=0;
    }
}

void enemyBehavior29(int index)
{
    enemies[index].x=cos(enemies[index].value[0])*50.0+192.0;
    enemies[index].value[0]+=0.017;
    approachValue(&enemies[index].y,160.0,10.0);
    if(enemies[index].counter[0]==1 && enemies[index].count%scratchCounters[1]==0) {
        int r,g,b;
        for(int i=0;i<=4;i++) {
            scratchCounters[0]=-i*4;
            for(int j=0;j<=5;j++) {
                switch(j) {
                case 0: r=0; g=0; b=255; break;
                case 1: r=255; g=0; b=255; break;
                case 2: r=255; g=0; b=0; break;
                case 3: r=255; g=255; b=0; break;
                case 4: r=0; g=255; b=0; break;
                case 5: r=0; g=255; b=255; break;
                }
                createProjectileSpread(11,2,r,g,b,2,255,enemies[index].x,enemies[index].y,1,0.0,scratchValues[3],j*1.0471975511966+enemies[index].value[1],1,24,0,41);
            }
        }
        enemies[index].counter[1]++;
        if(enemies[index].counter[1]==selectDifficulty(4,4,5,5,0,0)) {
            enemies[index].counter[1]=0;
            enemies[index].counter[2]++;
            int end=selectDifficulty(0,0,3,4,0,0);
            for(int k=selectDifficulty(0,0,-2,-3,0,0);k<=end;k++) {
                for(int j=0;j<=5;j++) {
                    switch(j) {
                    case 0: r=0; g=0; b=255; break;
                    case 1: r=255; g=0; b=255; break;
                    case 2: r=255; g=0; b=0; break;
                    case 3: r=255; g=255; b=0; break;
                    case 4: r=0; g=255; b=0; break;
                    case 5: r=0; g=255; b=255; break;
                    }
                    createProjectileSpread(1,1,r,g,b,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.7,2.0,2.3,2.5,0.0,0.0)+k*0.3,(j+enemies[index].counter[2])*1.0471975511966+k*0.12,0,0,1,41);
                }
            }
        }
        enemies[index].value[1]+=scratchValues[2];
    }
}

void enemyBehavior30(int index)
{
    enemies[index].x+=enemies[index].value[0];
    enemies[index].value[0]+=0.03;
    if(enemies[index].x>414.0) enemies[index].active=0;
    if(enemies[index].x<384.0 && enemies[index].count%selectDifficulty(60,38,30,20,0,0)==0) {
        createProjectileSpread(1,0,255,0,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,2,3,4,0,0),6.2831853071796/selectDifficulty(1,2,3,4,0,0),selectDifficulty(2.0,2.0,2.0,2.0,0.0,0.0),enemies[index].value[1],0,0,1,41);
        enemies[index].value[1]+=0.3;
    }
}

void enemyBehavior31(int index)
{
    enemies[index].x+=enemies[index].value[0];
    enemies[index].value[0]-=0.03;
    if(enemies[index].x<-30.0) enemies[index].active=0;
    if(enemies[index].x>0.0 && enemies[index].count%selectDifficulty(60,38,30,20,0,0)==0) {
        for(int i=0;i<=selectDifficulty(1,2,3,3,0,0);i++) {
            createProjectileSpread(1,0,0,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(2.4,2.8,3.2,3.6,0.0,0.0)*(i*0.4+0.4),enemies[index].value[1],0,0,1,41);
        }
        enemies[index].value[1]-=0.3;
    }
}

void enemyBehavior32(int index)
{
    enemies[index].y+=1.0+enemies[index].value[0];
    enemies[index].value[0]*=0.965;
    if(enemies[index].y>478.0) enemies[index].active=0;
    if(enemies[index].count>=61 && enemies[index].count<448 && enemies[index].count%selectDifficulty(95,54,38,26,0,0)==0)
        createProjectileSpread(11,0,0,255,0,0,255,enemies[index].x,enemies[index].y,3,2.0943951023932,selectDifficulty(1.0,1.7,2.1,2.3,0.0,0.0),enemies[index].value[1],1,0,1,41);
    enemies[index].value[1]+=0.5;
}

void enemyBehavior33(int enemyIndex)
{
    enemies[enemyIndex].y+=enemies[enemyIndex].value[0];
    enemies[enemyIndex].value[0]*=0.9;
    if(enemies[enemyIndex].count>=300) {
        enemies[enemyIndex].y-=3.0;
        if(enemies[enemyIndex].y<-30.0) enemies[enemyIndex].active=0;
    } else if(enemies[enemyIndex].count>=90 && enemies[enemyIndex].count<=195 && enemies[enemyIndex].count%selectDifficulty(30,15,15,15,0,0)==0) {
        if(enemies[enemyIndex].count==90) {
            enemies[enemyIndex].maxHealth=(int)ceil(enemies[enemyIndex].health*0.01);
            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
            enemies[enemyIndex].value[1]=atan2(player.y-enemies[enemyIndex].y,player.x-enemies[enemyIndex].x);
            enemies[enemyIndex].value[2]=5.0;
            enemies[enemyIndex].value[3]=selectDifficulty(1.2,1.7,2.0,2.3,0.0,0.0);
        }
        double angle=nextSequenceValue(392.699081698725)/1000.0;
        int count=selectDifficulty(16,24,32,40,0,0);
        int index;
        for(int i=0;i<count;i++) {
            index=allocateProjectile(9,0,0,255,255,2,255,1,41);
            if(index!=-1) {
                bullets[index].x=enemies[enemyIndex].x;
                bullets[index].y=enemies[enemyIndex].y;
                bullets[index].count=0;
                bullets[index].update=26;
                bullets[index].value[0]=enemies[enemyIndex].value[1];
                bullets[index].value[1]=enemies[enemyIndex].value[2];
                bullets[index].value[2]=6.2831853071796/count*i+angle;
                bullets[index].value[3]=enemies[enemyIndex].value[3];
            }
        }
        enemies[enemyIndex].value[1]+=1.5707963267949;
    }
}

void enemyBehavior34(int enemyIndex)
{
    enemies[enemyIndex].y+=enemies[enemyIndex].value[0];
    enemies[enemyIndex].value[0]*=0.88;
    if(enemies[enemyIndex].count>=300) {
        enemies[enemyIndex].y-=3.0;
        if(enemies[enemyIndex].y<-30.0) enemies[enemyIndex].active=0;
    } else if(enemies[enemyIndex].count>=90 && enemies[enemyIndex].count<=240 && enemies[enemyIndex].count%selectDifficulty(16,8,8,8,0,0)==0) {
        if(enemies[enemyIndex].counter[0]==0) {
            enemies[enemyIndex].counter[0]=1;
            enemies[enemyIndex].maxHealth=(int)ceil(enemies[enemyIndex].health*0.01);
            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
            enemies[enemyIndex].value[1]=1.5707963267949;
        }
        double angle=nextSequenceValue(392.699081698725)/1000.0;
        int count=selectDifficulty(8,10,16,22,0,0);
        int index;
        for(int i=0;i<count;i++) {
            index=allocateProjectile(9,0,255,255,0,2,255,1,41);
            if(index!=-1) {
                bullets[index].x=enemies[enemyIndex].x+cos(enemies[enemyIndex].value[1])*96.0;
                bullets[index].y=enemies[enemyIndex].y-96.0+sin(enemies[enemyIndex].value[1])*96.0;
                bullets[index].count=0;
                bullets[index].update=27;
                bullets[index].value[0]=6.2831853071796/count*i+angle;
                bullets[index].value[1]=enemies[enemyIndex].value[2];
            }
        }
        if(difficulty>=1) enemies[enemyIndex].value[1]-=0.33510322;
        else enemies[enemyIndex].value[1]-=0.67020644;
    }
}

void enemyBehavior35(int enemyIndex)
{
    enemies[enemyIndex].y+=enemies[enemyIndex].value[0];
    enemies[enemyIndex].value[0]*=0.9;
    if(enemies[enemyIndex].count>=300) {
        enemies[enemyIndex].y-=3.0;
        if(enemies[enemyIndex].y<-30.0) enemies[enemyIndex].active=0;
    } else if(enemies[enemyIndex].count>=70 && enemies[enemyIndex].count<=260 && enemies[enemyIndex].count%enemies[enemyIndex].counter[0]==0) {
        if(enemies[enemyIndex].counter[1]==0) {
            enemies[enemyIndex].counter[1]=1;
            enemies[enemyIndex].maxHealth=(int)ceil(enemies[enemyIndex].health*0.01);
            enemies[enemyIndex].health=enemies[enemyIndex].maxHealth;
        }
        double angle=nextSequenceValue(392.699081698725)/1000.0;
        int count=selectDifficulty(9,15,19,23,0,0);
        int index;
        for(int j=0;j<=1;j++) {
            for(int i=0;i<count;i++) {
                if(j!=0) {
                    index=allocateProjectile(9,0,0,0,255,2,255,1,41);
                    if(index!=-1) {
                        bullets[index].x=enemies[enemyIndex].x;
                        bullets[index].y=enemies[enemyIndex].y;
                        bullets[index].count=0;
                        bullets[index].update=28;
                        bullets[index].value[0]=6.2831853071796/count*i+angle;
                        bullets[index].value[1]=enemies[enemyIndex].value[1];
                        bullets[index].value[2]=0.008;
                    }
                } else {
                    index=allocateProjectile(9,0,255,0,0,2,255,1,41);
                    if(index!=-1) {
                        bullets[index].x=enemies[enemyIndex].x;
                        bullets[index].y=enemies[enemyIndex].y;
                        bullets[index].count=0;
                        bullets[index].update=28;
                        bullets[index].value[0]=6.2831853071796/count*i+angle;
                        bullets[index].value[1]=enemies[enemyIndex].value[1];
                        bullets[index].value[2]=0.0;
                    }
                }
            }
        }
    }
}

void enemyBehavior36(int index)
{
    enemies[index].x=cos(enemies[index].value[0])*50.0+192.0;
    enemies[index].value[0]+=0.017;
    approachValue(&enemies[index].y,80.0,10.0);
    if(enemies[index].counter[0]==1 && enemies[index].count%scratchCounters[1]==0) {
        int r,g,b;
        for(int i=0;i<=scratchCounters[2];i++) {
            scratchCounters[0]=i;
            for(int j=0;j<=11;j++) {
                switch(j) {
                case 0: r=0; g=0; b=255; break;
                case 1: r=128; g=0; b=255; break;
                case 2: r=255; g=0; b=255; break;
                case 3: r=255; g=0; b=128; break;
                case 4: r=255; g=0; b=0; break;
                case 5: r=255; g=128; b=0; break;
                case 6: r=255; g=255; b=0; break;
                case 7: r=128; g=255; b=0; break;
                case 8: r=0; g=255; b=0; break;
                case 9: r=0; g=255; b=128; break;
                case 10: r=0; g=255; b=255; break;
                case 11: r=0; g=128; b=255; break;
                }
                createProjectileSpread(11,0,r,g,b,2,255,enemies[index].x,enemies[index].y,1,0.0,scratchValues[3],j*0.5235987755983+enemies[index].value[1],1,29,0,41);
            }
        }
        enemies[index].value[1]+=scratchValues[2];
    }
}

void enemyBehavior37(int index)
{
    if(enemies[index].counter[0]==0) {
        approachValue(&enemies[index].x,enemies[index].value[0],20.0);
        approachValue(&enemies[index].y,enemies[index].value[1],20.0);
        if(enemies[index].count==40) {
            enemies[index].counter[0]=1; enemies[index].count=0; scratchValues[0]=0.0;
            enemies[index].unknown44=3; enemies[index].unknown48=0; enemies[index].unknown52=0;
        }
    } else if(enemies[index].counter[0]==1) {
        int change=0;
        switch(difficulty) {
        case 0:
            if(enemies[index].count<=50) {
                scratchCounters[0]=50-enemies[index].count;
                scratchCounters[1]=scratchCounters[0]+40;
                for(int i=0;i<=1;i++) {
                    if(enemies[index].counter[1]==0) {
                        createProjectileSpread(10,2,255,96,0,0,255,enemies[index].x+cos(scratchValues[1])*scratchValues[0],enemies[index].y+sin(scratchValues[1])*scratchValues[0],1,0.0,1.1,scratchValues[2],1,2,1,41);
                        scratchValues[1]+=0.1586; scratchValues[2]-=0.1456;
                    } else {
                        createProjectileSpread(10,2,0,255,96,0,255,enemies[index].x+cos(scratchValues[1])*scratchValues[0],enemies[index].y+sin(scratchValues[1])*scratchValues[0],1,0.0,1.1,scratchValues[2],1,2,1,41);
                        scratchValues[1]-=0.1586; scratchValues[2]-=0.2;
                    }
                    scratchValues[0]+=1.04;
                }
                if(enemies[index].count==50) enemies[index].unknown44=0;
            }
            if(enemies[index].count==160) { change=1; scratchValues[1]+=1.21; }
            break;
        case 1:
            if(enemies[index].count<=65) {
                scratchCounters[0]=65-enemies[index].count;
                scratchCounters[1]=scratchCounters[0]+40;
                for(int i=0;i<=1;i++) {
                    if(enemies[index].counter[1]==0) {
                        createProjectileSpread(10,2,255,96,0,1,255,enemies[index].x+cos(scratchValues[1])*scratchValues[0],enemies[index].y+sin(scratchValues[1])*scratchValues[0],1,0.0,1.7,scratchValues[2],1,2,1,41);
                        scratchValues[1]+=0.122; scratchValues[2]-=0.112;
                    } else {
                        createProjectileSpread(10,2,0,255,96,0,255,enemies[index].x+cos(scratchValues[1])*scratchValues[0],enemies[index].y+sin(scratchValues[1])*scratchValues[0],1,0.0,1.7,scratchValues[2],1,2,1,41);
                        scratchValues[1]-=0.122; scratchValues[2]-=0.2;
                    }
                    scratchValues[0]+=0.8;
                }
                if(enemies[index].count==65) enemies[index].unknown44=0;
            }
            if(enemies[index].count==100) { change=1; scratchValues[1]+=1.21; }
            break;
        case 2:
            if(enemies[index].count<=60) {
                scratchCounters[0]=60-enemies[index].count;
                scratchCounters[1]=scratchCounters[0]+40;
                for(int i=0;i<=1;i++) {
                    if(enemies[index].counter[1]==0) {
                        createProjectileSpread(10,2,255,0,0,1,255,enemies[index].x+cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2],1,2,1,41);
                        createProjectileSpread(10,2,0,255,0,1,255,enemies[index].x-cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2]+scratchValues[3],1,2,1,41);
                    } else {
                        createProjectileSpread(10,2,255,255,0,1,255,enemies[index].x+cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2],1,2,1,41);
                        createProjectileSpread(10,2,0,0,255,1,255,enemies[index].x-cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2]+scratchValues[3],1,2,1,41);
                    }
                    scratchValues[0]+=2.45; scratchValues[1]+=0.122; scratchValues[2]-=0.15; scratchValues[3]+=0.04;
                }
                if(enemies[index].count==60) enemies[index].unknown44=0;
            }
            if(enemies[index].count==110) change=1;
            break;
        case 3:
            if(enemies[index].count<=70) {
                scratchCounters[0]=70-enemies[index].count;
                scratchCounters[1]=scratchCounters[0]+40;
                for(int i=0;i<=1;i++) {
                    if(enemies[index].counter[1]==0) {
                        createProjectileSpread(10,2,255,0,0,1,255,enemies[index].x+cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2],1,2,1,41);
                        createProjectileSpread(10,2,0,255,0,1,255,enemies[index].x-cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2]+scratchValues[3],1,2,1,41);
                    } else {
                        createProjectileSpread(10,2,255,255,0,1,255,enemies[index].x+cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2],1,2,1,41);
                        createProjectileSpread(10,2,0,0,255,1,255,enemies[index].x-cos(scratchValues[1])*64.0,-10.0+scratchValues[0],1,0.0,2.0,scratchValues[2]+scratchValues[3],1,2,1,41);
                    }
                    scratchValues[0]+=2.45; scratchValues[1]+=0.122; scratchValues[2]-=0.15; scratchValues[3]+=0.04;
                }
                if(enemies[index].count==70) enemies[index].unknown44=0;
            }
            if(enemies[index].count==110) change=1;
            break;
        }
        if(change==1) {
            enemies[index].counter[0]=0; enemies[index].count=0;
            enemies[index].counter[1]=1-enemies[index].counter[1];
            enemies[index].value[0]=nextSequenceValue(120.0)+132.0;
            enemies[index].value[1]=difficulty<=1?180.0:nextSequenceValue(40.0)+100.0;
        }
    }
}

void enemyBehavior38(int index)
{
    enemies[index].x=cos(enemies[index].value[0])*50.0+192.0;
    enemies[index].value[0]+=0.017;
    if(enemies[index].count%scratchCounters[1]==0) {
        double angle=nextSequenceValue(314.0)*0.01;
        int r,g,b;
        for(int i=0;i<=11;i++) {
            scratchCounters[0]=i;
            switch((i+enemies[index].counter[3])%12) {
            case 0: r=0; g=0; b=255; break;
            case 1: r=128; g=0; b=255; break;
            case 2: r=255; g=0; b=255; break;
            case 3: r=255; g=0; b=128; break;
            case 4: r=255; g=0; b=0; break;
            case 5: r=255; g=128; b=0; break;
            case 6: r=255; g=255; b=0; break;
            case 7: r=128; g=255; b=0; break;
            case 8: r=0; g=255; b=0; break;
            case 9: r=0; g=255; b=128; break;
            case 10: r=0; g=255; b=255; break;
            case 11: r=0; g=128; b=255; break;
            }
            createProjectileSpread(0,0,r,g,b,0,255,enemies[index].x,enemies[index].y,enemies[index].counter[6],6.2831853071796/enemies[index].counter[6],scratchValues[3],angle,1,30,0,41);
            angle-=scratchCounters[2]*scratchValues[4];
        }
        enemies[index].counter[3]++;
        scratchCounters[2]*=-1;
    }
    if(enemies[index].count%enemies[index].counter[4]==99) {
        enemies[index].counter[5]++;
        int r,g,b;
        for(int i=0;i<=11;i++) {
            switch(i) {
            case 0: r=0; g=0; b=255; break;
            case 1: r=128; g=0; b=255; break;
            case 2: r=255; g=0; b=255; break;
            case 3: r=255; g=0; b=128; break;
            case 4: r=255; g=0; b=0; break;
            case 5: r=255; g=128; b=0; break;
            case 6: r=255; g=255; b=0; break;
            case 7: r=128; g=255; b=0; break;
            case 8: r=0; g=255; b=0; break;
            case 9: r=0; g=255; b=128; break;
            case 10: r=0; g=255; b=255; break;
            case 11: r=0; g=128; b=255; break;
            }
            createProjectileSpread(1,0,r,g,b,2,255,enemies[index].x,enemies[index].y,1,0.0,1.8,(i+enemies[index].counter[5])*0.5235987755983,0,0,1,41);
            if(difficulty>=2)
                createProjectileSpread(1,0,r,g,b,2,255,enemies[index].x,enemies[index].y,1,0.0,2.5,(i+enemies[index].counter[5])*0.5235987755983,0,0,1,41);
        }
    }
}

void enemyBehavior39(int index)
{
    int slot;
    if(enemies[index].counter[0]==0) {
        // Original uses stride248 plus offsets248/256: next-record area through value index.
        // Preserve observed unchecked index, no expansion of proven record.
        approachValue(&enemies[index].x,enemies[index].value[10],20.0);
        approachValue(&enemies[index].y,enemies[index].value[11],20.0);
        if(enemies[index].count==20) createEffect(12,GetColor(0,255,255),enemies[index].x,enemies[index].y);
        else if(enemies[index].count==59) {
            enemies[index].counter[0]=1; enemies[index].count=-1;
            enemies[index].unknown44=3; enemies[index].unknown48=0; enemies[index].unknown52=0;
        }
    } else if(enemies[index].counter[0]==1) {
        if(difficulty==0) {
            slot=allocateProjectile(9,0,0,96,255,2,255,1,41);
            if(slot!=-1) {
                if(enemies[index].x<192.0) setBulletColor(slot,0,255,96);
                bullets[slot].x=enemies[index].x+cos(enemies[index].value[0])*128.0;
                bullets[slot].y=enemies[index].y+sin(enemies[index].value[0])*128.0;
                bullets[slot].count=enemies[index].count-32;
                bullets[slot].update=31;
                bullets[slot].value[5]=enemies[index].x; bullets[slot].value[6]=enemies[index].y;
                bullets[slot].value[0]=enemies[index].value[0];
                if(enemies[index].count%2==0) { bullets[slot].value[1]=0.028; bullets[slot].value[4]=0.002; }
                else { bullets[slot].value[1]=-0.028; bullets[slot].value[4]=-0.002; }
                bullets[slot].value[2]=128.0; bullets[slot].value[3]=-1.9;
                bullets[slot].counter[1]=1;
            }
            enemies[index].value[0]+=0.1963495408493625;
            if(enemies[index].count==31) { enemies[index].counter[0]=2; enemies[index].count=-1; enemies[index].unknown44=0; }
        } else {
            slot=allocateProjectile(9,0,0,255,96,2,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x-cos(enemies[index].value[0]+3.1415926535898)*64.0;
                bullets[slot].y=enemies[index].y-sin(enemies[index].value[0]+3.1415926535898)*64.0;
                bullets[slot].count=enemies[index].count-42;
                bullets[slot].update=31;
                bullets[slot].value[5]=enemies[index].x; bullets[slot].value[6]=enemies[index].y;
                bullets[slot].value[0]=enemies[index].value[0]+3.1415926535898;
                if(enemies[index].count%2!=0) { bullets[slot].value[1]=0.02; bullets[slot].value[4]=0.0015; }
                else { bullets[slot].value[1]=-0.02; bullets[slot].value[4]=-0.0015; }
                bullets[slot].value[2]=-64.0; bullets[slot].value[3]=-0.95;
                bullets[slot].counter[0]=0;
            }
            slot=allocateProjectile(9,0,0,96,255,2,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x+cos(enemies[index].value[0])*128.0;
                bullets[slot].y=enemies[index].y+sin(enemies[index].value[0])*128.0;
                bullets[slot].count=enemies[index].count-42;
                bullets[slot].update=31;
                bullets[slot].value[5]=enemies[index].x; bullets[slot].value[6]=enemies[index].y;
                bullets[slot].value[0]=enemies[index].value[0];
                if(enemies[index].count%2!=0) { bullets[slot].value[1]=0.028; bullets[slot].value[4]=0.002; }
                else { bullets[slot].value[1]=-0.028; bullets[slot].value[4]=-0.002; }
                bullets[slot].value[2]=128.0; bullets[slot].value[3]=-1.9;
                bullets[slot].counter[1]=1;
            }
            enemies[index].value[0]+=0.14959965017094287;
            if(enemies[index].count==41) { enemies[index].counter[0]=2; enemies[index].count=-1; enemies[index].unknown44=0; }
        }
    } else if(enemies[index].counter[0]==2 && enemies[index].count==enemies[index].counter[1]) {
        enemies[index].counter[0]=0; enemies[index].count=-1;
        enemies[index].value[0]=nextSequenceValue(6283.0)*0.001;
        enemies[index].value[10]=enemies[index].value[10]<192.0?242:142;
        enemies[index].value[10]+=nextSequenceValue(20.0)+(-10.0);
        enemies[index].value[11]=nextSequenceValue(40.0)+120.0;
    }
}

void enemyBehavior40(int index)
{
    if(enemies[index].counter[0]==0) {
        approachValue(&enemies[index].x,192.0,20.0);
        approachValue(&enemies[index].y,35.0,20.0);
        if(enemies[index].count==20) createEffect(12,GetColor(255,128,0),enemies[index].x,enemies[index].y);
        else if(enemies[index].count>=60 && enemies[index].count<=174) {
            if(enemies[index].count==60) {
                enemies[index].unknown44=3; enemies[index].unknown48=0; enemies[index].unknown52=0;
            } else if(enemies[index].count==174) enemies[index].unknown44=0;
            if(enemies[index].count%6==0) {
                int slot;
                for(int i=0;i<=4;i++) {
                    slot=allocateProjectile(1,1,255,128,0,0,255,1,41);
                    if(slot!=-1) {
                        bullets[slot].update=32;
                        bullets[slot].value[0]=0.0; bullets[slot].value[1]=0.0;
                        bullets[slot].value[2]=128.0-i*31.2;
                        bullets[slot].x=bullets[slot].value[2];
                        bullets[slot].y=(enemies[index].count-66)*4.14+i*5;
                        bullets[slot].count=-(enemies[index].count-60)*3-120;
                        bullets[slot].clearProtection=1;
                    }
                    slot=allocateProjectile(1,1,255,128,0,0,255,1,41);
                    if(slot!=-1) {
                        bullets[slot].update=32;
                        bullets[slot].value[0]=0.0; bullets[slot].value[1]=0.0;
                        bullets[slot].value[2]=256.0+i*31.2;
                        bullets[slot].x=bullets[slot].value[2];
                        bullets[slot].y=(enemies[index].count-66)*4.14+i*5;
                        bullets[slot].count=-(enemies[index].count-60)*3-120;
                        bullets[slot].clearProtection=1;
                    }
                }
            }
        } else if(enemies[index].count==210) createEffect(12,GetColor(0,255,255),enemies[index].x,enemies[index].y);
        else if(enemies[index].count==249) { enemies[index].counter[0]=1; enemies[index].count=-1; }
    } else {
        enemies[index].x=sin(enemies[index].value[0])*150.0+192.0;
        enemies[index].value[0]+=enemies[index].value[1];
        if(enemies[index].value[1]<=0.0132) enemies[index].value[1]+=0.005;
        if(enemies[index].count%10==0) {
            double angle=nextSequenceValue(6283.0)*0.001;
            double radius=nextSequenceValue(64.0);
            createProjectileSpread(4,2,0,255,255,0,255,enemies[index].x+cos(angle)*radius,enemies[index].y-8.0+sin(angle)*radius,1,0.0,1.1,nextSequenceValue(280.0)*0.001+1.4307963267949,1,0,1,41);
        }
    }
}

void enemyBehavior41(int index)
{
    if(enemies[index].counter[0]==0) {
        approachValue(&enemies[index].x,192.0,20.0);
        approachValue(&enemies[index].y,428.0,20.0);
        if(enemies[index].count==40) createEffect(12,GetColor(0,255,255),enemies[index].x,enemies[index].y);
        if(enemies[index].count==79) {
            enemies[index].x=192.0; enemies[index].y=428.0;
            enemies[index].counter[0]=1; enemies[index].count=-1;
        }
    } else {
        approachValue(&enemies[index].y,40.0,400.0);
        enemies[index].x=sin(enemies[index].value[0])*96.0+192.0;
        enemies[index].value[0]+=0.02;
        if(enemies[index].count%10==0) {
            int slot=allocateProjectile(4,0,0,96,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].update=33; bullets[slot].counter[0]=0;
                bullets[slot].value[0]=enemies[index].value[0]*4.0;
                bullets[slot].value[1]=-0.72;
                bullets[slot].value[2]=nextSequenceValue(20.0)*0.01+(-0.1);
                bullets[slot].value[3]=nextSequenceValue(200.0)*0.001+0.9;
                bullets[slot].value[4]=0.0065;
                bullets[slot].x=sin(bullets[slot].value[0])*190.0+192.0;
                bullets[slot].y=456.0-nextSequenceValue(240.0)*0.1;
            }
        } else if(enemies[index].count%10==5) {
            int slot=allocateProjectile(4,0,0,255,96,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].update=33; bullets[slot].counter[0]=0;
                bullets[slot].value[0]=enemies[index].value[0]*4.0;
                bullets[slot].value[1]=-0.97;
                bullets[slot].value[2]=nextSequenceValue(20.0)*0.01+(-0.1);
                bullets[slot].value[3]=nextSequenceValue(300.0)*0.001+1.1;
                bullets[slot].value[4]=0.0065;
                bullets[slot].x=sin(bullets[slot].value[0])*190.0+192.0;
                bullets[slot].y=456.0-nextSequenceValue(240.0)*0.1;
            }
        }
    }
}

void enemyBehavior42(int index)
{
    if(enemies[index].count==40) {
        if(difficulty==0)
            createProjectileSpread(1,0,0,255,255,0,255,enemies[index].x,enemies[index].y,6,1.0471975511966,1.5,nextSequenceValue(314.0)*0.01,1,34,1,41);
        else
            createProjectileSpread(1,0,0,255,255,0,255,enemies[index].x,enemies[index].y,8,0.78539816339745,1.5,nextSequenceValue(314.0)*0.01,1,34,1,41);
        enemies[index].unknown44=3; enemies[index].unknown48=0; enemies[index].unknown52=0;
    }
    if(difficulty>=2 && enemies[index].count>=680) {
        if(enemies[index].count==680) createEffect(12,GetColor(255,0,0),enemies[index].x,enemies[index].y);
        if(enemies[index].count%180==179) {
            double angle=nextSequenceValue(314.0)*0.01;
            for(int i=0;i<=3;i++) {
                scratchCounters[1]=i;
                createProjectileSpread(11,0,255,0,0,2,255,enemies[index].x,enemies[index].y,enemies[index].counter[0],6.2831853071796/enemies[index].counter[0],3.0,angle,1,36,1,41);
            }
        }
    }
    scratchValues[0]+=0.0001;
}

void enemyBehavior43(int index)
{
    if(enemies[index].count<=17) enemies[index].y+=4.5;
    else if(enemies[index].count>=22 && enemies[index].count<=42) {
        enemies[index].x+=enemies[index].value[0]*2.0;
        enemies[index].value[0]*=0.9;
        double angle=enemies[index].y<=player.y?1.5707963267949:-1.5707963267949;
        if(enemies[index].count%4==0)
            createProjectileSpread(12,0,96,96,96,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,2,2,2,0,0),0.35,selectDifficulty(1.2,1.4,1.4,1.4,0.0,0.0),angle-enemies[index].value[0]*0.3,1,0,1,41);
        else if(enemies[index].count%4==2) {
            if(difficulty==3)
                createProjectileSpread(12,0,0,0,0,0,255,enemies[index].x,enemies[index].y,2,0.35,1.1,angle-enemies[index].value[0]*0.3,1,0,1,41);
            else if(difficulty==2)
                createProjectileSpread(12,0,0,0,0,0,255,enemies[index].x,enemies[index].y,1,0.35,1.1,angle-enemies[index].value[0]*0.25,1,0,1,41);
        }
    } else if(enemies[index].count>=320) {
        enemies[index].x+=enemies[index].value[1]; enemies[index].y-=1.7;
        if(enemies[index].y<-20.0) enemies[index].active=0;
    }
}

void enemyBehavior44(int index)
{
    if(enemies[index].count<=17) enemies[index].y+=4.5;
    else if(enemies[index].count>=22 && enemies[index].count<=42) {
        enemies[index].x+=enemies[index].value[0]*2.0;
        enemies[index].value[0]*=0.9;
        if(enemies[index].count%enemies[index].counter[0]==0) {
            double angle=enemies[index].y<=player.y?1.5707963267949:-1.5707963267949;
            createProjectileSpread(12,0,nextSequenceValue(255),nextSequenceValue(255),nextSequenceValue(255),0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,1,3,3,0,0),0.35,selectDifficulty(1.2,1.4,1.4,1.4,0.0,0.0),angle-enemies[index].value[0]*0.3,1,0,1,41);
        }
    } else if(enemies[index].count>=160) {
        enemies[index].x+=enemies[index].value[1]; enemies[index].y-=1.7;
        if(enemies[index].y<-20.0) enemies[index].active=0;
    }
}

void enemyBehavior45(int index)
{
    enemies[index].x=enemies[index].value[0]+cos(enemies[index].value[2])*100.0;
    enemies[index].y=enemies[index].value[1]+sin(enemies[index].value[2])*100.0;
    if(enemies[index].kind>=3) {
        enemies[index].value[0]+=enemies[index].value[3];
        enemies[index].value[2]+=0.034;
        if(enemies[index].count>=290 && enemies[index].count<=334) enemies[index].value[3]-=0.08;
        else if(enemies[index].count>=470 && enemies[index].count<=559) enemies[index].value[3]+=0.046;
    } else {
        enemies[index].value[0]+=2.5;
        enemies[index].value[2]+=0.025;
    }
    if(enemies[index].count%enemies[index].counter[0]==0) {
        double angle=enemies[index].y<=player.y?1.3707963267949002:-1.3707963267949002;
        if(enemies[index].kind==0)
            createProjectileSpread(0,0,220,0,0,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.3,1.5,1.6,1.7,0.0,0.0),angle,1,0,1,41);
        else if(enemies[index].kind==2)
            createProjectileSpread(0,0,0,180,0,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.3,1.5,1.6,1.7,0.0,0.0),angle,1,0,1,41);
        else if(enemies[index].kind==3)
            createProjectileSpread(3,0,0,240,240,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.5,1.8,2.0,2.2,0.0,0.0),angle,1,0,1,41);
        else if(enemies[index].kind==4)
            createProjectileSpread(difficulty!=0,0,240,150,0,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.5,1.8,2.0,2.2,0.0,0.0),angle,1,0,1,41);
        else if(enemies[index].kind==1)
            createProjectileSpread(difficulty!=0,0,40,40,255,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.3,1.5,1.6,1.7,0.0,0.0),angle,1,0,1,41);
    }
    if(enemies[index].value[0]>640.0) enemies[index].active=0;
}

void enemyBehavior46(int index)
{
    if(enemies[index].count<=29) {
        enemies[index].y+=enemies[index].unknown80;
        enemies[index].unknown80*=0.95;
    } else if(enemies[index].count>=300) {
        enemies[index].x-=1.0; enemies[index].y-=2.5;
        if(enemies[index].y<-30.0) enemies[index].active=0;
    } else {
        if(enemies[index].count>=enemies[index].counter[3]) {
            if(enemies[index].count%enemies[index].counter[0]==0) {
                createProjectileSpread(10,0,255,enemies[index].counter[1],0,0,255,enemies[index].x,enemies[index].y,enemies[index].counter[2],enemies[index].value[1],enemies[index].value[2],enemies[index].value[0],1,0,1,41);
                enemies[index].value[0]+=enemies[index].value[1]*1.5;
            }
            if(enemies[index].counter[1]<255) enemies[index].counter[1]++;
        }
    }
}

void enemyBehavior47(int index)
{
    if(enemies[index].count<=220) enemies[index].y-=2.0;
    else {
        enemies[index].x+=enemies[index].unknown72;
        if(enemies[index].x<-20.0 || 404.0<enemies[index].x) enemies[index].active=0;
    }
    if(enemies[index].count>=100 && enemies[index].count%enemies[index].counter[0]==enemies[index].counter[1]) {
        if(enemies[index].unknown72>0.0)
            createProjectileSpread(1,0,255,0,64,2,255,enemies[index].x,enemies[index].y,selectDifficulty(3,3,5,5,0,0),selectDifficulty(0.5,0.5,0.4,0.4,0.0,0.0),selectDifficulty(1.7,2.0,2.5,3.0,0.0,0.0),0.0,0,2,1,41);
        else
            createProjectileSpread(1,0,64,0,255,2,255,enemies[index].x,enemies[index].y,selectDifficulty(3,3,5,5,0,0),selectDifficulty(0.5,0.5,0.4,0.4,0.0,0.0),selectDifficulty(1.7,2.0,2.5,3.0,0.0,0.0),0.0,0,2,1,41);
    }
}

void enemyBehavior48(int index)
{
    enemies[index].x+=enemies[index].unknown72;
    enemies[index].y+=enemies[index].unknown80;
    enemies[index].unknown80*=0.98;
    if(enemies[index].count==10) {
        createProjectileSpread(2,0,255,0,0,2,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.4,2.0,2.5,3.0,0.0,0.0),enemies[index].y<=player.y?1.5707963267949:-1.5707963267949,1,0,1,41);
        if(difficulty==3) createProjectileSpread(0,0,255,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,2.0,0.0,0,0,1,41);
    } else if(enemies[index].count==90) {
        createProjectileSpread(2,0,0,255,0,2,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.4,2.0,2.5,3.0,0.0,0.0)*1.1,enemies[index].y<=player.y?1.5707963267949:-1.5707963267949,1,0,1,41);
        if(difficulty>=1) createProjectileSpread(0,0,255,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,2.0,0.0,0,0,1,41);
    } else if(enemies[index].count>=170) {
        if(difficulty<=1) {
            if(enemies[index].count==170) {
                createProjectileSpread(2,0,0,0,255,2,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.4,2.0,2.5,3.0,0.0,0.0)*1.2,enemies[index].y<=player.y?1.5707963267949:-1.5707963267949,1,0,1,41);
                createProjectileSpread(0,0,255,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,2.0,0.0,0,0,1,41);
            }
        } else if(enemies[index].count%80==10) {
            createProjectileSpread(2,0,0,0,255,2,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.4,2.0,2.5,3.0,0.0,0.0)*1.2,enemies[index].y<=player.y?1.5707963267949:-1.5707963267949,1,0,1,41);
            createProjectileSpread(0,0,255,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,2.5,0.0,0,0,1,41);
        }
    }
    if(enemies[index].x<-20.0 || enemies[index].y>468.0) enemies[index].active=0;
}

void enemyBehavior49(int index)
{
    if(enemies[index].count<=50) {
        enemies[index].y+=enemies[index].unknown80;
        enemies[index].unknown80*=0.98;
    } else if(enemies[index].count<=450) {
        if(enemies[index].count<=150) {
            enemies[index].x+=enemies[index].value[0]*2.0;
            enemies[index].value[0]*=0.91;
        }
        if(enemies[index].kind==5) {
            if(difficulty>=1 && enemies[index].count%selectDifficulty(160,90,56,40,0,0)==0)
                createProjectileSpread(2,1,255,0,255,2,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.4,2.1,2.5,2.9,0.0,0.0),0.0,0,0,1,41);
        } else {
            if(enemies[index].count%scratchCounters[0]==enemies[index].counter[0])
                createProjectileSpread(12,2,enemies[index].counter[3],enemies[index].counter[4],enemies[index].counter[5],0,255,enemies[index].x,enemies[index].y,1,0.5,selectDifficulty(1.2,1.6,2.0,2.4,0.0,0.0),enemies[index].value[2],1,0,1,41);
            enemies[index].value[2]-=0.55;
        }
    } else if(enemies[index].count>=500) {
        enemies[index].x-=enemies[index].value[1];
        enemies[index].value[1]*=0.978;
        enemies[index].y-=1.1;
        if(enemies[index].y<-20.0) enemies[index].active=0;
    }
}

void enemyBehavior50(int index)
{
    if(enemies[index].count<=50) {
        approachValue(&enemies[index].x,192.0,20.0);
        approachValue(&enemies[index].y,224.0,20.0);
    } else if(enemies[index].count<=650) {
        if(enemies[index].count%enemies[index].counter[0]==0) {
            createProjectileSpread(12,0,0,enemies[index].counter[1],enemies[index].counter[1],0,255,enemies[index].x,enemies[index].y,enemies[index].counter[2],enemies[index].value[0],enemies[index].value[1],enemies[index].value[2],1,0,1,41);
            if(enemies[index].counter[1]>3) enemies[index].counter[1]-=3;
            enemies[index].value[2]+=enemies[index].value[3];
            enemies[index].value[3]+=0.027;
        }
    } else if(enemies[index].count>=700) {
        enemies[index].x-=2.0; enemies[index].y-=1.3;
        if(enemies[index].y<-30.0) enemies[index].active=0;
    }
}

void enemyBehavior51(int index)
{
    approachValue(&enemies[index].x,enemies[index].value[0],15.0);
    if(enemies[index].count%scratchCounters[2]==40) {
        int slot=enemies[index].counter[0]!=0?allocateProjectile(2,0,255,0,0,2,255,1,41):allocateProjectile(2,0,0,255,0,2,255,1,41);
        if(slot!=-1) {
            bullets[slot].update=37;
            bullets[slot].value[0]=(player.x-enemies[index].x)/80.0;
            bullets[slot].value[1]=-5.0;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=enemies[index].counter[0];
            enemies[index].counter[0]=1-enemies[index].counter[0];
        }
    }
    if(enemies[index].count%scratchCounters[2]==scratchCounters[2]-1)
        enemies[index].value[0]=(player.x+enemies[index].x)/2.0;
}

void enemyBehavior52(int index)
{
    if(enemies[index].count<=39) approachValue(&enemies[index].x,enemies[index].value[0],12.0);
    else {
        switch(difficulty) {
        case 0:
        if(enemies[index].count>=80 && enemies[index].count<=129) {
            int slot=allocateProjectile(1,0,200,100,0,0,255,0,41);
            if(slot!=-1) {
            bullets[slot].update=40;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=160-enemies[index].count;
            bullets[slot].value[4]=enemies[index].counter[0]==1?3.1415926535898:0.0;
            bullets[slot].value[0]=cos(bullets[slot].value[4])*12.0;
            bullets[slot].value[1]=sin(bullets[slot].value[4])*12.0;
            bullets[slot].value[2]=enemies[index].x+cos(bullets[slot].value[4])*184.0;
            bullets[slot].value[3]=enemies[index].y+sin(bullets[slot].value[4])*184.0;
            bullets[slot].value[4]+=3.1415926535898;
            }
        }
            break;
        case 1:
        if(enemies[index].count>=40 && enemies[index].count<=79) {
            int slot=allocateProjectile(1,0,200,100,0,0,255,0,41);
            if(slot!=-1) {
            bullets[slot].update=40;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=110-enemies[index].count;
            bullets[slot].value[4]=enemies[index].counter[0]==1?2.8415926535898004:0.3;
            bullets[slot].value[0]=cos(bullets[slot].value[4])*12.0;
            bullets[slot].value[1]=sin(bullets[slot].value[4])*12.0;
            bullets[slot].value[2]=enemies[index].x+cos(bullets[slot].value[4])*184.0;
            bullets[slot].value[3]=enemies[index].y+sin(bullets[slot].value[4])*184.0;
            bullets[slot].value[4]+=3.1415926535898;
            }
        }
        if(enemies[index].count>=80 && enemies[index].count<=129) {
            int slot=allocateProjectile(1,0,200,100,0,0,255,0,41);
            if(slot!=-1) {
            bullets[slot].update=40;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=160-enemies[index].count;
            bullets[slot].value[4]=enemies[index].counter[0]==1?3.3715926535898:-0.23;
            bullets[slot].value[0]=cos(bullets[slot].value[4])*12.0;
            bullets[slot].value[1]=sin(bullets[slot].value[4])*12.0;
            bullets[slot].value[2]=enemies[index].x+cos(bullets[slot].value[4])*184.0;
            bullets[slot].value[3]=enemies[index].y+sin(bullets[slot].value[4])*184.0;
            bullets[slot].value[4]+=3.1415926535898;
            }
        }
            break;
        case 2:
            if(enemies[index].count>=40 && enemies[index].count<=74) {
                int slot;
                if(enemies[index].count==40) {
                    slot=allocateProjectile(2,2,255,0,0,2,255,1,41);
                    if(slot!=-1) {
                        bullets[slot].update=41;
                        bullets[slot].x=enemies[index].x+enemies[index].counter[0]*45;
                        bullets[slot].y=enemies[index].y;
                        bullets[slot].value[0]=7.3; bullets[slot].value[1]=0.93; bullets[slot].value[2]=2.0;
                        bullets[slot].count=-110;
                    }
                }
                slot=allocateProjectile(1,0,200,100,0,0,255,0,41);
                if(slot!=-1) {
            bullets[slot].update=40;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=105-enemies[index].count;
            bullets[slot].value[4]=enemies[index].counter[0]==1?2.5415926535898:0.6;
            bullets[slot].value[0]=cos(bullets[slot].value[4])*12.0;
            bullets[slot].value[1]=sin(bullets[slot].value[4])*12.0;
            bullets[slot].value[2]=enemies[index].x+cos(bullets[slot].value[4])*184.0;
            bullets[slot].value[3]=enemies[index].y+sin(bullets[slot].value[4])*184.0;
            bullets[slot].value[4]+=3.1415926535898;
                }
            }
        if(enemies[index].count>=70 && enemies[index].count<=104) {
            int slot=allocateProjectile(1,0,200,100,0,0,255,0,41);
            if(slot!=-1) {
            bullets[slot].update=40;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=135-enemies[index].count;
            bullets[slot].value[4]=enemies[index].counter[0]==1?3.0415926535898:-0.1;
            bullets[slot].value[0]=cos(bullets[slot].value[4])*12.0;
            bullets[slot].value[1]=sin(bullets[slot].value[4])*12.0;
            bullets[slot].value[2]=enemies[index].x+cos(bullets[slot].value[4])*184.0;
            bullets[slot].value[3]=enemies[index].y+sin(bullets[slot].value[4])*184.0;
            bullets[slot].value[4]+=3.1415926535898;
            }
        }
        if(enemies[index].count>=100 && enemies[index].count<=134) {
            int slot=allocateProjectile(1,0,200,100,0,0,255,0,41);
            if(slot!=-1) {
            bullets[slot].update=40;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=165-enemies[index].count;
            bullets[slot].value[4]=enemies[index].counter[0]==1?3.5415926535898:-0.4;
            bullets[slot].value[0]=cos(bullets[slot].value[4])*12.0;
            bullets[slot].value[1]=sin(bullets[slot].value[4])*12.0;
            bullets[slot].value[2]=enemies[index].x+cos(bullets[slot].value[4])*184.0;
            bullets[slot].value[3]=enemies[index].y+sin(bullets[slot].value[4])*184.0;
            bullets[slot].value[4]+=3.1415926535898;
            }
        }
            break;
        case 3: {
            int slot;
            if(enemies[index].count>=40 && enemies[index].count<=134) {
                if(enemies[index].count>=40 && enemies[index].count<=47) {
                    slot=allocateProjectile(2,2,255,0,0,2,255,1,41);
                    if(slot!=-1) {
                        bullets[slot].update=41;
                        if(enemies[index].counter[0]==1) {
                            bullets[slot].x=enemies[index].x-184.0+cos((enemies[index].count-40)*0.78539816339745)*32.0;
                            bullets[slot].y=enemies[index].y+sin((enemies[index].count-40)*0.78539816339745)*32.0;
                        } else {
                            bullets[slot].x=enemies[index].x+184.0+cos((enemies[index].count-40)*0.78539816339745+3.1415926535898)*32.0;
                            bullets[slot].y=enemies[index].y+sin((enemies[index].count-40)*0.78539816339745+3.1415926535898)*32.0;
                        }
                        bullets[slot].value[0]=7.3; bullets[slot].value[1]=0.93; bullets[slot].value[2]=2.0;
                        bullets[slot].count=(47-enemies[index].count)*4-90;
                    }
                }
                int n=enemies[index].count>=85;
                for(int i=0;i<=n;i++) {
                    slot=allocateProjectile(1,1,200,100,0,0,255,0,41);
                    if(slot!=-1) {
            bullets[slot].update=40;
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y;
            bullets[slot].counter[0]=165-enemies[index].count;
            bullets[slot].value[4]=enemies[index].counter[0]==1?3.1415926535898:0.0;
            bullets[slot].value[0]=cos(bullets[slot].value[4])*12.0;
            bullets[slot].value[1]=sin(bullets[slot].value[4])*12.0;
            bullets[slot].value[2]=enemies[index].x+cos(bullets[slot].value[4])*184.0;
            bullets[slot].value[3]=enemies[index].y+sin(bullets[slot].value[4])*184.0;
            bullets[slot].value[4]+=3.1415926535898;
                    }
                }
            }
        }
        }
        if(enemies[index].count==enemies[index].counter[1]) {
            enemies[index].counter[0]*=-1;
            enemies[index].value[0]=enemies[index].counter[0]*120+192;
            enemies[index].count=-1;
        }
    }
}

void enemyBehavior53(int index)
{
    if(enemies[index].count>=20 && enemies[index].count<=100) {
        if(enemies[index].count%selectDifficulty(50,30,22,14,0,0)==0)
            createProjectileSpread(11,0,96,64,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(3,5,7,7,0,0),selectDifficulty(0.5,0.4,0.2,0.2,0.0,0.0),selectDifficulty(1.3,1.8,2.0,2.3,0.0,0.0),0.0,0,0,1,41);
    } else {
        enemies[index].x+=enemies[index].value[0];
        enemies[index].value[0]+=enemies[index].value[1];
        enemies[index].y+=4.0;
        if(enemies[index].x<-20.0 || 404.0<enemies[index].x) enemies[index].active=0;
    }
}

void enemyBehavior54(int index)
{
    if(enemies[index].count<=50) enemies[index].y+=enemies[index].value[0];
    else if(enemies[index].count<=90) {
        double angle=player.y<enemies[index].y?-1.5707963267949:1.5707963267949;
        if(enemies[index].count==60 && difficulty>=2) {
            scratchCounters[0]=12; scratchCounters[1]=18;
            createProjectileSpread(3,0,255,0,0,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.25,angle,1,2,1,41);
            if(difficulty==3) createProjectileSpread(0,0,255,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,1.75,angle,1,2,1,41);
        } else if(enemies[index].count==62) {
            scratchCounters[0]=10; scratchCounters[1]=16;
            createProjectileSpread(3,0,255,0,16,0,255,enemies[index].x+16.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.2,angle,1,2,1,41);
            createProjectileSpread(3,0,255,0,16,0,255,enemies[index].x-16.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.2,angle,1,2,1,41);
        } else if(enemies[index].count==64 && difficulty>=1) {
            scratchCounters[0]=8; scratchCounters[1]=14;
            createProjectileSpread(3,0,255,0,48,0,255,enemies[index].x+48.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.15,angle,1,2,1,41);
            createProjectileSpread(3,0,255,0,48,0,255,enemies[index].x-48.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.15,angle,1,2,1,41);
        } else if(enemies[index].count==66) {
            scratchCounters[0]=6; scratchCounters[1]=12;
            createProjectileSpread(3,0,255,0,96,0,255,enemies[index].x+96.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.1,angle,1,2,1,41);
            createProjectileSpread(3,0,255,0,96,0,255,enemies[index].x-96.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.1,angle,1,2,1,41);
        } else if(enemies[index].count==68) {
            scratchCounters[0]=4; scratchCounters[1]=10;
            createProjectileSpread(3,0,255,0,160,0,255,enemies[index].x+160.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.05,angle,1,2,1,41);
            createProjectileSpread(3,0,255,0,160,0,255,enemies[index].x-160.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0)*1.05,angle,1,2,1,41);
        } else if(enemies[index].count==70 && difficulty>=2) {
            scratchCounters[0]=2; scratchCounters[1]=8;
            createProjectileSpread(3,0,255,0,240,0,255,enemies[index].x+240.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0),angle,1,2,1,41);
            createProjectileSpread(3,0,255,0,240,0,255,enemies[index].x-240.0,enemies[index].y,1,0.0,selectDifficulty(1.4,1.6,2.0,2.4,0.0,0.0),angle,1,2,1,41);
        }
    } else {
        enemies[index].x+=enemies[index].value[1];
        if(enemies[index].x<-20.0 || 404.0<enemies[index].x) enemies[index].active=0;
    }
}

void enemyBehavior55(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
}

void enemyBehavior56(int enemyIndex)
{
    if(enemies[enemyIndex].count<=39) { enemies[enemyIndex].x+=enemies[enemyIndex].value[0]; enemies[enemyIndex].y+=enemies[enemyIndex].value[1]; }
    if(enemies[enemyIndex].count==26) {
        enemies[enemyIndex].unknown44=3; enemies[enemyIndex].unknown48=0; enemies[enemyIndex].unknown52=0;
    }
    if(enemies[enemyIndex].count==56) {
        double angle=atan2(player.y-enemies[enemyIndex].y,player.x-enemies[enemyIndex].x);
        for(int i=0;i<=3;i++) {
            int index=allocateProjectile(2,1,64,64,64,2,255,1,41);
            if(index!=-1) {
                bullets[index].update=42;
                bullets[index].x=enemies[enemyIndex].x; bullets[index].y=enemies[enemyIndex].y;
                bullets[index].moveX=cos(angle)*2.5;
                bullets[index].moveY=sin(angle)*2.5;
                bullets[index].value[0]=0.0; bullets[index].value[1]=enemies[enemyIndex].value[2]; bullets[index].value[2]=angle;
                bullets[index].clearProtection=1;
            }
            angle+=1.5707963267949;
        }
    } else if(enemies[enemyIndex].count==enemies[enemyIndex].counter[0]) {
        enemies[enemyIndex].count=-1;
        enemies[enemyIndex].value[0]=(nextSequenceValue(120.0)+132.0-enemies[enemyIndex].x)/40.0;
        enemies[enemyIndex].value[1]=(nextSequenceValue(40.0)+70.0-enemies[enemyIndex].y)/40.0;
    }
}

void enemyBehavior57(int enemyIndex)
{
    if(enemies[enemyIndex].count<=39) { enemies[enemyIndex].x+=enemies[enemyIndex].value[0]; enemies[enemyIndex].y+=enemies[enemyIndex].value[1]; }
    if(sceneFrame%60==0 || sceneFrame%60==30) {
        int index=allocateProjectile(2,1,64,64,64,2,255,1,41);
        if(index!=-1) {
            double angle;
            bullets[index].update=43;
            if(sceneFrame%60!=0) {
                angle=0.4-nextSequenceValue(800.0)*0.001;
                bullets[index].x=-16.0;
            } else {
                angle=nextSequenceValue(800.0)*0.001+2.7415926535898003;
                bullets[index].x=400.0;
            }
            bullets[index].y=nextSequenceValue(40.0)+130.0;
            bullets[index].moveX=cos(angle)*2.5; bullets[index].moveY=sin(angle)*2.5;
            bullets[index].value[0]=0.0; bullets[index].value[1]=enemies[enemyIndex].value[2]; bullets[index].value[2]=angle;
            bullets[index].clearProtection=1;
        }
    } else if(enemies[enemyIndex].count==enemies[enemyIndex].counter[0]) {
        enemies[enemyIndex].count=-1;
        enemies[enemyIndex].value[0]=(nextSequenceValue(120.0)+132.0-enemies[enemyIndex].x)/40.0;
        enemies[enemyIndex].value[1]=(nextSequenceValue(40.0)+70.0-enemies[enemyIndex].y)/40.0;
    }
}

void enemyBehavior58(int enemyIndex)
{
    if(enemies[enemyIndex].count==10) {
        enemies[enemyIndex].unknown44=3; enemies[enemyIndex].unknown48=0; enemies[enemyIndex].unknown52=0;
    }
    if(enemies[enemyIndex].count<=39) { enemies[enemyIndex].x+=enemies[enemyIndex].value[0]; enemies[enemyIndex].y+=enemies[enemyIndex].value[1]; }
    if(enemies[enemyIndex].count==40) {
        int index,intervalCount;
        double x,spacing;
        intervalCount=selectDifficulty(3,4,6,7,0,0);
        x=0.0+nextSequenceValue(32.0);
        spacing=352.0/intervalCount;
        for(int i=0;i<=intervalCount;i++) {
            index=allocateProjectile(2,1,64,64,64,2,255,1,41);
            if(index!=-1) {
                bullets[index].update=44; bullets[index].x=x; bullets[index].y=-10.0; bullets[index].moveY=0.0;
                bullets[index].value[0]=fabs(enemies[enemyIndex].x-bullets[index].x)*0.0008+0.06;
                bullets[index].clearProtection=1;
            }
            x+=spacing;
        }
    } else if(enemies[enemyIndex].count==220) {
        enemies[enemyIndex].count=-1;
        enemies[enemyIndex].value[0]=(nextSequenceValue(120.0)+132.0-enemies[enemyIndex].x)/40.0;
        enemies[enemyIndex].value[1]=(nextSequenceValue(40.0)+70.0-enemies[enemyIndex].y)/40.0;
    }
}

void enemyBehavior59(int index)
{
    int slot,color;
    if(enemies[index].count<=69) {
        enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
        if(enemies[index].count==62) {
            scratchValues[1]=scratchValues[1]<=192.0?384:0;
            createEffect(10,GetColor(0,0,255),scratchValues[1],448.0);
        }
    } else if(enemies[index].count==100) {
        enemies[index].value[2]=atan2(player.y-448.0,player.x-scratchValues[1]);
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,1,0.05,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==110) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.05,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==120) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.04,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==130) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,1,0.03,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==140) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,4,0.04,1.2,enemies[index].value[2],1,0,1,41);
        if(difficulty>=2) {
            scratchCounters[0]=1;
            scratchValues[10]=enemies[index].x-20.0+nextSequenceValue(40.0);
            scratchValues[11]=enemies[index].x-40.0+nextSequenceValue(80.0);
            scratchValues[12]=enemies[index].x-60.0+nextSequenceValue(120.0);
            scratchValues[13]=enemies[index].x-80.0+nextSequenceValue(160.0);
            scratchValues[14]=(enemies[index].x+192.0)/2.0-100.0+nextSequenceValue(200.0);
            scratchValues[15]=(enemies[index].x+192.0)/2.0-120.0+nextSequenceValue(240.0);
            scratchValues[16]=(enemies[index].x+192.0)/2.0-140.0+nextSequenceValue(280.0);
            scratchValues[17]=92.0+nextSequenceValue(200.0);
            scratchValues[18]=72.0+nextSequenceValue(240.0);
            scratchValues[19]=52.0+nextSequenceValue(280.0);
            scratchValues[20]=-60.0+nextSequenceValue(40.0);
            scratchValues[21]=30.0+nextSequenceValue(40.0);
            scratchValues[22]=120.0+nextSequenceValue(40.0);
            scratchValues[23]=210.0+nextSequenceValue(40.0);
            scratchValues[24]=300.0+nextSequenceValue(40.0);
            scratchValues[25]=390.0+nextSequenceValue(40.0);
            scratchValues[26]=480.0+nextSequenceValue(40.0);
            scratchValues[27]=300.0+nextSequenceValue(40.0);
            scratchValues[28]=390.0+nextSequenceValue(40.0);
            scratchValues[29]=480.0+nextSequenceValue(40.0);
        }
    } else if(enemies[index].count==150) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,6,0.045,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==160) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,8,0.05,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==170) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,3,0.04,1.2,enemies[index].value[2],1,0,1,41);
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,3,0.04,1.2,enemies[index].value[2]-0.18,1,0,1,41);
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,3,0.04,1.2,enemies[index].value[2]+0.18,1,0,1,41);
    } else if(enemies[index].count==180) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.03,1.2,enemies[index].value[2],1,0,1,41);
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.03,1.2,enemies[index].value[2]-0.23,1,0,1,41);
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.03,1.2,enemies[index].value[2]+0.23,1,0,1,41);
    } else if(enemies[index].count==190) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,1,0.03,1.2,enemies[index].value[2],1,0,1,41);
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,1,0.03,1.2,enemies[index].value[2]-0.28,1,0,1,41);
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,1,0.03,1.2,enemies[index].value[2]+0.28,1,0,1,41);
    } else if(enemies[index].count==200) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.05,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==210) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.09,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==220) {
        createProjectileSpread(12,0,0,0,180,0,255,scratchValues[1],448.0,2,0.12,1.2,enemies[index].value[2],1,0,1,41);
    } else if(enemies[index].count==enemies[index].counter[0]) {
        enemies[index].count=-1;
        enemies[index].value[0]=enemies[index].x<=192.0?(312.0-nextSequenceValue(60.0)-enemies[index].x)/70.0:(nextSequenceValue(60.0)+72.0-enemies[index].x)/70.0;
        enemies[index].value[1]=(nextSequenceValue(30.0)+140.0-enemies[index].y)/70.0;
    }
    if(sceneFrame%enemies[index].counter[1]==0) {
        double y=nextSequenceValue(60);
        color=250-(int)y*4;
        slot=allocateProjectile(5,2,color,color,color,0,255,0,41);
        if(slot!=-1) {
            bullets[slot].update=45; bullets[slot].x=enemies[index].x-80.0+nextSequenceValue(160.0); bullets[slot].y=y;
            double angle=degreesToRadians(nextSequenceValue(359.0));
            bullets[slot].moveX=cos(angle)*0.5; bullets[slot].moveY=sin(angle)*0.14;
        }
        y=nextSequenceValue(30)+15;
        color=250-(int)y*4;
        slot=allocateProjectile(5,2,color,color,color,0,255,0,41);
        if(slot!=-1) {
            bullets[slot].update=45; bullets[slot].x=enemies[index].x-40.0+nextSequenceValue(80.0); bullets[slot].y=y;
            double angle2=degreesToRadians(nextSequenceValue(359.0));
            bullets[slot].moveX=cos(angle2)*0.3; bullets[slot].moveY=sin(angle2)*0.1;
        }
    }
    scratchValues[0]+=0.051;
    if(difficulty>=2) {
        if(enemies[index].count>=180 && enemies[index].count<=209 && enemies[index].count%2==0) {
            int slot=allocateProjectile(0,1,255,255,200,2,128,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.0; bullets[slot].unknown60=1;
            }
            slot=allocateProjectile(0,0,255,255,200,2,128,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.333; bullets[slot].unknown60=1;
            }
            slot=allocateProjectile(0,0,255,255,200,2,128,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.666; bullets[slot].unknown60=1;
            }
        }
        else if(difficulty==3 && enemies[index].count>=220 && enemies[index].count<=249 && enemies[index].count%2==0) {
            int slot=allocateProjectile(0,1,255,255,200,2,128,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.0; bullets[slot].unknown60=1;
            }
            slot=allocateProjectile(0,0,255,255,200,2,128,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.333; bullets[slot].unknown60=1;
            }
            slot=allocateProjectile(0,0,255,255,200,2,128,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.666; bullets[slot].unknown60=1;
            }
        }
        else if(scratchCounters[0]==1 && enemies[index].count>=30 && enemies[index].count<=49 && enemies[index].count%2==0) {
            if(enemies[index].count==30) { enemies[index].unknown44=3; enemies[index].unknown48=0; enemies[index].unknown52=0; }
            int slot=allocateProjectile(2,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.0;
            }
            slot=allocateProjectile(2,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.333;
            }
            slot=allocateProjectile(2,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.666;
            }
            slot=allocateProjectile(1,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.0;
            }
            slot=allocateProjectile(1,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.333;
            }
            slot=allocateProjectile(1,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=46; bullets[slot].value[0]=0.666;
            }
        }
        else if(difficulty==3 && scratchCounters[0]==1 && enemies[index].count>=70 && enemies[index].count<=89 && enemies[index].count%2==0) {
            if(enemies[index].count==70) { enemies[index].unknown44=3; enemies[index].unknown48=0; enemies[index].unknown52=0; }
            int slot=allocateProjectile(2,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.0;
            }
            slot=allocateProjectile(2,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.333;
            }
            slot=allocateProjectile(2,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.666;
            }
            slot=allocateProjectile(1,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.0;
            }
            slot=allocateProjectile(1,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.333;
            }
            slot=allocateProjectile(1,1,255,255,200,2,255,0,41);
            if(slot!=-1) {
                bullets[slot].update=47; bullets[slot].value[0]=0.666;
            }
        }
    }
}

void enemyBehavior60(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
    if(enemies[index].count%scratchCounters[0]==0) {
        createProjectileSpread(3,0,255,0,255,0,255,enemies[index].x,enemies[index].y,3,2.0943951023932,scratchValues[2],enemies[index].value[2],1,1,1,41);
        enemies[index].value[2]+=0.35;
    }
    if(enemies[index].x<-30.0 || 414.0<enemies[index].x) enemies[index].active=0;
}

void enemyBehavior61(int index)
{
    enemies[index].x=enemies[index].value[0]+cos(enemies[index].value[2])*sin(enemies[index].value[3])*128.0;
    enemies[index].y=enemies[index].value[1]+sin(enemies[index].value[2])*sin(enemies[index].value[3])*128.0;
    approachValue(&enemies[index].value[0],player.x,60.0);
    enemies[index].value[2]+=(384.0-fabs(enemies[index].value[0]-player.x))*0.0001;
    enemies[index].value[3]+=0.009;
    if(enemies[index].value[0]>0.0 && enemies[index].count%enemies[index].counter[0]==0)
        createProjectileSpread(2,0,210,16,230,2,255,enemies[index].x,enemies[index].y,1,0.0,1.2,1.5707963267949,1,0,1,41);
    if(sceneFrame>=3600) {
        enemies[index].value[1]-=2.0;
        if(enemies[index].value[1]<-170.0) enemies[index].active=0;
    } else {
        if(enemies[index].value[1]<60.0) enemies[index].value[1]+=2.0;
    }
}

void enemyBehavior62(int index)
{
    enemies[index].x=enemies[index].value[0]+sin(enemies[index].value[1])*9.0;
    enemies[index].value[0]+=1.6; enemies[index].value[1]+=0.05;
    if(enemies[index].count%scratchCounters[0]==0) {
        createProjectileSpread(1,0,255,0,0,0,255,enemies[index].x,enemies[index].y,4,3.1415926535898,scratchValues[2],enemies[index].value[2],1,1,1,41);
        enemies[index].value[2]+=0.3;
    }
    if(424.0<enemies[index].x) enemies[index].active=0;
}

void enemyBehavior63(int index)
{
    enemies[index].y+=2.0;
    if(enemies[index].count%scratchCounters[0]==0 && enemies[index].y<268.0)
        createProjectileSpread(10,0,16,16,255,0,255,enemies[index].x,enemies[index].y,selectDifficulty(3,5,7,7,0,0),0.35,scratchValues[0],0.0,0,0,1,41);
    if(enemies[index].y>478.0) enemies[index].active=0;
}

void enemyBehavior64(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1]; enemies[index].value[1]+=enemies[index].value[2];
    if(enemies[index].count%scratchCounters[2]==0 && enemies[index].y<328.0)
        createProjectileSpread(16,0,100,200,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(2,2,4,4,0,0),selectDifficulty(3.1415926535898,3.1415926535898,1.5707963267949,1.5707963267949,0.0,0.0),scratchValues[0],selectDifficulty(0.0,0.0,0.78539816339745,0.78539816339745,0.0,0.0),1,2,1,41);
    if(enemies[index].x<-30.0 || 414.0<enemies[index].x) enemies[index].active=0;
}

void enemyBehavior65(int index)
{
    if(enemies[index].count<=50) {
        enemies[index].x-=enemies[index].value[0]; enemies[index].y+=2.5;
    } else if(enemies[index].count<=200) {
        if(enemies[index].count==100) { enemies[index].maxHealth=40; enemies[index].health=40; }
        if(enemies[index].count>=100 && enemies[index].count%selectDifficulty(60,50,35,20,0,0)==0)
            createProjectileSpread(11,0,(int)enemies[index].value[2],(int)enemies[index].value[3],(int)enemies[index].value[4],0,255,enemies[index].x,enemies[index].y,5,0.32,1.1,0.0,0,2,1,41);
    } else {
        enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
        if(enemies[index].x<-30.0 || 414.0<enemies[index].x || enemies[index].y<-30.0) enemies[index].active=0;
    }
}

void enemyBehavior66(int index)
{
    if(enemies[index].count<=50) enemies[index].y+=3.0;
    else if(enemies[index].count<=990) {
        if(enemies[index].count>=100) {
            if(enemies[index].count%enemies[index].counter[0]==0) {
                createProjectileSpread(1,1,255,0,0,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,selectDifficulty(2.4,2.7,3.0,3.3,0.0,0.0),enemies[index].value[0],1,0,1,41);
                createProjectileSpread(0,3,0,255,255,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,selectDifficulty(2.1,2.4,2.7,3.0,0.0,0.0),enemies[index].value[0]*2.0,1,0,1,41);
                enemies[index].value[0]-=0.15;
            }
            if(enemies[index].count%enemies[index].counter[1]==0)
                createProjectileSpread(11,2,170,0,255,0,255,enemies[index].x,enemies[index].y,1,0.0,selectDifficulty(3.1,3.4,3.7,4.0,0.0,0.0),0.0,0,0,1,41);
        }
    } else {
        enemies[index].x-=2.0; enemies[index].y+=0.8;
        if(enemies[index].x<-30.0) enemies[index].active=0;
    }
}

void enemyBehavior67(int index)
{
    if(enemies[index].count<=99) {
        approachValue(&enemies[index].x,192.0,20.0); approachValue(&enemies[index].y,80.0,30.0);
    } else if(enemies[index].count<=1200) {
        approachValue(&enemies[index].x,player.x,40.0);
        if(enemies[index].count>=100 && enemies[index].count%enemies[index].counter[0]==0) {
            createProjectileSpread(3,0,128,0,0,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,1.5,enemies[index].value[0],0,51,1,41);
            enemies[index].value[0]-=0.3;
        }
    } else if(enemies[index].count>=1350) {
        approachValue(&enemies[index].x,434.0,50.0); approachValue(&enemies[index].y,10.0,20.0);
        enemies[index].x+=0.2;
        if(enemies[index].x>414.0) enemies[index].active=0;
    }
}

void enemyBehavior68(int index)
{
    approachValue(&enemies[index].x,192.0+sin(enemies[index].value[0])*60.0+sin(enemies[index].value[1]*0.3)*30.0,50.0);
    approachValue(&enemies[index].y,80.0+sin(enemies[index].value[0]*0.2)*20.0+sin(enemies[index].value[1])*20.0,20.0);
    enemies[index].value[0]+=0.01; enemies[index].value[1]+=0.006;
    int slot;
    if(enemies[index].count%120<=enemies[index].counter[0]) {
        if(enemies[index].count%enemies[index].counter[1]==0) {
            slot=allocateProjectile(21,0,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=nextSequenceValue(3840.0)*0.1; bullets[slot].y=enemies[index].y; bullets[slot].moveX=0.0;
                bullets[slot].moveY=player.y>=enemies[index].y?1.2:-1.2;
                bullets[slot].update=52; bullets[slot].counter[0]=0;
            }
            slot=allocateProjectile(21,0,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=nextSequenceValue(3840.0)*0.1; bullets[slot].y=enemies[index].y; bullets[slot].moveX=0.0;
                bullets[slot].moveY=player.y>=enemies[index].y?1.2:-1.2;
                bullets[slot].update=52; bullets[slot].counter[0]=1;
            }
        }
        if(enemies[index].count%enemies[index].counter[2]==1) {
            slot=allocateProjectile(21,0,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=nextSequenceValue(3840.0)*0.1; bullets[slot].y=enemies[index].y; bullets[slot].moveX=0.0;
                bullets[slot].moveY=player.y>=enemies[index].y?1.2:-1.2;
                bullets[slot].update=52; bullets[slot].counter[0]=0;
            }
            slot=allocateProjectile(21,0,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=nextSequenceValue(3840.0)*0.1; bullets[slot].y=enemies[index].y; bullets[slot].moveX=0.0;
                bullets[slot].moveY=player.y>=enemies[index].y?1.2:-1.2;
                bullets[slot].update=52; bullets[slot].counter[0]=1;
            }
        }
    }
    if(sceneFrame%100==0) { scratchCounters[3]=1-scratchCounters[3]; soundRequests[44]=1; }
}

void enemyBehavior69(int index)
{
    if(enemies[index].count%enemies[index].counter[0]==0)
        createProjectileSpread(2,0,210,16,230,2,255,enemies[index].x,enemies[index].y,selectDifficulty(1,3,5,5,0,0),selectDifficulty(0.0,1.5707963267949,0.78539816339745,0.78539816339745,0.0,0.0),1.2,enemies[index].value[0],1,0,1,41);
    if(sceneFrame>=3300) {
        if(enemies[index].x<192.0) {
            enemies[index].x-=0.5; if(enemies[index].x<-30.0) enemies[index].active=0;
        } else {
            enemies[index].x+=0.5; if(enemies[index].x>414.0) enemies[index].active=0;
        }
    } else approachValue(&enemies[index].y,player.y,100.0);
}

void enemyBehavior70(int index)
{
    int count=enemies[index].count%enemies[index].counter[0];
    if(count<=30) {
        if(count%10==0 && enemies[index].counter[1]==1)
            createProjectileSpread(10,0,255,255,0,0,255,enemies[index].x,enemies[index].y,1,0.0,enemies[index].value[2],0.0,0,0,1,41);
    } else {
        enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
    }
    if(enemies[index].x<-30.0 || 414.0<enemies[index].x) enemies[index].active=0;
}

void enemyBehavior71(int index)
{
    enemies[index].y+=1.0+enemies[index].value[0]; enemies[index].value[0]*=0.97;
    if(enemies[index].count%enemies[index].counter[0]==0 && enemies[index].count<418)
        createProjectileSpread(0,0,255,0,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(1,2,3,3,0,0),0.32,2.0,3.1415926535898,0,51,1,41);
    if(enemies[index].y>478.0) enemies[index].active=0;
}

void enemyBehavior72(int index)
{
    if(enemies[index].count<=100) {
        enemies[index].x+=enemies[index].value[1]*50.0; enemies[index].y+=1.4;
    } else if(enemies[index].count>=160 && enemies[index].count<=1200) {
        if(enemies[index].count%enemies[index].counter[0]==0) {
            createProjectileSpread(1,0,(enemies[index].counter[1]!=-1?255:0),255,(enemies[index].counter[1]==-1?255:0),0,255,enemies[index].x+cos(enemies[index].value[0])*64.0,enemies[index].y+sin(enemies[index].value[0])*64.0,1,0.0,1.2,0.0,0,53,1,41);
            createProjectileSpread(1,0,(enemies[index].counter[1]!=-1?255:0),255,(enemies[index].counter[1]==-1?255:0),0,255,enemies[index].x+cos(enemies[index].value[0]+3.1415926535898)*64.0,enemies[index].y+sin(enemies[index].value[0]+3.1415926535898)*64.0,1,0.0,1.2,0.0,0,53,1,41);
        }
        enemies[index].value[0]+=enemies[index].value[1];
    } else if(enemies[index].count>=1300) {
        enemies[index].x+=enemies[index].value[1]*25.0; enemies[index].y-=1.2;
        if(enemies[index].y<-30.0) enemies[index].active=0;
    }
}

void enemyBehavior73(int index)
{
    enemies[index].x=192.0+sin(enemies[index].value[0])*enemies[index].value[2];
    approachValue(&enemies[index].y,enemies[index].value[1],enemies[index].value[3]);
    enemies[index].value[0]+=0.06; enemies[index].value[2]*=0.98;
    if(bossState.specialDisplayValue<=254) { bossState.specialDisplayValue+=2; if(bossState.specialDisplayValue>=256) bossState.specialDisplayValue=255; }
}

void enemyBehavior74(int index)
{
    approachValue(&enemies[index].x,192.0+sin(enemies[index].value[0])*90.0+sin(enemies[index].value[1]*0.3)*30.0,50.0);
    approachValue(&enemies[index].y,100.0-sin(enemies[index].value[0]*0.2)*20.0+sin(enemies[index].value[1])*20.0,20.0);
    enemies[index].value[0]+=0.01; enemies[index].value[1]+=0.006;
    if(enemies[index].count%enemies[index].counter[0]==0) {
        int bulletIndex;
        int color=nextSequenceValue(1);
        for(double x=0.0-nextSequenceValue(160.0)*0.1;x<=400.0;x+=enemies[index].value[2]) {
            if(difficulty<=1) {
                bulletIndex=allocateProjectile(21,0,scratchCounters[10+color*10],scratchCounters[11+color*10],scratchCounters[12+color*10],0,255,1,41);
                if(bulletIndex!=-1) {
                    bullets[bulletIndex].x=x; bullets[bulletIndex].y=enemies[index].y; bullets[bulletIndex].moveX=0.0;
                    bullets[bulletIndex].moveY=player.y>=enemies[index].y?1.2:-1.2;
                    bullets[bulletIndex].update=52; bullets[bulletIndex].counter[0]=color;
                }
                x+=enemies[index].value[2];
                bulletIndex=allocateProjectile(21,0,scratchCounters[10+color*10],scratchCounters[11+color*10],scratchCounters[12+color*10],0,255,1,41);
                if(bulletIndex!=-1) {
                    bullets[bulletIndex].x=x; bullets[bulletIndex].y=enemies[index].y; bullets[bulletIndex].moveX=0.0;
                    bullets[bulletIndex].moveY=player.y>=enemies[index].y?1.2:-1.2;
                    bullets[bulletIndex].update=52; bullets[bulletIndex].counter[0]=color;
                }
                color=1-color;
            } else {
                bulletIndex=allocateProjectile(21,0,scratchCounters[10+color*10],scratchCounters[11+color*10],scratchCounters[12+color*10],0,255,1,41);
                if(bulletIndex!=-1) {
                    bullets[bulletIndex].x=x; bullets[bulletIndex].y=enemies[index].y; bullets[bulletIndex].moveX=0.0;
                    bullets[bulletIndex].moveY=player.y>=enemies[index].y?1.2:-1.2;
                    bullets[bulletIndex].update=52; bullets[bulletIndex].counter[0]=color;
                }
                color=1-color;
            }
        }
    }
    if(sceneFrame%100==0) { scratchCounters[3]=1-scratchCounters[3]; soundRequests[44]=1; }
}

void enemyBehavior75(int index)
{
    approachValue(&enemies[index].x,192.0-sin(enemies[index].value[0])*60.0+sin(enemies[index].value[1]*0.3)*30.0,50.0);
    approachValue(&enemies[index].y,100.0+sin(enemies[index].value[0]*0.2)*20.0+sin(enemies[index].value[1])*20.0,20.0);
    enemies[index].value[0]+=0.01; enemies[index].value[1]+=0.006;
    if(enemies[index].count>=100 && enemies[index].count%enemies[index].counter[0]==0) {
            int slot=allocateProjectile(21,0,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=player.x; bullets[slot].y=enemies[index].y; bullets[slot].moveX=0.0;
                bullets[slot].moveY=player.y>=enemies[index].y?enemies[index].value[2]:-enemies[index].value[2];
                bullets[slot].update=52; bullets[slot].counter[0]=0;
            }
    }
    if(enemies[index].count%enemies[index].counter[1]==0) {
        int slot=allocateProjectile(21,0,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
        if(slot!=-1) {
            bullets[slot].x=nextSequenceValue(4000.0)*0.1+(-8.0); bullets[slot].y=enemies[index].y;
            bullets[slot].moveX=nextSequenceValue(200.0)*0.001+(-0.1);
            bullets[slot].moveY=player.y>=enemies[index].y?enemies[index].value[3]:-enemies[index].value[3];
            bullets[slot].update=52; bullets[slot].counter[0]=1;
        }
    }
    if(enemies[index].count%enemies[index].counter[2]==0) {
        int slot=allocateProjectile(21,0,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
        if(slot!=-1) {
            bullets[slot].x=nextSequenceValue(4000.0)*0.1+(-8.0); bullets[slot].y=enemies[index].y;
            bullets[slot].moveX=nextSequenceValue(200.0)*0.001+(-0.1);
            bullets[slot].moveY=player.y>=enemies[index].y?enemies[index].value[3]:-enemies[index].value[3];
            bullets[slot].update=52; bullets[slot].counter[0]=1;
        }
    }
    if(sceneFrame%100==0) { scratchCounters[3]=1-scratchCounters[3]; soundRequests[44]=1; }
}

void enemyBehavior76(int index)
{
    if(enemies[index].count%enemies[index].counter[0]==0) {
        int child;
        double angle=0.0;
        for(int i=0;i<=enemies[index].counter[1];i++) {
            child=allocateProjectile(21,0,scratchCounters[10],scratchCounters[11],scratchCounters[12],0,255,1,41);
            if(child!=-1) {
                bullets[child].x=192.0; bullets[child].y=224.0; bullets[child].update=54;
                bullets[child].value[0]=enemies[index].value[0]+angle;
                bullets[child].value[1]=scratchValues[0]; bullets[child].value[2]=0.0; bullets[child].value[3]=scratchValues[2]; bullets[child].counter[0]=0;
            }
            angle+=enemies[index].value[2];
        }
        enemies[index].value[0]+=enemies[index].value[3];
    } else if(enemies[index].count%enemies[index].counter[0]==6) {
        int child;
        double angle=0.0;
        for(int i=0;i<=enemies[index].counter[1];i++) {
            child=allocateProjectile(21,0,scratchCounters[20],scratchCounters[21],scratchCounters[22],0,255,1,41);
            if(child!=-1) {
                bullets[child].x=192.0; bullets[child].y=224.0; bullets[child].update=54;
                bullets[child].value[0]=enemies[index].value[1]-angle;
                bullets[child].value[1]=scratchValues[1]; bullets[child].value[2]=0.0; bullets[child].value[3]=scratchValues[2]; bullets[child].counter[0]=1;
            }
            angle+=enemies[index].value[2];
        }
        enemies[index].value[1]+=enemies[index].value[4];
    }
    if(sceneFrame%100==0) { scratchCounters[3]=1-scratchCounters[3]; soundRequests[44]=1; }
}

void enemyBehavior77(int index)
{
    approachValue(&enemies[index].x,enemies[index].value[0],40.0); approachValue(&enemies[index].y,enemies[index].value[1],20.0);
    if(enemies[index].count%200==199) {
        enemies[index].value[0]=player.x>=192.0?212.0+nextSequenceValue(60.0):172.0-nextSequenceValue(60.0);
        enemies[index].value[1]=nextSequenceValue(30.0)+60.0;
    }
}

void enemyBehavior78(int index)
{
    approachValue(&enemies[index].x,enemies[index].value[0],60.0); approachValue(&enemies[index].y,enemies[index].value[1],20.0);
    if(enemies[index].count%282==281) {
        enemies[index].value[0]=nextSequenceValue(160.0)+112.0;
        enemies[index].value[1]=nextSequenceValue(40.0)+40.0;
    }
}

void enemyBehavior79(int index)
{
    if(enemies[index].count>=1900) {
        approachValue(&enemies[index].x,backgroundValues[5],30.0); approachValue(&enemies[index].y,backgroundValues[6],30.0);
        if(enemies[index].count==1990) enemies[index].active=0;
    } else if(enemies[index].count>=50) {
            if(enemies[index].count%scratchCounters[3]==0) {
                int slot=allocateProjectile(2,1,enemies[index].counter[0],enemies[index].counter[1],enemies[index].counter[2],2,255,1,41);
                if(slot!=-1) {
                    bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=68; bullets[slot].counter[0]=180; bullets[slot].counter[1]=2360;
                    bullets[slot].value[0]=(player.x-enemies[index].x)/bullets[slot].counter[0];
                    bullets[slot].value[1]=(player.y-enemies[index].y)/bullets[slot].counter[0];
                    bullets[slot].clearProtection=1;
                }
            }
            if(enemies[index].count%scratchCounters[4]==0 && difficulty>=1)
                createProjectileSpread(10,2,enemies[index].counter[0],enemies[index].counter[1],enemies[index].counter[2],0,255,enemies[index].x,enemies[index].y,selectDifficulty(4,4,5,7,0,0),selectDifficulty(0.5,0.5,0.4,0.35,0.0,0.0),1.4,0.0,0,1,1,41);
    } else {
        approachValue(&enemies[index].x,enemies[index].value[0],20.0); approachValue(&enemies[index].y,enemies[index].value[1],20.0);
    }
}

void enemyBehavior80(int index)
{
    enemies[index].x=backgroundValues[5]+sin(enemies[index].value[0])*32.0;
    enemies[index].y+=enemies[index].counter[1]*0.8; enemies[index].value[0]+=enemies[index].counter[1]*0.035;
    if(enemies[index].y<-80.0 || enemies[index].y>528.0) enemies[index].active=0;
    else if(enemies[index].count%enemies[index].counter[0]==8) {
        int slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
        if(slot!=-1) {
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=69; bullets[slot].counter[1]=enemies[index].count+3250; bullets[slot].clearProtection=1;
        }
    }
}

void enemyBehavior81(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y-=1.3;
    if(enemies[index].x<-20.0 || enemies[index].x>404.0) enemies[index].active=0;
    else if(enemies[index].count==40 || (enemies[index].count==100 && difficulty>=1)) {
        double speed=selectDifficulty(2.7,2.7,3.15,3.6,0.0,0.0);
        scratchValues[0]=nextSequenceValue(1)!=0?1.5707963267949:-1.5707963267949;
        int n=selectDifficulty(11,11,15,19,0,0);
        for(int i=0;i<=n;i++) {
            scratchCounters[0]=-i;
            createProjectileSpread(15,2,128,24,8,2,255,enemies[index].x,enemies[index].y,1,0.0,speed,0.0,0,70,0,41);
        }
        scratchValues[0]+=3.1415926535898;
        for(int i=0;i<=n;i++) {
            scratchCounters[0]=-i;
            createProjectileSpread(15,2,8,24,128,2,255,enemies[index].x,enemies[index].y,1,0.0,speed,0.0,0,70,0,41);
        }
    }
}

void enemyBehavior82(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
    enemies[index].value[0]*=1.005; enemies[index].value[1]*=1.005;
    if(enemies[index].x<-80.0 || enemies[index].x>464.0 || enemies[index].y<-80.0 || enemies[index].y>528.0) enemies[index].active=0;
    else if(enemies[index].count%enemies[index].counter[0]==0) {
        int slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
        if(slot!=-1) {
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=69; bullets[slot].counter[1]=enemies[index].count+4300; bullets[slot].clearProtection=1;
        }
    }
}

void enemyBehavior83(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
    if(enemies[index].x<-80.0 || enemies[index].x>464.0 || enemies[index].y<-80.0 || enemies[index].y>528.0) enemies[index].active=0;
    else if(enemies[index].count%enemies[index].counter[0]==enemies[index].counter[1]) {
        int slot=allocateProjectile(0,1,0,0,255,0,255,1,41);
        if(slot!=-1) {
            bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=69; bullets[slot].counter[1]=enemies[index].count+9000; bullets[slot].clearProtection=1;
        }
    }
}

void enemyBehavior84(int index)
{
    enemies[index].x=backgroundValues[5]; enemies[index].y=backgroundValues[6];
    if(sceneFrame==5540) enemies[index].active=0;
    else if(enemies[index].count%2==0) {
        createProjectileSpread(9,2,255,16,16,2,255,enemies[index].x,enemies[index].y,1,0.0,3.5,enemies[index].value[0]-2.0943951023932,1,0,0,41);
        createProjectileSpread(9,2,16,255,16,2,255,enemies[index].x,enemies[index].y,1,0.0,3.5,enemies[index].value[0],1,0,0,41);
        createProjectileSpread(9,2,16,16,255,2,255,enemies[index].x,enemies[index].y,1,0.0,3.5,enemies[index].value[0]+2.0943951023932,1,0,0,41);
        enemies[index].value[0]+=0.032;
    }
}

void enemyBehavior85(int index)
{
    enemies[index].x=backgroundValues[5]; enemies[index].y=backgroundValues[6];
    if(enemies[index].counter[0]==1) {
        if(enemies[index].count%120==0) {
            int slot;
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=0.00;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=0.25;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=-0.25;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=0.50;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=-0.50;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=0.75;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=-0.75;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=1.00;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=-1.00;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-2.00; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=0.00;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=0.25;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=-0.25;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=0.50;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=-0.50;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=0.75;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=-0.75;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=1.00;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=-1.00;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,128,128,128,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=2.00; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.75; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.50; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.25; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.00; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.75; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.50; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.25; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.00; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-0.25; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-0.50; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-0.75; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.00; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.25; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.50; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.75; bullets[slot].value[1]=1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.75; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.50; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.25; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-1.00; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,255,0,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-0.75; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-0.50; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=-0.25; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.00; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.25; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,255,0,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.50; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=0.75; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.00; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.25; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.50; bullets[slot].value[1]=-1.25;
            }
            slot=allocateProjectile(1,1,0,0,255,0,255,1,41);
            if(slot!=-1) {
                bullets[slot].x=enemies[index].x; bullets[slot].y=enemies[index].y; bullets[slot].update=71;
                bullets[slot].value[0]=1.75; bullets[slot].value[1]=-1.25;
            }
        }
        if(difficulty>=1) {
            if(enemies[index].count%enemies[index].counter[1]==0)
                createProjectileSpread(0,2,0,0,0,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,1.2,enemies[index].value[0],1,0,1,41);
            if(enemies[index].count%enemies[index].counter[2]==0)
                createProjectileSpread(0,2,200,200,200,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,1.6,enemies[index].value[1],1,0,1,41);
        }
        enemies[index].value[0]-=0.015; enemies[index].value[1]+=0.016;
    }
}

void enemyBehavior86(int index)
{
    approachValue(&enemies[index].x,enemies[index].value[0],20.0); approachValue(&enemies[index].y,enemies[index].value[1],20.0);
    if(enemies[index].count==40) {
        createEffect(13,GetColor(255,255,255),player.x,player.y);
        enemies[index].unknown44=3; enemies[index].unknown48=0; enemies[index].unknown52=0;
    } else if(enemies[index].count==80) {
        double rotationAngle=nextSequenceValue(6283.0)*0.001;
        int r,g,b;
        int bulletIndex;
        double theta;
        for(int i=0;i<=8;i++) {
            if(i%3==0) { r=255; g=0; b=0; }
            else if(i%3==1) { r=0; g=255; b=0; }
            else { r=0; g=0; b=255; }
            theta=i*0.6981317007977333+rotationAngle;
            bulletIndex=allocateProjectile(2,1,r,g,b,2,255,1,41);
            if(bulletIndex!=-1) {
                bullets[bulletIndex].value[0]=player.x; bullets[bulletIndex].value[1]=player.y;
                bullets[bulletIndex].value[2]=theta; bullets[bulletIndex].value[3]=224.0; bullets[bulletIndex].value[4]=enemies[index].value[2]; bullets[bulletIndex].value[5]=theta;
                bullets[bulletIndex].counter[0]=i*100; bullets[bulletIndex].counter[1]=r; bullets[bulletIndex].counter[2]=g; bullets[bulletIndex].counter[3]=b;
                bullets[bulletIndex].x=bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                bullets[bulletIndex].y=bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                bullets[bulletIndex].update=72; bullets[bulletIndex].clearProtection=1;
            }
        }
    } else if(enemies[index].count==enemies[index].counter[0]) {
        enemies[index].count=0; enemies[index].value[0]=player.x; enemies[index].value[1]=nextSequenceValue(400.0)*0.1+80.0; enemies[index].value[2]*=-1.0;
    }
}

void enemyBehavior87(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
    if(enemies[index].x<-30.0 || enemies[index].x>414.0 || enemies[index].y<-30.0 || enemies[index].y>478.0) enemies[index].active=0;
    else if(enemies[index].count%scratchCounters[2]==0 && enemies[index].count<=scratchCounters[3])
        createProjectileSpread(10,0,0,0,255,0,255,enemies[index].x,enemies[index].y,4,1.5707963267949,scratchValues[1],0.78539816339745,0,2,1,41);
}

void enemyBehavior88(int index)
{
    enemies[index].x+=enemies[index].value[0]; enemies[index].y+=enemies[index].value[1];
    if(enemies[index].x<-30.0 || enemies[index].x>414.0 || enemies[index].y<-30.0 || enemies[index].y>478.0) enemies[index].active=0;
    else if(enemies[index].count%(scratchCounters[2]*2)==0 && enemies[index].count<=scratchCounters[3])
        createProjectileSpread(10,0,0,255,0,0,255,enemies[index].x,enemies[index].y,selectDifficulty(8,9,10,11,0,0),6.2831853071796/selectDifficulty(8,9,10,11,0,0),scratchValues[1],nextSequenceValue(6283.0)*0.001,1,2,1,41);
}

void enemyBehavior89(int index)
{
    enemies[index].x=backgroundValues[5]+cos(enemies[index].value[0])*enemies[index].value[1];
    enemies[index].y=backgroundValues[6]+sin(enemies[index].value[0])*enemies[index].value[1];
    enemies[index].value[1]-=1.9;
    if(enemies[index].value[1]<=0.0) enemies[index].active=0;
    else {
        if(enemies[index].count%(scratchCounters[2]+20)==0 && 0.0<=enemies[index].x && enemies[index].x<=384.0 && 0.0<=enemies[index].y && enemies[index].y<=448.0) {
            if(difficulty==0) {
                createProjectileSpread(4,1,255,255,0,0,255,enemies[index].x,enemies[index].y,1,0.0,0.3,3.1415926535898,0,2,1,41);
                createProjectileSpread(10,2,255,0,0,0,255,enemies[index].x,enemies[index].y,3,2.0943951023932,scratchValues[1],0.0,0,2,1,41);
            } else if(difficulty==1) {
                createProjectileSpread(4,1,255,255,0,0,255,enemies[index].x,enemies[index].y,3,2.0943951023932,0.3,3.1415926535898,0,2,1,41);
                createProjectileSpread(10,2,255,0,0,0,255,enemies[index].x,enemies[index].y,3,2.0943951023932,scratchValues[1],0.0,0,2,1,41);
            } else if(difficulty==1) {
                createProjectileSpread(4,1,255,255,0,0,255,enemies[index].x,enemies[index].y,3,2.0943951023932,0.3,3.1415926535898,0,2,1,41);
                createProjectileSpread(10,2,255,0,0,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,scratchValues[1],0.0,0,2,1,41);
            } else {
                createProjectileSpread(4,1,255,255,0,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,0.3,0.0,0,2,1,41);
                createProjectileSpread(10,2,255,0,0,0,255,enemies[index].x,enemies[index].y,5,1.2566370614359201,scratchValues[1],0.0,0,2,1,41);
            }
        }
    }
}

void enemyBehavior90(int i)
{
    approachValue(&enemies[i].x,enemies[i].value[0],enemies[i].value[2]);
    approachValue(&enemies[i].y,enemies[i].value[1],enemies[i].value[2]);
    approachValue(&enemies[i].value[2],20.0,30.0);
}

void enemyBehavior91(int i)
{
    enemies[i].x=cos(cos(enemies[i].value[0])*1.5+(-1.5707963267949))*160.0+192.0;
    enemies[i].y=sin(cos(enemies[i].value[0])*1.5+(-1.5707963267949))*160.0+180.0;
    enemies[i].value[0]+=0.02;
}

void enemyBehavior92(int i)
{
    enemies[i].x=cos(enemies[i].value[0])*160.0+192.0;
    enemies[i].y=sin(enemies[i].value[0])*160.0+224.0;
    approachValue(&enemies[i].value[0],enemies[i].value[1],40.0);
    if(enemies[i].count%60==0) enemies[i].value[1]-=0.6283185307179601;
}

void enemyBehavior93(int i)
{
    if(difficulty<=1) {
        if(enemies[i].counter[0]==0) {
            approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,140.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==60) {
                enemies[i].counter[0]=1;
                enemies[i].value[2]=120.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=-8.0-nextSequenceValue(320.0)*0.05;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=76;
                    bullets[bullet].value[0]=1.9;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==1) {
            approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==180) {
                enemies[i].counter[0]=2;
                enemies[i].value[2]=40.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
            }
        }
        else if(enemies[i].counter[0]==2) {
            approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,140.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==60) {
                enemies[i].counter[0]=3;
                enemies[i].value[2]=120.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=nextSequenceValue(320.0)*0.05+392.0;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=76;
                    bullets[bullet].value[0]=-1.9;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==3) {
            approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==180) {
                enemies[i].counter[0]=0;
                enemies[i].value[2]=40.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
            }
        }
    }
    else if(difficulty==2) {
        if(enemies[i].counter[0]==0) {
            approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,140.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==60) {
                enemies[i].counter[0]=1;
                enemies[i].value[2]=20.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=-8.0-nextSequenceValue(80.0)*0.05;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=77;
                    bullets[bullet].value[0]=8.4;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].counter[0]=3;
                    bullets[bullet].counter[1]=nextSequenceValue(1);
                    bullets[bullet].counter[2]=3;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==1) {
            approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],10.0,20.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==40) {
                enemies[i].counter[0]=2;
                enemies[i].value[2]=20.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=nextSequenceValue(80.0)*0.05+392.0;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=77;
                    bullets[bullet].value[0]=-8.4;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].counter[0]=3;
                    bullets[bullet].counter[1]=nextSequenceValue(1);
                    bullets[bullet].counter[2]=3;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==2) {
            approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],10.0,20.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==40) {
                enemies[i].counter[0]=3;
                enemies[i].value[2]=100.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=-8.0-nextSequenceValue(320.0)*0.05;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=77;
                    bullets[bullet].value[0]=2.35;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].counter[0]=6;
                    bullets[bullet].counter[1]=nextSequenceValue(1);
                    bullets[bullet].counter[2]=8;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==3) {
            approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==160) {
                enemies[i].counter[0]=4;
                enemies[i].value[2]=40.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
            }
        }
        else if(enemies[i].counter[0]==4) {
            approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,140.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==60) {
                enemies[i].counter[0]=5;
                enemies[i].value[2]=20.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=nextSequenceValue(80.0)*0.05+392.0;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=77;
                    bullets[bullet].value[0]=-8.4;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].counter[0]=3;
                    bullets[bullet].counter[1]=nextSequenceValue(1);
                    bullets[bullet].counter[2]=3;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==5) {
            approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],10.0,20.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==40) {
                enemies[i].counter[0]=6;
                enemies[i].value[2]=20.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=-8.0-nextSequenceValue(80.0)*0.05;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=77;
                    bullets[bullet].value[0]=8.4;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].counter[0]=3;
                    bullets[bullet].counter[1]=nextSequenceValue(1);
                    bullets[bullet].counter[2]=3;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==6) {
            approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],10.0,20.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==40) {
                enemies[i].counter[0]=7;
                enemies[i].value[2]=100.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
                int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].x=nextSequenceValue(320.0)*0.05+392.0;
                    bullets[bullet].y=-30.0;
                    bullets[bullet].update=77;
                    bullets[bullet].value[0]=-2.35;
                    bullets[bullet].value[1]=0.2;
                    bullets[bullet].counter[0]=6;
                    bullets[bullet].counter[1]=nextSequenceValue(1);
                    bullets[bullet].counter[2]=8;
                    bullets[bullet].clearProtection=1;
                }
            }
        }
        else if(enemies[i].counter[0]==7) {
            approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
            approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
            approachValue(&enemies[i].value[2],20.0,30.0);
            approachValue(&enemies[i].value[3],20.0,20.0);
            if(enemies[i].count==160) {
                enemies[i].counter[0]=0;
                enemies[i].value[2]=40.0;
                enemies[i].value[3]=40.0;
                enemies[i].count=0;
            }
        }
    }
    else if(enemies[i].counter[0]==0) {
        approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,140.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,30.0);
        approachValue(&enemies[i].value[3],10.0,20.0);
        if(enemies[i].count==30) {
            enemies[i].counter[0]=1;
            enemies[i].value[2]=120.0;
            enemies[i].value[3]=40.0;
            enemies[i].count=0;
            int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
            if(bullet!=-1) {
                bullets[bullet].x=-8.0-nextSequenceValue(320.0)*0.05;
                bullets[bullet].y=-20.0;
                bullets[bullet].update=78;
                bullets[bullet].value[1]=0.2;
                bullets[bullet].value[3]=1.5707963267949;
                bullets[bullet].counter[1]=nextSequenceValue(1);
                bullets[bullet].counter[3]=0;
                bullets[bullet].clearProtection=1;
            }
        }
    }
    else if(enemies[i].counter[0]==1) {
        approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,30.0);
        approachValue(&enemies[i].value[3],10.0,20.0);
        if(enemies[i].count==140) {
            enemies[i].counter[0]=2;
            enemies[i].value[2]=40.0;
            enemies[i].value[3]=40.0;
            enemies[i].count=0;
        }
    }
    else if(enemies[i].counter[0]==2) {
        approachValue(&enemies[i].x,244.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,20.0);
        approachValue(&enemies[i].value[3],10.0,30.0);
        if(enemies[i].count==30) {
            enemies[i].counter[0]=3;
            enemies[i].value[2]=40.0;
            enemies[i].value[3]=120.0;
            enemies[i].count=0;
            int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
            if(bullet!=-1) {
                bullets[bullet].x=404.0;
                bullets[bullet].y=-8.0-nextSequenceValue(320.0)*0.05;
                bullets[bullet].update=78;
                bullets[bullet].value[0]=0.0;
                bullets[bullet].value[2]=2.5;
                bullets[bullet].value[1]=0.2;
                bullets[bullet].value[3]=3.1415926535898;
                bullets[bullet].counter[1]=nextSequenceValue(1);
                bullets[bullet].counter[3]=1;
                bullets[bullet].clearProtection=1;
            }
        }
    }
    else if(enemies[i].counter[0]==3) {
        approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,418.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,20.0);
        approachValue(&enemies[i].value[3],10.0,30.0);
        if(enemies[i].count==140) {
            enemies[i].counter[0]=4;
            enemies[i].value[2]=40.0;
            enemies[i].value[3]=40.0;
            enemies[i].count=0;
        }
    }
    else if(enemies[i].counter[0]==4) {
        approachValue(&enemies[i].x,354.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,308.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,30.0);
        approachValue(&enemies[i].value[3],10.0,20.0);
        if(enemies[i].count==30) {
            enemies[i].counter[0]=5;
            enemies[i].value[2]=120.0;
            enemies[i].value[3]=40.0;
            enemies[i].count=0;
            int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
            if(bullet!=-1) {
                bullets[bullet].x=nextSequenceValue(320.0)*0.05+392.0;
                bullets[bullet].y=478.0;
                bullets[bullet].update=78;
                bullets[bullet].value[0]=-1.9;
                bullets[bullet].value[2]=0.0;
                bullets[bullet].value[1]=0.2;
                bullets[bullet].value[3]=-1.5707963267949;
                bullets[bullet].counter[1]=nextSequenceValue(1);
                bullets[bullet].counter[3]=2;
                bullets[bullet].clearProtection=1;
            }
        }
    }
    else if(enemies[i].counter[0]==5) {
        approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,418.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,30.0);
        approachValue(&enemies[i].value[3],10.0,20.0);
        if(enemies[i].count==140) {
            enemies[i].counter[0]=6;
            enemies[i].value[2]=40.0;
            enemies[i].value[3]=40.0;
            enemies[i].count=0;
        }
    }
    else if(enemies[i].counter[0]==6) {
        approachValue(&enemies[i].x,140.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,418.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,20.0);
        approachValue(&enemies[i].value[3],10.0,30.0);
        if(enemies[i].count==30) {
            enemies[i].counter[0]=7;
            enemies[i].value[2]=40.0;
            enemies[i].value[3]=120.0;
            enemies[i].count=0;
            int bullet=allocateProjectile(0,0,0,0,0,0,255,0,41);
            if(bullet!=-1) {
                bullets[bullet].x=-20.0;
                bullets[bullet].y=nextSequenceValue(320.0)*0.05+456.0;
                bullets[bullet].update=78;
                bullets[bullet].value[0]=0.0;
                bullets[bullet].value[2]=-2.5;
                bullets[bullet].value[1]=0.2;
                bullets[bullet].value[3]=0.0;
                bullets[bullet].counter[1]=nextSequenceValue(1);
                bullets[bullet].counter[3]=3;
                bullets[bullet].clearProtection=1;
            }
        }
    }
    else if(enemies[i].counter[0]==7) {
        approachValue(&enemies[i].x,30.0,enemies[i].value[2]);
        approachValue(&enemies[i].y,30.0,enemies[i].value[3]);
        approachValue(&enemies[i].value[2],10.0,20.0);
        approachValue(&enemies[i].value[3],10.0,30.0);
        if(enemies[i].count==140) {
            enemies[i].counter[0]=0;
            enemies[i].value[2]=40.0;
            enemies[i].value[3]=40.0;
            enemies[i].count=0;
        }
    }
}

void enemyBehavior94(int i)
{
    enemies[i].x=sin(enemies[i].value[2])*170.0+192.0;
    enemies[i].y=sin(enemies[i].value[1])*80.0+100.0;
    enemies[i].value[0]+=0.002;
    enemies[i].value[2]+=sin(enemies[i].value[0])*0.0045+0.007;
    enemies[i].value[1]+=0.008;
    if(enemies[i].count%24==0) {
        double theta=nextSequenceValue(6283.0)*0.001;
        int slot=allocateProjectile(0,0,128,255,128,0,255,0,41);
        if(slot!=-1) {
            bullets[slot].value[0]=theta;
            bullets[slot].value[1]=nextSequenceValue(512.0)+(-64.0);
            bullets[slot].x=sin(bullets[slot].value[0])*64.0;
            bullets[slot].y=-8.0;
            bullets[slot].update=79;
        }
        slot=allocateProjectile(0,0,128,255,128,0,255,0,41);
        if(slot!=-1) {
            bullets[slot].value[0]=theta+3.1415926535898;
            bullets[slot].value[1]=nextSequenceValue(512.0)+(-64.0);
            bullets[slot].x=sin(bullets[slot].value[0])*64.0;
            bullets[slot].y=-8.0;
            bullets[slot].update=79;
        }
    }
}

void enemyBehavior95(int i)
{
    double angle=sin(enemies[i].value[0])*3.1415926535898*2.0;
    enemies[i].x=sin(angle)*180.0+192.0;
    enemies[i].y=224.0-cos(angle)*180.0;
    enemies[i].value[0]+=0.01512;
    if(enemies[i].count%3==0) {
        int bullet=allocateProjectile(3,2,255,255,0,0,255,1,41);
        if(bullet!=-1) {
            bullets[bullet].x=enemies[i].x;
            bullets[bullet].y=enemies[i].y;
            angle=atan2(224.0-bullets[bullet].y,192.0-bullets[bullet].x);
            bullets[bullet].moveX=cos(angle)*1.2;
            bullets[bullet].moveY=sin(angle)*1.2;
            bullets[bullet].counter[0]=120;
            bullets[bullet].counter[1]=180;
            bullets[bullet].update=81;
        }
    }
}

void enemyBehavior96(int i)
{
    enemies[i].x=cos(enemies[i].value[0])*(scratchValues[0]+scratchValues[1])+192.0-cos((scratchValues[0]+scratchValues[1])/scratchValues[1]*enemies[i].value[1])*scratchValues[2];
    enemies[i].y=sin(enemies[i].value[0])*(scratchValues[0]+scratchValues[1])+112.0-sin((scratchValues[0]+scratchValues[1])/scratchValues[1]*enemies[i].value[1])*scratchValues[2];
    enemies[i].value[0]+=0.011*enemies[i].value[2];
    enemies[i].value[1]+=0.024*enemies[i].value[2];
    if(enemies[i].value[2]<1.0) enemies[i].value[2]+=0.0015;
    if(enemies[i].count%3==0) {
        int bullet=allocateProjectile(12,0,255,64,64,0,255,1,41);
        if(bullet!=-1) {
            bullets[bullet].x=enemies[i].x;
            bullets[bullet].y=enemies[i].y;
            bullets[bullet].moveX=cos(scratchValues[3])*2.2;
            bullets[bullet].moveY=sin(scratchValues[3])*2.2;
            bullets[bullet].angle=scratchValues[3];
            bullets[bullet].counter[0]=500;
            bullets[bullet].counter[1]=540;
            bullets[bullet].update=81;
        }
    }
    scratchValues[3]-=0.06;
    if(enemies[i].count>=300 && enemies[i].count%40==0)
        createProjectileSpread(10,0,0,200,30,0,255,192.0,112.0,5,1.2566370614359201,2.0,0.0,0,0,1,41);
}

void enemyBehavior97(int i)
{
    if(enemies[i].counter[0]==0) {
        enemies[i].y-=enemies[i].value[1];
        enemies[i].value[1]+=0.08;
        createProjectileSpread(4,0,0,0,255,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(200.0)*0.01+(-1.0),0,0,1,41);
        createProjectileSpread(4,0,0,0,255,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(160.0)*0.01+(-0.8),0,0,1,41);
        if(enemies[i].y<-150.0) {
            enemies[i].counter[0]=1;
            enemies[i].x=534.0;
            enemies[i].y=20.0;
            enemies[i].value[0]=2.5;
            enemies[i].value[1]=0.0;
        }
    }
    else if(enemies[i].counter[0]==1) {
        enemies[i].x-=enemies[i].value[0];
        enemies[i].y+=enemies[i].value[1];
        enemies[i].value[0]+=0.032;
        enemies[i].value[1]+=0.05;
        createProjectileSpread(4,0,0,255,0,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(180.0)*0.01+(-0.9),1,0,1,41);
        if(sceneFrame%4==0)
            createProjectileSpread(4,0,0,255,0,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(220.0)*0.01+(-1.1),1,0,1,41);
        else if(sceneFrame%4==2)
            createProjectileSpread(4,0,0,255,0,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(140.0)*0.01+(-0.7),1,0,1,41);
        if(enemies[i].x<-150.0) {
            enemies[i].counter[0]=2;
            enemies[i].x=-150.0;
            enemies[i].y=20.0;
            enemies[i].value[0]=2.5;
            enemies[i].value[1]=0.0;
        }
    }
    else if(enemies[i].counter[0]==2) {
        enemies[i].x+=enemies[i].value[0];
        enemies[i].y+=enemies[i].value[1];
        enemies[i].value[0]+=0.032;
        enemies[i].value[1]+=0.05;
        createProjectileSpread(4,0,255,0,0,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(180.0)*0.01+2.2415926535898003,1,0,1,41);
        if(sceneFrame%4==0)
            createProjectileSpread(4,0,255,0,0,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(220.0)*0.01+2.0415926535898,1,0,1,41);
        else if(sceneFrame%4==2)
            createProjectileSpread(4,0,255,0,0,0,255,enemies[i].x,enemies[i].y,1,0.2,1.0+nextSequenceValue(200.0)*0.001,nextSequenceValue(140.0)*0.01+2.4415926535898,1,0,1,41);
        if(enemies[i].x>534.0) {
            enemies[i].counter[0]=3;
            enemies[i].x=192.0;
            enemies[i].y=-150.0;
            enemies[i].value[0]=0.0;
            enemies[i].value[1]=10.0;
            createProjectileSpread(1,0,255,255,0,0,255,192.0,-16.0,25,0.13,1.35,1.5707963267949,1,0,0,41);
            createProjectileSpread(1,0,255,255,0,0,255,192.0,-64.0,26,0.11,1.58,1.5707963267949,1,0,0,41);
        }
    }
    else if(enemies[i].counter[0]==3) {
        enemies[i].y+=enemies[i].value[1];
        enemies[i].value[1]*=0.96;
        if(enemies[i].value[1]<=0.02) {
            enemies[i].counter[0]=0;
            enemies[i].value[0]=0.0;
            enemies[i].value[1]=0.0;
        }
    }
}

void enemyBehavior98(int i)
{
    if(enemies[i].counter[0]==0) {
        approachValue(&enemies[i].x,-160.0,10.0);
        if(enemies[i].x<=-150.0) {
            enemies[i].counter[0]=1;
            enemies[i].y=64.0;
            enemies[i].value[0]=96.0;
            bubbles[enemies[i].counter[1]*4].counter[0]=2;
        }
    }
    else if(enemies[i].counter[0]==1) {
        approachValue(&enemies[i].x,enemies[i].value[0],10.0);
        if(enemies[i].x>=enemies[i].value[0]-0.1) {
            enemies[i].counter[0]=2;
            enemies[i].value[0]=192.0;
            bubbles[enemies[i].counter[1]*4+1].counter[0]=2;
        }
    }
    else if(enemies[i].counter[0]==2) {
        approachValue(&enemies[i].x,enemies[i].value[0],10.0);
        if(enemies[i].x>=enemies[i].value[0]-0.1) {
            enemies[i].counter[0]=3;
            enemies[i].value[0]=288.0;
            bubbles[enemies[i].counter[1]*4+2].counter[0]=2;
        }
    }
    else if(enemies[i].counter[0]==3) {
        approachValue(&enemies[i].x,enemies[i].value[0],10.0);
        if(enemies[i].x>=enemies[i].value[0]-0.1) enemies[i].counter[0]=4;
    }
    else if(enemies[i].counter[0]==4) {
        approachValue(&enemies[i].x,544.0,10.0);
        if(enemies[i].x>=534.0) {
            enemies[i].counter[0]=5;
            enemies[i].y=408.0;
            for(int j=0;j<=3;j++) {
                for(int k=0;k<=3;k++) bubbles[k+j*4].value[0]-=82.0;
            }
            if(difficulty>=1) {
                bubbles[20].active=1;
                soundRequests[18]=1;
                bubbles[20].x=192.0;
                bubbles[20].y=418.0;
                bubbles[20].radius=0.0;
                bubbles[20].targetRadius=48.0;
                bubbles[20].update=84;
                bubbles[20].rangeMarker=0;
                bubbles[20].counter[0]=0;
                bubbles[20].red=0.9;
                bubbles[20].green=0.9;
                bubbles[20].blue=0.9;
                if(difficulty>=2) {
                    bubbles[21].active=1;
                    bubbles[21].x=256.0;
                    bubbles[21].y=418.0;
                    bubbles[21].radius=0.0;
                    bubbles[21].targetRadius=48.0;
                    bubbles[21].update=84;
                    bubbles[21].rangeMarker=0;
                    bubbles[21].counter[0]=0;
                    bubbles[21].red=0.9;
                    bubbles[21].green=0.9;
                    bubbles[21].blue=0.9;
                    if(difficulty==3) {
                        bubbles[22].active=1;
                        bubbles[22].x=320.0;
                        bubbles[22].y=418.0;
                        bubbles[22].radius=0.0;
                        bubbles[22].targetRadius=48.0;
                        bubbles[22].update=84;
                        bubbles[22].rangeMarker=0;
                        bubbles[22].counter[0]=0;
                        bubbles[22].red=0.9;
                        bubbles[22].green=0.9;
                        bubbles[22].blue=0.9;
                    }
                }
            }
        }
    }
    else if(enemies[i].counter[0]==5) {
        approachValue(&enemies[i].x,192.0,20.0);
        if(enemies[i].x<=193.0) {
            enemies[i].counter[0]=10;
            enemies[i].counter[1]++;
            if(enemies[i].counter[1]==4) enemies[i].counter[1]=0;
        }
    }
    else if(enemies[i].counter[0]==10) {
        approachValue(&enemies[i].x,544.0,10.0);
        if(enemies[i].x>=534.0) {
            enemies[i].counter[0]=11;
            enemies[i].y=64.0;
            enemies[i].value[0]=336.0;
            bubbles[enemies[i].counter[1]*4+3].counter[0]=2;
        }
    }
    else if(enemies[i].counter[0]==11) {
        approachValue(&enemies[i].x,enemies[i].value[0],10.0);
        if(enemies[i].x<=enemies[i].value[0]+0.1) {
            enemies[i].counter[0]=12;
            enemies[i].value[0]=240.0;
            bubbles[enemies[i].counter[1]*4+2].counter[0]=2;
        }
    }
    else if(enemies[i].counter[0]==12) {
        approachValue(&enemies[i].x,enemies[i].value[0],10.0);
        if(enemies[i].x<=enemies[i].value[0]+0.1) {
            enemies[i].counter[0]=13;
            enemies[i].value[0]=144.0;
            bubbles[enemies[i].counter[1]*4+1].counter[0]=2;
        }
    }
    else if(enemies[i].counter[0]==13) {
        approachValue(&enemies[i].x,enemies[i].value[0],10.0);
        if(enemies[i].x<=enemies[i].value[0]+0.1) {
            enemies[i].counter[0]=14;
            enemies[i].value[0]=48.0;
            bubbles[enemies[i].counter[1]*4].counter[0]=2;
        }
    }
    else if(enemies[i].counter[0]==14) {
        approachValue(&enemies[i].x,enemies[i].value[0],10.0);
        if(enemies[i].x<=enemies[i].value[0]+0.1) enemies[i].counter[0]=15;
    }
    else if(enemies[i].counter[0]==15) {
        approachValue(&enemies[i].x,-160.0,10.0);
        if(enemies[i].x<=-150.0) {
            enemies[i].counter[0]=16;
            enemies[i].y=408.0;
            for(int j=0;j<=3;j++) {
                for(int k=0;k<=3;k++) bubbles[k+j*4].value[0]-=82.0;
            }
            if(difficulty>=1) {
                bubbles[20].active=1;
                soundRequests[18]=1;
                bubbles[20].x=192.0;
                bubbles[20].y=418.0;
                bubbles[20].radius=0.0;
                bubbles[20].targetRadius=48.0;
                bubbles[20].update=84;
                bubbles[20].rangeMarker=0;
                bubbles[20].counter[0]=0;
                bubbles[20].red=0.9;
                bubbles[20].green=0.9;
                bubbles[20].blue=0.9;
                if(difficulty>=2) {
                    bubbles[21].active=1;
                    bubbles[21].x=128.0;
                    bubbles[21].y=418.0;
                    bubbles[21].radius=0.0;
                    bubbles[21].targetRadius=48.0;
                    bubbles[21].update=84;
                    bubbles[21].rangeMarker=0;
                    bubbles[21].counter[0]=0;
                    bubbles[21].red=0.9;
                    bubbles[21].green=0.9;
                    bubbles[21].blue=0.9;
                    if(difficulty==3) {
                        bubbles[22].active=1;
                        bubbles[22].x=64.0;
                        bubbles[22].y=418.0;
                        bubbles[22].radius=0.0;
                        bubbles[22].targetRadius=48.0;
                        bubbles[22].update=84;
                        bubbles[22].rangeMarker=0;
                        bubbles[22].counter[0]=0;
                        bubbles[22].red=0.9;
                        bubbles[22].green=0.9;
                        bubbles[22].blue=0.9;
                    }
                }
            }
        }
    }
    else if(enemies[i].counter[0]==16) {
        approachValue(&enemies[i].x,192.0,20.0);
        if(enemies[i].x>=191.0) {
            enemies[i].counter[0]=0;
            enemies[i].counter[1]++;
            if(enemies[i].counter[1]==4) enemies[i].counter[1]=0;
        }
    }
}

void enemyBehavior99(int i)
{
    if(enemies[i].count<=119) {
        approachValue(&enemies[i].x,192.0,20.0);
        approachValue(&enemies[i].y,224.0,120-enemies[i].count);
    }
    else if(enemies[i].count>=1600) {
        enemies[i].x-=3.5;
        approachValue(&enemies[i].y,enemies[i].y+10.0,60.0);
        if(enemies[i].x<-20.0) enemies[i].active=0;
    }
    else {
        if(enemies[i].count%120==0 || enemies[i].count%120==10 || enemies[i].count%120==20 || enemies[i].count%120==30) {
            if(enemies[i].count%120==0) {
                enemies[i].value[0]=nextSequenceValue(6283.0)*0.001;
                enemies[i].value[1]*=-1.8;
            }
            enemies[i].value[0]+=enemies[i].value[1];
            int bulletIndex;
            for(int j=0;j<enemies[i].counter[0];j++) {
                bulletIndex=allocateProjectile(1,0,64,64,255,0,255,1,41);
                if(bulletIndex!=-1) {
                    bullets[bulletIndex].value[0]=enemies[i].x;
                    bullets[bulletIndex].value[1]=enemies[i].y;
                    bullets[bulletIndex].counter[0]=60;
                    bullets[bulletIndex].counter[1]=40;
                    bullets[bulletIndex].value[2]=enemies[i].value[0]+6.2831853071796/enemies[i].counter[0]*j;
                    bullets[bulletIndex].value[3]=48.0;
                    bullets[bulletIndex].value[4]=-2.6;
                    bullets[bulletIndex].value[5]=0.0;
                    bullets[bulletIndex].update=85;
                    bullets[bulletIndex].x=bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                    bullets[bulletIndex].y=bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                }
            }
        }
    }
}

void enemyBehavior100(int i)
{
    enemies[i].x+=enemies[i].value[0];
    if(enemies[i].count<=20) enemies[i].value[0]*=0.96;
    if(enemies[i].count==30) {
        createProjectileSpread(10,0,96,96,255,0,255,enemies[i].x,enemies[i].y,scratchCounters[2],scratchValues[2],scratchValues[1],0.0,0,2,1,41);
        createProjectileSpread(10,0,96,96,255,0,255,enemies[i].x,enemies[i].y,scratchCounters[3],-scratchValues[2],scratchValues[1]-0.2,0.0,0,2,1,41);
    }
    if(enemies[i].x<-20.0 || enemies[i].x>404.0) enemies[i].active=0;
}

void enemyBehavior101(int i)
{
    enemies[i].y+=enemies[i].value[0];
    enemies[i].value[0]-=enemies[i].value[1];
    if(enemies[i].value[0]<=0.0 && enemies[i].counter[0]==0) {
        enemies[i].counter[0]=1;
        if(enemies[i].counter[1]==0) {
            if(difficulty==3) createProjectileSpread(1,0,0,0,255,0,255,enemies[i].x,enemies[i].y,1,0.0,1.0,0.0,0,0,1,41);
            createProjectileSpread(1,0,64,0,255,0,255,enemies[i].x,enemies[i].y,1,0.0,1.5,0.0,0,0,1,41);
            createProjectileSpread(1,0,128,0,255,0,255,enemies[i].x,enemies[i].y,1,0.0,2.0,0.0,0,0,1,41);
            if(difficulty>=1) {
                createProjectileSpread(1,0,192,0,255,0,255,enemies[i].x,enemies[i].y,1,0.0,2.5,0.0,0,0,1,41);
                if(difficulty>=2) createProjectileSpread(1,0,255,0,255,0,255,enemies[i].x,enemies[i].y,1,0.0,3.0,0.0,0,0,1,41);
            }
        }
        else {
            if(difficulty>=1) {
                if(difficulty>=2) {
                    if(difficulty==3) createProjectileSpread(20,0,0,255,255,0,255,enemies[i].x,enemies[i].y,2,1.2,3.02907079,0.0,0,0,1,41);
                    createProjectileSpread(20,0,0,192,255,0,255,enemies[i].x,enemies[i].y,2,0.9,2.77639852,0.0,0,0,1,41);
                }
                createProjectileSpread(20,0,0,128,255,0,255,enemies[i].x,enemies[i].y,2,0.6,2.616879,0.0,0,0,1,41);
            }
            createProjectileSpread(20,0,0,64,255,0,255,enemies[i].x,enemies[i].y,2,0.3,2.52839111,0.0,0,0,1,41);
            createProjectileSpread(20,0,0,0,255,0,255,enemies[i].x,enemies[i].y,1,0.0,2.5,0.0,0,0,1,41);
        }
    }
    if(enemies[i].y<-20.0) enemies[i].active=0;
}

void enemyBehavior102(int i)
{
    enemies[i].x-=enemies[i].value[0];
    if(enemies[i].count%enemies[i].counter[0]==0) {
        createProjectileSpread(0,0,128,128,255,0,255,enemies[i].x,enemies[i].y,1,0.0,scratchValues[0],nextSequenceValue(450.0)/1000.0+1.4207963267949002,1,0,1,41);
        createProjectileSpread(0,0,128,128,255,0,255,enemies[i].x,enemies[i].y,1,0.0,scratchValues[0],-1.4207963267949002-nextSequenceValue(450.0)/1000.0,1,0,1,41);
    }
    if(enemies[i].x<-20.0) enemies[i].active=0;
}

void enemyBehavior103(int i)
{
    enemies[i].x+=enemies[i].value[0];
    if(enemies[i].count%enemies[i].counter[0]==0) {
        createProjectileSpread(0,0,255,128,128,0,255,enemies[i].x,enemies[i].y,1,0.0,scratchValues[0],1.7207963267949-nextSequenceValue(450.0)/1000.0,1,0,1,41);
        createProjectileSpread(0,0,255,128,128,0,255,enemies[i].x,enemies[i].y,1,0.0,scratchValues[0],nextSequenceValue(450.0)/1000.0+(-1.7207963267949),1,0,1,41);
    }
    if(enemies[i].x>404.0) enemies[i].active=0;
}

void enemyBehavior104(int i)
{
    if(enemies[i].count<=119) {
        approachValue(&enemies[i].x,192.0,20.0);
        approachValue(&enemies[i].y,224.0,120-enemies[i].count);
    }
    else if(enemies[i].count>=1600) {
        enemies[i].x+=3.5;
        approachValue(&enemies[i].y,enemies[i].y+10.0,60.0);
        if(enemies[i].x>404.0) enemies[i].active=0;
    }
    else {
        if(enemies[i].count%enemies[i].counter[0]==0) {
            int bulletIndex;
            for(int j=0;j<=2;j++) {
                for(int k=0;k<=7;k++) {
                    bulletIndex=allocateProjectile(1,0,64,255,64,0,255,1,41);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].value[0]=enemies[i].x;
                        bullets[bulletIndex].value[1]=enemies[i].y;
                        bullets[bulletIndex].counter[0]=60;
                        bullets[bulletIndex].counter[1]=40;
                        bullets[bulletIndex].value[2]=enemies[i].value[0]+j*2.0943951023932-k*0.1;
                        bullets[bulletIndex].value[3]=48.0;
                        bullets[bulletIndex].value[4]=-2.8;
                        bullets[bulletIndex].value[5]=0.0;
                        bullets[bulletIndex].update=85;
                        bullets[bulletIndex].x=bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                        bullets[bulletIndex].y=bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                    }
                }
            }
            enemies[i].value[0]-=0.65;
        }
    }
}

void enemyBehavior105(int i)
{
    if(enemies[i].count<=119) {
        approachValue(&enemies[i].x,192.0,20.0);
        approachValue(&enemies[i].y,224.0,120-enemies[i].count);
    }
    else if(enemies[i].count>=2000) {
        enemies[i].x-=3.5;
        approachValue(&enemies[i].y,enemies[i].y+10.0,60.0);
        if(enemies[i].x<-20.0) enemies[i].active=0;
    }
    else {
        if(enemies[i].count%enemies[i].counter[0]==0) {
            int bulletIndex;
            double angle=nextSequenceValue(6283.0)*0.001;
            for(int j=0;j<scratchCounters[1];j++) {
                if(j%2==0) {
                    bulletIndex=allocateProjectile(1,0,255,64,64,0,255,1,41);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].value[0]=enemies[i].x;
                        bullets[bulletIndex].value[1]=enemies[i].y;
                        bullets[bulletIndex].counter[0]=110;
                        bullets[bulletIndex].counter[1]=40;
                        bullets[bulletIndex].value[2]=6.2831853071796/scratchCounters[1]*j+angle;
                        bullets[bulletIndex].value[3]=48.0;
                        bullets[bulletIndex].value[4]=-3.2;
                        bullets[bulletIndex].value[5]=0.0;
                        bullets[bulletIndex].update=85;
                        bullets[bulletIndex].x=bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                        bullets[bulletIndex].y=bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                    }
                }
                else {
                    bulletIndex=allocateProjectile(1,0,255,255,0,0,255,1,41);
                    if(bulletIndex!=-1) {
                        bullets[bulletIndex].value[0]=enemies[i].x;
                        bullets[bulletIndex].value[1]=enemies[i].y;
                        bullets[bulletIndex].counter[0]=110;
                        bullets[bulletIndex].counter[1]=80;
                        bullets[bulletIndex].value[2]=6.2831853071796/scratchCounters[1]*j+angle;
                        bullets[bulletIndex].value[3]=48.0;
                        bullets[bulletIndex].value[4]=-1.6;
                        bullets[bulletIndex].value[5]=0.0;
                        bullets[bulletIndex].update=85;
                        bullets[bulletIndex].x=bullets[bulletIndex].value[0]+cos(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                        bullets[bulletIndex].y=bullets[bulletIndex].value[1]+sin(bullets[bulletIndex].value[2])*bullets[bulletIndex].value[3];
                    }
                }
            }
        }
    }
}

void enemyBehavior106(int i)
{
    enemies[i].x=sin(enemies[i].value[0])*130.0+192.0+sin(enemies[i].value[2])*50.0;
    enemies[i].value[0]+=enemies[i].value[1];
    enemies[i].value[2]+=enemies[i].value[3];
    if(enemies[i].value[1]<0.0112) enemies[i].value[1]+=0.00002;
    if(enemies[i].value[3]<0.007) enemies[i].value[3]+=0.00002;
    if(enemies[i].count%6==0) {
        double x=enemies[i].x;
        if(x>392.0) x-=400.0;
        if(x<-8.0) x+=400.0;
        int r,g,b;
        int child;
        for(int j=0;j<=11;j++) {
            switch(j) {
            case 0: r=255;g=0;b=128;break;
            case 1: r=255;g=0;b=0;break;
            case 2: r=255;g=128;b=0;break;
            case 3: r=255;g=255;b=0;break;
            case 4: r=128;g=255;b=0;break;
            case 5: r=0;g=255;b=0;break;
            case 6: r=0;g=255;b=128;break;
            case 7: r=0;g=255;b=255;break;
            case 8: r=0;g=128;b=255;break;
            case 9: r=0;g=0;b=255;break;
            case 10:r=128;g=0;b=255;break;
            case 11:r=255;g=0;b=255;break;
            }
            child=allocateProjectile(21,0,r,g,b,0,255,0,41);
            if(child!=-1) {
                bullets[child].x=x;
                bullets[child].y=-8.0;
                bullets[child].value[0]=1.9;
                bullets[child].update=90;
                bullets[child].counter[0]=j==0;
            }
            x+=33.0;
            if(x>392.0) x-=400.0;
        }
    }
    if(sceneFrame%30==0) {
        scratchCounters[3]=1-scratchCounters[3];
        soundRequests[44]=1;
        if(scratchCounters[3]==0) {
            bossState.specialDisplayValue=0;
            bossState.specialStatus=1;
        }
    }
    if(scratchCounters[3]==1) {
        int safe=1;
        for(int j=0;j<3000;j++) {
            if(bullets[j].active==1 && bullets[j].counter[0]==1 &&
               circlesOverlap(bullets[j].x,bullets[j].y,player.x,player.y,28.0,1.0)) {
                safe=0;
                break;
            }
        }
        bossState.specialDisplayValue=safe?0:255;
        bossState.specialStatus=safe;
    }
}

void enemyBehavior107(int i)
{
    int bullet;
    enemies[i].x=sin(enemies[i].value[0])*150.0+192.0;
    enemies[i].y=sin(enemies[i].value[2])*40.0+70.0;
    enemies[i].value[0]+=enemies[i].value[1];
    enemies[i].value[2]+=enemies[i].value[3];
    if(enemies[i].value[1]<0.009) enemies[i].value[1]+=0.00002;
    if(enemies[i].value[3]<0.005) enemies[i].value[3]+=0.00002;
    scratchValues[0]=(enemies[i].x-player.x)/384.0*50.0;
    scratchValues[1]+=1.0;
    if(scratchValues[1]==6.0) scratchValues[1]=-6.0;
    if(enemies[i].count%140==0) {
        scratchCounters[0]=1-scratchCounters[0];
        if(scratchCounters[0]==0) {
            for(double x=nextSequenceValue(1600.0)/100.0+(-16.0);x<=400.0;x+=12.0) {
                bullet=allocateProjectile(21,0,255,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].counter[1]=1;
                    bullets[bullet].value[1]=-58.0;
                    bullets[bullet].value[2]=x;
                    bullets[bullet].x=bullets[bullet].value[2]+bullets[bullet].counter[1]*scratchValues[1];
                    bullets[bullet].y=bullets[bullet].value[1]+bullets[bullet].counter[1]*scratchValues[0];
                    bullets[bullet].value[0]=0.9;
                    bullets[bullet].update=91;
                    bullets[bullet].counter[0]=0;
                }
            }
        }
        for(double x=400.0-nextSequenceValue(1600.0)/100.0;x>=-16.0;x-=12.0) {
            bullet=allocateProjectile(21,0,0,0,255,0,255,0,41);
            if(bullet!=-1) {
                bullets[bullet].counter[1]=-1;
                bullets[bullet].value[1]=-58.0;
                bullets[bullet].value[2]=x;
                bullets[bullet].x=bullets[bullet].value[2]+bullets[bullet].counter[1]*scratchValues[1];
                bullets[bullet].y=bullets[bullet].value[1]+bullets[bullet].counter[1]*scratchValues[0];
                bullets[bullet].value[0]=0.9;
                bullets[bullet].update=91;
                bullets[bullet].counter[0]=1;
            }
        }
        if(scratchCounters[0]==1) {
            for(double x=nextSequenceValue(1600.0)/100.0+(-16.0);x<=400.0;x+=12.0) {
                bullet=allocateProjectile(21,0,255,0,0,0,255,0,41);
                if(bullet!=-1) {
                    bullets[bullet].counter[1]=1;
                    bullets[bullet].value[1]=-58.0;
                    bullets[bullet].value[2]=x;
                    bullets[bullet].x=bullets[bullet].value[2]+bullets[bullet].counter[1]*scratchValues[1];
                    bullets[bullet].y=bullets[bullet].value[1]+bullets[bullet].counter[1]*scratchValues[0];
                    bullets[bullet].value[0]=0.9;
                    bullets[bullet].update=91;
                    bullets[bullet].counter[0]=0;
                }
            }
        }
    }
    if(sceneFrame%50==0) {
        scratchCounters[3]=1-scratchCounters[3];
        soundRequests[44]=1;
    }
    if(enemies[i].count>=240 && fabs(scratchValues[0])<=4.0) {
        bossState.specialDisplayValue=255;
        bossState.specialStatus=0;
    }
    else {
        bossState.specialDisplayValue=0;
        bossState.specialStatus=1;
    }
}

void enemyBehavior108(int i)
{
    enemies[i].x=cos(scratchValues[0])*scratchValues[1]+192.0;
    enemies[i].y=sin(scratchValues[0])*scratchValues[1]+224.0;
    if(CheckStatePadOrKey(configpad.slow)>0) {
        if(scratchValues[3]<0.02) scratchValues[3]+=0.00005;
        scratchValues[0]-=scratchValues[3];
    }
    else {
        if(scratchValues[3]>0.0035) scratchValues[3]-=0.00005;
        scratchValues[0]-=scratchValues[3];
    }
    scratchValues[1]+=scratchValues[2];
    scratchValues[2]*=0.97;
    if(enemies[i].count%10==0) {
        int r,g,b;
        int child;
        for(int j=0;j<=11;j++) {
            switch(j) {
            case 0:r=255;g=0;b=255;break;
            case 1:r=255;g=0;b=128;break;
            case 2:r=255;g=0;b=0;break;
            case 3:r=255;g=128;b=0;break;
            case 4:r=255;g=255;b=0;break;
            case 5:r=128;g=255;b=0;break;
            case 6:r=0;g=255;b=0;break;
            case 7:r=0;g=255;b=128;break;
            case 8:r=0;g=255;b=255;break;
            case 9:r=0;g=128;b=255;break;
            case 10:r=0;g=0;b=255;break;
            case 11:r=128;g=0;b=255;break;
            }
            child=allocateProjectile(0,1,r,g,b,0,255,0,41);
            if(child!=-1) {
                bullets[child].value[0]=j*0.5235987755983-0.26179938779915+nextSequenceValue(2094.0)/4000.0;
                bullets[child].value[1]=36.0;
                bullets[child].value[2]=nextSequenceValue(1000.0)/1000.0+1.7;
                bullets[child].x=cos(scratchValues[0]+bullets[child].value[0])*bullets[child].value[1]+192.0;
                bullets[child].y=sin(scratchValues[0]+bullets[child].value[0])*bullets[child].value[1]+224.0;
                bullets[child].update=92;
                bullets[child].counter[0]=j;
            }
        }
    }
    if(sceneFrame%10==0) {
        if(++scratchCounters[3]==12) scratchCounters[3]=0;
    }
    if(fabs(atan2(enemies[i].y-224.0,enemies[i].x-192.0)-atan2(224.0-player.y,192.0-player.x))<=0.5235987755983) {
        bossState.specialDisplayValue=255;
        bossState.specialStatus=0;
    }
    else {
        bossState.specialDisplayValue=0;
        bossState.specialStatus=1;
    }
}

void enemyBehavior109(int i)
{
    approachValue(&enemies[i].x,enemies[i].value[0],20.0);
    approachValue(&enemies[i].y,enemies[i].value[1],20.0);
    if(enemies[i].count==40) {
        if(enemies[i].counter[0]==1) createEffect(12,GetColor(0,0,255),enemies[i].x,enemies[i].y);
        else createEffect(12,GetColor(255,0,0),enemies[i].x,enemies[i].y);
        enemies[i].unknown44=3;
        enemies[i].unknown48=0;
        enemies[i].unknown52=0;
    }
    else if(enemies[i].count==80) {
        enemies[i].unknown44=0;
        int bullet;
        if(enemies[i].counter[0]==1) {
            bullet=allocateProjectile(18,0,0,0,255,2,255,0,41);
            if(bullet!=-1) {
                bullets[bullet].counter[0]=enemies[i].counter[0];
                bullets[bullet].value[0]=atan2(player.y-enemies[i].y,player.x-enemies[i].x)-bullets[bullet].counter[0]*1.9;
                bullets[bullet].value[1]=4.0;
                bullets[bullet].value[2]=bullets[bullet].counter[0]*0.03;
                bullets[bullet].x=enemies[i].x;
                bullets[bullet].y=enemies[i].y;
                bullets[bullet].update=93;
                bullets[bullet].clearProtection=1;
            }
        }
        else {
            bullet=allocateProjectile(18,0,255,0,0,2,255,0,41);
            if(bullet!=-1) {
                bullets[bullet].counter[0]=enemies[i].counter[0];
                bullets[bullet].value[0]=atan2(player.y-enemies[i].y,player.x-enemies[i].x)-bullets[bullet].counter[0]*1.9;
                bullets[bullet].value[1]=4.0;
                bullets[bullet].value[2]=bullets[bullet].counter[0]*0.03;
                bullets[bullet].x=enemies[i].x;
                bullets[bullet].y=enemies[i].y;
                bullets[bullet].update=93;
                bullets[bullet].clearProtection=1;
            }
        }
    }
    else if(enemies[i].count==scratchCounters[3]-60) {
        enemies[i].value[0]=nextSequenceValue(30.0)+177.0;
        enemies[i].value[1]=nextSequenceValue(20.0)+70.0;
    }
    else if(enemies[i].count==scratchCounters[3]) {
        enemies[i].count=0;
        enemies[i].counter[0]*=-1;
    }
}

void enemyBehavior110(int i)
{
    approachValue(&enemies[i].x,enemies[i].value[0],20.0);
    approachValue(&enemies[i].y,enemies[i].value[1],20.0);
    if(enemies[i].count==20) {
        createEffect(12,GetColor(0,0,255),enemies[i].x,enemies[i].y);
        enemies[i].unknown44=3;
        enemies[i].unknown48=0;
        enemies[i].unknown52=0;
    }
    else if(enemies[i].count==40) createEffect(12,GetColor(255,0,0),enemies[i].x,enemies[i].y);
    else if(enemies[i].count==80) {
        enemies[i].unknown44=0;
        int bullet=allocateProjectile(18,0,0,0,255,2,255,0,41);
        if(bullet!=-1) {
            bullets[bullet].counter[0]=1;
            bullets[bullet].value[0]=atan2(player.y-enemies[i].y,player.x-enemies[i].x)-1.9;
            bullets[bullet].value[1]=4.0;
            bullets[bullet].value[2]=0.03;
            bullets[bullet].x=enemies[i].x;
            bullets[bullet].y=enemies[i].y;
            bullets[bullet].update=93;
            bullets[bullet].clearProtection=1;
        }
        bullet=allocateProjectile(18,0,255,0,0,2,255,0,41);
        if(bullet!=-1) {
            bullets[bullet].counter[0]=-1;
            bullets[bullet].value[0]=atan2(player.y-enemies[i].y,player.x-enemies[i].x)+1.9;
            bullets[bullet].value[1]=4.0;
            bullets[bullet].value[2]=-0.03;
            bullets[bullet].x=enemies[i].x;
            bullets[bullet].y=enemies[i].y;
            bullets[bullet].update=93;
            bullets[bullet].clearProtection=1;
        }
    }
    else if(enemies[i].count==scratchCounters[3]-60) {
        enemies[i].value[0]=nextSequenceValue(30.0)+177.0;
        enemies[i].value[1]=nextSequenceValue(20.0)+70.0;
    }
    else if(enemies[i].count==scratchCounters[3]) enemies[i].count=0;
}

void enemyBehavior111(int i)
{
    if(enemies[i].count<=29) {
        if(enemies[i].count==0) {
            double aim=atan2(player.y-enemies[i].y,player.x-enemies[i].x)-0.2+nextSequenceValue(400.0)*0.001;
            enemies[i].unknown72=cos(aim)*scratchValues[1];
            enemies[i].unknown80=sin(aim)*scratchValues[1];
        }
        enemies[i].x=enemies[i].x+enemies[i].unknown72*enemies[i].count/30.0;
        enemies[i].y=enemies[i].y+enemies[i].unknown80*enemies[i].count/30.0;
    }
    else {
        enemies[i].x+=enemies[i].unknown72;
        enemies[i].y+=enemies[i].unknown80;
    }
    if(enemies[i].x<-30.0 || enemies[i].x>414.0 || enemies[i].y<-30.0 || enemies[i].y>478.0) enemies[i].active=0;
}

void enemyBehavior112(int i)
{
    enemies[i].x+=enemies[i].unknown72;
    enemies[i].y+=enemies[i].unknown80;
    if(enemies[i].x<20.0 || enemies[i].x>364.0) enemies[i].unknown72*=-1.0;
    if(enemies[i].y<20.0 || enemies[i].y>428.0) enemies[i].unknown80*=-1.0;
    if(enemies[i].count==60) enemies[i].kind=103;
    else if(enemies[i].count==120) enemies[i].kind=102;
    else if(enemies[i].count==180) enemies[i].kind=104;
    else if(enemies[i].count==240) enemies[i].kind=100;
    else if(enemies[i].count==300) enemies[i].kind=105;
    if(enemies[i].kind==105 && enemies[i].count%enemies[i].counter[0]==0) {
        if(difficulty<=1)
            createProjectileSpread(12,0,230,20,255,0,255,enemies[i].x,enemies[i].y,3,2.0943951023932,2.5,0.0,0,0,1,41);
        else
            createProjectileSpread(12,0,230,20,255,0,255,enemies[i].x,enemies[i].y,3,2.0943951023932,2.7,0.0,0,0,1,41);
    }
}

void enemyBehavior113(int i)
{
    enemies[i].y+=2.0;
    if(enemies[i].count%enemies[i].counter[0]==0) {
        int bullet=allocateProjectile(0,1,0,64,255,0,255,1,41);
        if(bullet!=-1) {
            bullets[bullet].x=enemies[i].x+16.0-nextSequenceValue(32.0);
            bullets[bullet].y=enemies[i].y+16.0-nextSequenceValue(32.0);
            bullets[bullet].value[0]=enemies[i].value[0];
            bullets[bullet].value[1]=enemies[i].value[1];
            bullets[bullet].value[2]=enemies[i].value[2];
            bullets[bullet].update=99;
        }
    }
    if(enemies[i].y>478.0) enemies[i].active=0;
}

void enemyBehavior114(int i)
{
    enemies[i].x-=2.0;
    if(enemies[i].count%enemies[i].counter[0]==0) {
        int bullet=allocateProjectile(0,1,0,64,255,0,255,1,41);
        if(bullet!=-1) {
            bullets[bullet].x=enemies[i].x+16.0-nextSequenceValue(32.0);
            bullets[bullet].y=enemies[i].y+16.0-nextSequenceValue(32.0);
            bullets[bullet].value[0]=enemies[i].value[0];
            bullets[bullet].value[1]=enemies[i].value[1];
            bullets[bullet].value[2]=enemies[i].value[2];
            bullets[bullet].update=100;
        }
    }
    if(enemies[i].x<-30.0) enemies[i].active=0;
}

void enemyBehavior115(int i)
{
    if(sceneFrame%240>=230 || sceneFrame%240<=100) {
        if(sceneFrame%240==230 || (sceneFrame%240==20 && difficulty==3) ||
            (sceneFrame%240==50 && difficulty==3) || sceneFrame%240==80)
        createProjectileSpread(1,0,255,0,0,2,255,enemies[i].x,enemies[i].y,1,0.0,2.5,0.0,0,0,1,41);
    }
    else enemies[i].y+=0.82;
    if(enemies[i].y>468.0) enemies[i].active=0;
}

void enemyBehavior116(int i)
{
    enemies[i].x=cos(enemies[i].value[0])*enemies[i].value[1]+192.0;
    enemies[i].y=sin(enemies[i].value[0])*enemies[i].value[1]+160.0;
    enemies[i].value[0]+=6.2831853071796/enemies[i].counter[0];
    if(enemies[i].count==enemies[i].counter[0]) {
        enemies[i].health=0;
        enemies[i].unknown28=0;
        checkEnemyDeath(i);
    }
}

void enemyBehavior117(int i)
{
    enemies[i].x=cos(enemies[i].value[0])*enemies[i].value[1]+192.0;
    enemies[i].y=sin(enemies[i].value[0])*enemies[i].value[1]+160.0;
    enemies[i].value[0]-=6.2831853071796/enemies[i].counter[0];
    if(enemies[i].count==enemies[i].counter[0]) {
        enemies[i].health=0;
        enemies[i].unknown28=0;
        checkEnemyDeath(i);
    }
}

void enemyBehavior118(int i)
{
    if(enemies[i].count<=90) {
        approachValue(&enemies[i].x,enemies[i].unknown72,16.0);
        approachValue(&enemies[i].y,enemies[i].unknown80,16.0);
    }
    else if(enemies[i].count<=1350) {
        if(enemies[i].count%60==0) {
            double angle=nextSequenceValue(6283.0)*0.001;
            double aim=atan2(player.y-enemies[i].y,player.x-enemies[i].x);
            if(enemies[i].kind==4) {
                scratchCounters[0]=20;
                scratchCounters[1]=60;
                for(int j=0;j<=31;j++) {
                    createProjectileSpread(9,0,255,180,0,2,255,enemies[i].x+cos(angle)*60.0,enemies[i].y+sin(angle)*60.0,1,0.0,1.8,aim,1,2,1,41);
                    angle+=0.1963495408493625;
                }
            }
            else {
                scratchCounters[0]=20;
                scratchCounters[1]=40;
                for(int j=0;j<=23;j++) {
                    createProjectileSpread(9,0,0,255,180,2,255,enemies[i].x+cos(angle)*35.0,enemies[i].y+sin(angle)*35.0,1,0.0,2.0,aim,1,2,1,41);
                    angle+=0.26179938779915;
                }
            }
        }
    }
    else if(enemies[i].count==1500) {
        enemies[i].health=0;
        checkEnemyDeath(i);
    }
}

void enemyBehavior119(int i)
{
    if(enemies[i].count<=60) approachValue(&enemies[i].y,30.0,20.0);
    else {
        if(enemies[i].count%4==0 && enemies[i].value[0]<440.0) {
            int r,b;
            if(enemies[i].kind==4) {r=255;b=0;}
            else {r=0;b=255;}
            int bulletIndex=allocateProjectile(4,0,r,(int)(enemies[i].value[0]/450.0*255.0),b,0,255,1,41);
            if(bulletIndex!=-1) {
                bullets[bulletIndex].x=enemies[i].x;
                bullets[bulletIndex].y=enemies[i].value[0];
                bullets[bulletIndex].update=108;
                bullets[bulletIndex].speed=0.0;
                bullets[bulletIndex].value[0]=2.1;
                bullets[bulletIndex].angle=enemies[i].value[1];
            }
            enemies[i].value[1]+=enemies[i].value[2];
            enemies[i].value[0]+=20.0;
        }
        enemies[i].y-=0.25;
        if(enemies[i].y<-20.0) enemies[i].active=0;
    }
}

void enemyBehavior120(int n){
 enemies[n].x+=enemies[n].value[1];
 enemies[n].y+=0.5+enemies[n].value[0];
 enemies[n].value[0]*=0.91;
 if(enemies[n].count<=80) enemies[n].value[1]-=0.012;
 else if(enemies[n].count<=244){enemies[n].value[1]+=0.043;enemies[n].value[0]-=0.025;}
 else {enemies[n].value[1]+=enemies[n].value[2];enemies[n].value[2]*=0.995;enemies[n].value[0]+=0.02;}
 if(enemies[n].count>=16){
  if(enemies[n].count%enemies[n].counter[0]==17 && enemies[n].x>=10){int color=(int)(enemies[n].x/384.0*255);createProjectileSpread(10,0,color,0,255-color,0,255,enemies[n].x,enemies[n].y,13,0.15,2.4,0,0,1,1,41);}
  if(enemies[n].x<-20)enemies[n].active=0;
 }
}

void enemyBehavior121(int n){
 enemies[n].x-=enemies[n].value[1];
 enemies[n].y+=0.5+enemies[n].value[0];
 enemies[n].value[0]*=0.91;
 if(enemies[n].count<=80) enemies[n].value[1]-=0.012;
 else if(enemies[n].count<=244){enemies[n].value[1]+=0.043;enemies[n].value[0]-=0.025;}
 else {enemies[n].value[1]+=enemies[n].value[2];enemies[n].value[2]*=0.995;enemies[n].value[0]+=0.02;}
 if(enemies[n].count>=18){
  enemies[n].value[3]+=enemies[n].value[4];
  if(enemies[n].count%enemies[n].counter[0]==0 && enemies[n].x<=374){int color=(int)(enemies[n].x/384.0*255);createProjectileSpread(3,0,255-color,0,color,0,255,enemies[n].x,enemies[n].y,5,1.2566370614359201,2.8,sin(enemies[n].value[3])*enemies[n].value[5],1,1,1,41);}
  if(enemies[n].x>404)enemies[n].active=0;
 }
}

void enemyBehavior122(int n){
 enemies[n].x=enemies[n].value[3]+cos(enemies[n].value[0])*enemies[n].value[2];
 enemies[n].y=enemies[n].value[4]+sin(enemies[n].value[0])*enemies[n].value[2];
 enemies[n].value[0]+=enemies[n].value[1];
 if(enemies[n].count%40==0 && 0.0<enemies[n].x && enemies[n].x<384 && 0.0<enemies[n].y && enemies[n].y<448){
  scratchCounters[0]=0;
  if(enemies[n].kind==2){for(int i=0;i<=2;i++){scratchCounters[1]=i*10+1;createProjectileSpread(16,0,i*60,180,0,0,255,enemies[n].x,enemies[n].y,3,.6,3,0,0,2,1,41);}}
  else {for(int i=0;i<=2;i++){scratchCounters[1]=i*10+1;createProjectileSpread(16,0,180,i*60,0,0,255,enemies[n].x,enemies[n].y,3,.6,3,0,0,2,1,41);}}
 }
 if(enemies[n].count>enemies[n].counter[0])enemies[n].active=0;
}

void enemyBehavior123(int n){
 enemies[n].x=cos(enemies[n].value[0])*80+192;enemies[n].value[0]+=.032;
 if(enemies[n].count<=80)approachValue(&enemies[n].y,150,80);
 else if(enemies[n].count<=720){approachValue(&enemies[n].y,190,80);if(enemies[n].count%35==0){
 createProjectileSpread(2,1,90,0,255,2,255,enemies[n].x,enemies[n].y,3,1.0471975511966,3.6,enemies[n].value[1],1,0,1,41);
 createProjectileSpread(2,1,255,0,90,2,255,enemies[n].x,enemies[n].y,3,1.0471975511966,3.6,enemies[n].value[1]+3.1415926535898,1,0,1,41);
 enemies[n].value[1]-=.31415926535898003;}}
 else{enemies[n].y+=4;if(enemies[n].y>478)enemies[n].active=0;}
}

void enemyBehavior124(int n){
 enemies[n].x+=enemies[n].value[0];enemies[n].value[0]+=enemies[n].value[1];approachValue(&enemies[n].y,230,20);
 if(0.0<enemies[n].x && enemies[n].x<384 && (enemies[n].count%20==0 || enemies[n].count%20==3 || enemies[n].count%20==6)){
 if(player.y>=enemies[n].y)createProjectileSpread(0,2,0,255,0,0,255,enemies[n].x,enemies[n].y,1,0,2.8,1.5707963267949,1,0,1,41);
 else createProjectileSpread(0,2,0,255,0,0,255,enemies[n].x,enemies[n].y,1,0,2.8,-1.5707963267949,1,0,1,41);}
 if(enemies[n].x<-30 || enemies[n].x>414)enemies[n].active=0;
}

void enemyBehavior125(int n){
 if(enemies[n].counter[0]==0){enemies[n].x+=4;if(enemies[n].x>=364)enemies[n].counter[0]=1;}
 else {enemies[n].x-=4;if(enemies[n].x<=20)enemies[n].counter[0]=0;}
 if(enemies[n].count>=550){enemies[n].y-=3;if(enemies[n].y<-30){enemies[n].active=0;return;}}
 if(enemies[n].count<=500 && enemies[n].count%30==10){
 int r,g;
 double angle=enemies[n].value[0];
 int b;
 int index;
 for(int i=0;i<=17;i++){angle+=.3490658503988667;if(i==0||i==6||i==12)continue;
 if(i<=5){r=255;g=255;b=0;}else if(i<=11){r=0;g=255;b=255;}else{r=255;g=0;b=255;}
 index=allocateProjectile(3,0,r,g,b,0,255,1,41);if(index!=-1){bullets[index].x=enemies[n].x;bullets[index].y=enemies[n].y;bullets[index].update=113;bullets[index].value[0]=cos(angle)*3.2;bullets[index].value[1]=sin(angle)*3.2;}}
 enemies[n].value[0]-=.8;}
}

void enemyBehavior126(int n){enemies[n].x-=5;if(sceneFrame%10==0&&0.0<enemies[n].x&&enemies[n].x<384)createProjectileSpread(10,2,255,enemies[n].counter[0],0,0,255,enemies[n].x,enemies[n].y,1,0,1.5,-1.5707963267949,1,0,1,41);if(enemies[n].x<-20)enemies[n].active=0;}

void enemyBehavior127(int n){if(enemies[n].count>=120&&enemies[n].count<500){if(sceneFrame%70==40||sceneFrame%70==60)createProjectileSpread(2,1,0,64,255,2,255,enemies[n].x,enemies[n].y,1,0,1.3,0,0,0,1,41);}else{enemies[n].x+=2;enemies[n].y+=.5;}if(enemies[n].x>414)enemies[n].active=0;}

void enemyBehavior128(int n){
 if(enemies[n].counter[3]==0){
 approachValue(&enemies[n].x,10,40);
 if(sceneFrame%4==0){
 if(enemies[n].count%120==0)scratchValues[0]=atan2(player.y-0.0,player.x-enemies[n].x);
 int j=allocateProjectile(11,0,enemies[n].counter[0],enemies[n].counter[1],enemies[n].counter[2],0,255,1,41);
 if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=0.0;bullets[j].update=114;bullets[j].angle=scratchValues[0];bullets[j].value[0]=cos(scratchValues[0])*2.5;bullets[j].value[1]=sin(scratchValues[0])*2.5;bullets[j].count=enemies[n].count%120;}
 }
 }
 else if(enemies[n].counter[3]==1){
 approachValue(&enemies[n].y,438,35);
 if(sceneFrame%4==0){
 if(enemies[n].count%120==0)scratchValues[1]=atan2(player.y-enemies[n].y,player.x-0.0);
 int j=allocateProjectile(11,0,enemies[n].counter[0],enemies[n].counter[1],enemies[n].counter[2],0,255,1,41);
 if(j!=-1){bullets[j].x=0.0;bullets[j].y=enemies[n].y;bullets[j].update=114;bullets[j].angle=scratchValues[1];bullets[j].value[0]=cos(scratchValues[1])*2.5;bullets[j].value[1]=sin(scratchValues[1])*2.5;bullets[j].count=enemies[n].count%120;}
 }
 }
 else if(enemies[n].counter[3]==2){
 approachValue(&enemies[n].x,374,40);
 if(sceneFrame%4==0){
 if(enemies[n].count%120==0)scratchValues[2]=atan2(player.y-448.0,player.x-enemies[n].x);
 int j=allocateProjectile(11,0,enemies[n].counter[0],enemies[n].counter[1],enemies[n].counter[2],0,255,1,41);
 if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=448.0;bullets[j].update=114;bullets[j].angle=scratchValues[2];bullets[j].value[0]=cos(scratchValues[2])*2.5;bullets[j].value[1]=sin(scratchValues[2])*2.5;bullets[j].count=enemies[n].count%120;}
 }
 }
 else if(enemies[n].counter[3]==3){
 approachValue(&enemies[n].y,10,35);
 if(sceneFrame%4==0){
 if(enemies[n].count%120==0)scratchValues[3]=atan2(player.y-enemies[n].y,player.x-384.0);
 int j=allocateProjectile(11,0,enemies[n].counter[0],enemies[n].counter[1],enemies[n].counter[2],0,255,1,41);
 if(j!=-1){bullets[j].x=384.0;bullets[j].y=enemies[n].y;bullets[j].update=114;bullets[j].angle=scratchValues[3];bullets[j].value[0]=cos(scratchValues[3])*2.5;bullets[j].value[1]=sin(scratchValues[3])*2.5;bullets[j].count=enemies[n].count%120;}
 }
 }
 else if(enemies[n].counter[3]==10)approachValue(&enemies[n].y,-40,40);
 else if(enemies[n].counter[3]==11)approachValue(&enemies[n].x,-40,40);
 else if(enemies[n].counter[3]==12)approachValue(&enemies[n].y,488,40);
 else if(enemies[n].counter[3]==13)approachValue(&enemies[n].x,424,40);
 if(enemies[n].count%120==119){if(sceneFrame<=3400){if(enemies[n].counter[3]++==3)enemies[n].counter[3]=0;}else if(enemies[n].counter[3]<=3)enemies[n].counter[3]+=10;else enemies[n].active=0;}
}

void enemyBehavior129(int n){enemies[n].x+=enemies[n].value[0];enemies[n].y+=3.3;enemies[n].value[0]+=.05;if(enemies[n].y>468)enemies[n].active=0;}

void enemyBehavior130(int n){enemies[n].x+=enemies[n].value[0];enemies[n].y+=2;enemies[n].value[0]-=.05;if(enemies[n].x<-20)enemies[n].active=0;}

void enemyBehavior131(int n){enemies[n].x+=enemies[n].value[0];enemies[n].y+=3.8;enemies[n].value[0]*=.97;if(enemies[n].y>468)enemies[n].active=0;}

void enemyBehavior132(int n){enemies[n].x+=enemies[n].value[0];enemies[n].y+=2;enemies[n].value[0]+=enemies[n].value[1];
 if(enemies[n].count==30)createProjectileSpread(10,0,0,200,255,0,255,enemies[n].x,enemies[n].y,1,.17,2.6,nextSequenceValue(100.0)*.001-.05,0,0,1,41);
 else if(enemies[n].count==80)createProjectileSpread(10,0,255,255,0,0,255,enemies[n].x,enemies[n].y,3,.17,2.9,nextSequenceValue(100.0)*.001-.05,0,0,1,41);
 else if(enemies[n].count==180)createProjectileSpread(10,0,255,0,0,0,255,enemies[n].x,enemies[n].y,5,.17,3.2,nextSequenceValue(100.0)*.001-.05,0,0,1,41);
 if(enemies[n].y>468)enemies[n].active=0;}

void enemyBehavior133(int n){
 if(enemies[n].count<=80){enemies[n].y+=enemies[n].value[0];enemies[n].value[0]*=.97;}

 else if(enemies[n].count>=600){enemies[n].y+=enemies[n].value[0];enemies[n].value[0]+=.1;if(enemies[n].y>478)enemies[n].active=0;}
 else{if(enemies[n].count%10==0){if(enemies[n].count%60==0)createProjectileSpread(11,0,255,255,0,0,255,enemies[n].x,enemies[n].y,13,.23,3,0,0,115,1,41);else createProjectileSpread(11,0,0,255,0,0,255,enemies[n].x,enemies[n].y,13,.23,3,0,0,0,1,41);}}
}

void enemyBehavior134(int n){int j;
 if(enemies[n].count<=120){enemies[n].y+=enemies[n].value[0];enemies[n].value[0]*=.982;}
else if(enemies[n].count>=1700){enemies[n].y+=enemies[n].value[0];enemies[n].value[0]+=.1;if(enemies[n].y>478)enemies[n].active=0;}
 else{if(enemies[n].count==130)createEffect(10,GetColor(255,255,255),192,enemies[n].y);
 else if(enemies[n].count==170){double angle=.5235987755983;
j=allocateProjectile(18,0,0,0,255,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=116;bullets[j].clearProtection=1;bullets[j].value[0]=cos(angle)*3;bullets[j].value[1]=sin(angle)*3;bullets[j].value[2]=200;bullets[j].value[3]=enemies[n].y;bullets[j].value[4]=angle;bullets[j].value[5]=0;bullets[j].value[6]=.002;bullets[j].counter[0]=1;bullets[j].counter[1]=0;bullets[j].counter[2]=0;bullets[j].counter[3]=255;}
angle-=2.0943951023932;
j=allocateProjectile(18,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=116;bullets[j].clearProtection=1;bullets[j].value[0]=cos(angle)*3;bullets[j].value[1]=sin(angle)*3;bullets[j].value[2]=200;bullets[j].value[3]=enemies[n].y;bullets[j].value[4]=angle;bullets[j].value[5]=0;bullets[j].value[6]=.002;bullets[j].counter[0]=2;bullets[j].counter[1]=0;bullets[j].counter[2]=255;bullets[j].counter[3]=0;}
angle-=2.0943951023932;
j=allocateProjectile(18,0,255,0,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=116;bullets[j].clearProtection=1;bullets[j].value[0]=cos(angle)*3;bullets[j].value[1]=sin(angle)*3;bullets[j].value[2]=200;bullets[j].value[3]=enemies[n].y;bullets[j].value[4]=angle;bullets[j].value[5]=0;bullets[j].value[6]=.002;bullets[j].counter[0]=0;bullets[j].counter[1]=255;bullets[j].counter[2]=0;bullets[j].counter[3]=0;}
}}
}

void enemyBehavior135(int n){enemies[n].x+=enemies[n].value[0]*(1-enemies[n].value[2]);enemies[n].y+=enemies[n].value[1]*(1-enemies[n].value[2]);enemies[n].value[2]*=.99;if(enemies[n].x<-20||enemies[n].x>404||enemies[n].y<-20||enemies[n].y>468)enemies[n].active=0;}

void enemyBehavior136(int n){
 double dx=bubbles[0].x-enemies[n].x,dy=bubbles[0].y-enemies[n].y;
 double angle=atan2(dy,dx),length=sqrt(dx*dx+dy*dy),speed=length*scratchValues[0];
 enemies[n].x+=cos(angle)*speed;
 enemies[n].y+=sin(angle)*speed;
 if(length>bubbles[0].radius+4){enemies[n].health=0;player.score+=10;checkEnemyDeath(n);scratchCounters[2]=140;scratchValues[0]=.005;scratchValues[1]=0;bubbles[0].targetRadius=160;soundRequests[18]=1;}
 else if(enemies[n].count>=30 && --enemies[n].counter[0]==0){
 scratchCounters[0]=0;scratchCounters[1]=120;
 createProjectileSpread(9,0,0,0,255,2,255,enemies[n].x,enemies[n].y,11,.5711986642890546,2.6,enemies[n].value[0],0,2,1,41);
 scratchCounters[0]=0;scratchCounters[1]=40;
 createProjectileSpread(9,0,255,0,0,2,255,enemies[n].x,enemies[n].y,8,.78539816339745,1.5,enemies[n].value[1],0,2,1,41);
 enemies[n].counter[0]=enemies[n].counter[1];if(enemies[n].counter[1]>20)enemies[n].counter[1]-=4;
 enemies[n].value[0]+=.2855993321445273;enemies[n].value[1]+=.392699081698725;}
}

void enemyBehavior137(int n){int j;
 if(enemies[n].counter[1]==0&&enemies[n].count%120==0){
 double angle=nextSequenceValue(6283.0)*.001;
 if(bossState.phaseSeconds>=30){for(int i=0;i<42;i++){
 j=allocateProjectile(1,2,255,0,0,2,255,0,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].value[0]=angle;bullets[j].value[1]=2.1;bullets[j].value[2]=enemies[n].counter[2]*.024;bullets[j].update=190;if(enemies[n].counter[0]==1)setBulletColor(j,0,0,255);else if(enemies[n].counter[0]==2)setBulletColor(j,0,255,0);}
 angle+=.14959965017094287;}}
 else {for(int i=0;i<72;i++){j=allocateProjectile(33,2,0,0,0,0,255,0,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].value[0]=angle;bullets[j].value[1]=3.5;bullets[j].value[2]=enemies[n].counter[2]*.024;bullets[j].update=190;}angle+=.08726646259971667;}}
 enemies[n].counter[2]*=-1;
 }
}

void enemyBehavior138(int n){enemies[n].y+=enemies[n].value[0];if(enemies[n].count%80==10)createProjectileSpread(2,0,255,0,255,2,255,enemies[n].x,enemies[n].y,1,0,2.6,0,0,0,1,41);if(enemies[n].y>488)enemies[n].active=0;}

void enemyBehavior139(int n){
 if(enemies[n].count%300==260){createEffect(12,GetColor(0,255,0),enemies[n].x,enemies[n].y);enemies[n].unknown44=3;enemies[n].unknown48=0;enemies[n].unknown52=0;scratchCounters[0]+=6;}
 if(enemies[n].count%300==0){
enemies[n].unknown44=0;
int j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=172-nextSequenceValue(100.0)*.1;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=2;bullets[j].value[3]=atan2(448-bullets[j].value[1],192-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=nextSequenceValue(100.0)*.1+212;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=2;bullets[j].value[3]=atan2(448-bullets[j].value[1],192-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
}
 else if(enemies[n].count%300==20){
int j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=132-nextSequenceValue(100.0)*.1;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=1.5;bullets[j].value[3]=atan2(448-bullets[j].value[1],162-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=nextSequenceValue(100.0)*.1+252;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=1.5;bullets[j].value[3]=atan2(448-bullets[j].value[1],222-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
}
 else if(enemies[n].count%300==40){
int j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=92-nextSequenceValue(100.0)*.1;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=1;bullets[j].value[3]=atan2(448-bullets[j].value[1],122-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=nextSequenceValue(100.0)*.1+292;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=1;bullets[j].value[3]=atan2(448-bullets[j].value[1],262-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
}
 else if(enemies[n].count%300==60){
int j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=52-nextSequenceValue(100.0)*.1;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=0.5;bullets[j].value[3]=atan2(448-bullets[j].value[1],72-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=nextSequenceValue(100.0)*.1+332;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=0.5;bullets[j].value[3]=atan2(448-bullets[j].value[1],312-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
}
 else if(enemies[n].count%300==80){
int j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=12-nextSequenceValue(100.0)*.1;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=0;bullets[j].value[3]=atan2(448-bullets[j].value[1],12-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,0,255,0,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-40;bullets[j].value[0]=nextSequenceValue(100.0)*.1+372;bullets[j].value[1]=nextSequenceValue(100.0)*.1+10;bullets[j].value[2]=0;bullets[j].value[3]=atan2(448-bullets[j].value[1],372-bullets[j].value[0]);bullets[j].counter[0]=nextSequenceValue(3);bullets[j].counter[1]=nextSequenceValue(4);bullets[j].update=194;bullets[j].clearProtection=1;}
enemies[n].value[0]=0;enemies[n].counter[0]=255;
}
if(enemies[n].count%300>=140&&enemies[n].count%300<=239&&enemies[n].count%3==0){createProjectileSpread(11,0,255,enemies[n].counter[0],0,0,255,enemies[n].x,enemies[n].y,3,enemies[n].value[0],7,0,0,0,1,41);createProjectileSpread(11,0,255,0,0,0,255,enemies[n].x,enemies[n].y,10,.5,7,3.1415926535898,0,0,1,41);enemies[n].value[0]+=.01;enemies[n].counter[0]-=8;}
}

void enemyBehavior140(int n){enemies[n].x=sin(enemies[n].value[0])*70+192;enemies[n].value[0]+=.014;}

void enemyBehavior141(int n){int j;approachValue(&enemies[n].x,enemies[n].value[0],20);
 if(enemies[n].count%250==249){enemies[n].value[0]=player.x;if(enemies[n].value[0]<80)enemies[n].value[0]=nextSequenceValue(200.0)*.1+80;else if(enemies[n].value[0]>304)enemies[n].value[0]=304-nextSequenceValue(200.0)*.1;}
 if(enemies[n].count%600==60){switch(enemies[n].counter[0]){
case 0: enemies[n].counter[1]=0;enemies[n].counter[2]=0;enemies[n].counter[3]=255;break;
case 1: enemies[n].counter[1]=0;enemies[n].counter[2]=255;enemies[n].counter[3]=255;break;
case 2: enemies[n].counter[1]=0;enemies[n].counter[2]=255;enemies[n].counter[3]=0;break;
case 3: enemies[n].counter[1]=255;enemies[n].counter[2]=255;enemies[n].counter[3]=0;break;
case 4: enemies[n].counter[1]=255;enemies[n].counter[2]=0;enemies[n].counter[3]=0;break;
case 5: enemies[n].counter[1]=255;enemies[n].counter[2]=0;enemies[n].counter[3]=255;break;
}createEffect(12,GetColor(enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3]),enemies[n].x,enemies[n].y);}
 else if(enemies[n].count%600==100){if(enemies[n].counter[0]<=2){
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=192;bullets[j].value[1]=180;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=80;bullets[j].value[1]=140;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=304;bullets[j].value[1]=140;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
}else{
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=142;bullets[j].value[1]=140;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=242;bullets[j].value[1]=140;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
}if(enemies[n].counter[0]==0){
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=192;bullets[j].value[1]=400;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=100;bullets[j].value[1]=340;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
j=allocateProjectile(2,0,enemies[n].counter[1],enemies[n].counter[2],enemies[n].counter[3],2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y-50;bullets[j].update=197;bullets[j].value[0]=284;bullets[j].value[1]=340;bullets[j].value[2]=enemies[n].value[1];bullets[j].value[3]=0;bullets[j].clearProtection=1;}
}
enemies[n].value[1]+=.15;enemies[n].counter[0]++;}}

void enemyBehavior142(int n){
 enemies[n].x+=enemies[n].unknown72;enemies[n].y+=enemies[n].unknown80;
 if(enemies[n].x<10||enemies[n].x>374)enemies[n].unknown72*=-1;
 if(enemies[n].y<10||enemies[n].y>438)enemies[n].unknown80*=-1;
 if(sceneFrame==500)enemies[n].kind=103;else if(sceneFrame==1000)enemies[n].kind=102;else if(sceneFrame==1500)enemies[n].kind=104;else if(sceneFrame==2000)enemies[n].kind=100;else if(sceneFrame==2500)enemies[n].kind=105;
 switch(enemies[n].kind){
 case 103:if(enemies[n].count%110<=12&&enemies[n].count%3==0){int j=allocateProjectile(4,0,0,255,255,0,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=202;bullets[j].counter[0]=120;}}break;
 case 102:if(enemies[n].count%130<=24&&enemies[n].count%3==0){int j=allocateProjectile(4,0,0,255,0,0,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=202;bullets[j].counter[0]=120;}}break;
 case 104:if(enemies[n].count%80==0){int j=allocateProjectile(0,0,255,255,0,0,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=202;bullets[j].counter[0]=180;}}break;
 case 100:if(enemies[n].count%120==0||enemies[n].count%120==6){int j=allocateProjectile(1,0,255,0,0,0,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=202;bullets[j].counter[0]=180;}}break;
 case 105:if(enemies[n].count%150==0){int j=allocateProjectile(2,0,255,0,255,2,255,1,41);if(j!=-1){bullets[j].x=enemies[n].x;bullets[j].y=enemies[n].y;bullets[j].update=202;bullets[j].counter[0]=16;}}break;
 }
}

void enemyBehavior143(int n){enemies[n].x+=enemies[n].unknown72;enemies[n].y+=enemies[n].unknown80;if(enemies[n].count%45==40){createProjectileSpread(11,2,0,0,0,0,255,enemies[n].x,enemies[n].y,5,1.2566370614359201,4,0,0,0,1,41);createProjectileSpread(10,3,0,0,0,0,255,enemies[n].x,enemies[n].y,5,1.2566370614359201,2.9,nextSequenceValue(6283.0)*.001,1,0,1,41);}}

void enemyBehavior144(int n){approachValue(&enemies[n].x,player.x,80);approachValue(&enemies[n].y,70,80);if(enemies[n].counter[1]++==enemies[n].counter[0]){createProjectileSpread(2,2,0,0,0,0,255,enemies[n].x,enemies[n].y,7,.8975979010256572,3,0,0,0,1,41);enemies[n].counter[1]=0;if(enemies[n].counter[0]>2)enemies[n].counter[0]--;}}

void enemyBehavior145(int n){enemies[n].x=enemies[n].value[0]+cos(enemies[n].value[2])*enemies[n].value[3];enemies[n].y=enemies[n].value[1]+sin(enemies[n].value[2])*enemies[n].value[3]*.9;enemies[n].value[2]+=enemies[n].counter[0]*.004;enemies[n].value[3]+=.7;if(enemies[n].value[3]>=420||enemies[n].y<-150)enemies[n].active=0;}

void enemyBehavior146(int n){enemies[n].x+=enemies[n].unknown72;if(enemies[n].x>0&&enemies[n].x<384&&enemies[n].count%100==0)createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,15,.41887902047864,3,0,0,0,0,41);if(enemies[n].x>404||enemies[n].x<-20)enemies[n].active=0;}

void enemyBehavior147(int n){enemies[n].x+=enemies[n].unknown72;if(enemies[n].x>0&&enemies[n].x<384&&enemies[n].count%100==0)createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,15,.41887902047864,3.3,.4487989505128286,0,0,0,41);if(enemies[n].x>404||enemies[n].x<-20)enemies[n].active=0;}

void enemyBehavior148(int n){enemies[n].x+=enemies[n].unknown72;if(enemies[n].x>0&&enemies[n].x<384&&enemies[n].count%100==0)createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,7,.8975979010256572,2.8,nextSequenceValue(6283.0)*.001,0,0,0,41);if(enemies[n].x>404||enemies[n].x<-20)enemies[n].active=0;}

void enemyBehavior149(int n){enemies[n].x+=enemies[n].unknown72;if(enemies[n].x>0&&enemies[n].x<384&&enemies[n].count%100==0){createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,1,0,1.5,0,0,0,0,41);createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,1,0,2,0,0,0,0,41);createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,1,0,2.5,0,0,0,0,41);createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,1,0,3,0,0,0,0,41);}if(enemies[n].x>404||enemies[n].x<-20)enemies[n].active=0;}

void enemyBehavior150(int n){enemies[n].x+=enemies[n].unknown72;if(enemies[n].x>0&&enemies[n].x<384&&enemies[n].count%100==0){createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,2,.05,2.8,.15,0,0,0,41);createProjectileSpread(35,1,0,0,0,0,255,enemies[n].x,enemies[n].y,2,.05,2.8,-.15,0,0,0,41);}if(enemies[n].x>404||enemies[n].x<-20)enemies[n].active=0;}

EnemyUpdateHandler enemyUpdateHandlers[170] = {
    enemyBehavior00,
    enemyBehavior01,
    enemyBehavior02,
    enemyBehavior03,
    enemyBehavior04,
    enemyBehavior05,
    enemyBehavior06,
    enemyBehavior07,
    enemyBehavior08,
    enemyBehavior09,
    enemyBehavior10,
    enemyBehavior11,
    enemyBehavior12,
    enemyBehavior13,
    enemyBehavior14,
    enemyBehavior15,
    enemyBehavior16,
    enemyBehavior17,
    enemyBehavior18,
    enemyBehavior19,
    enemyBehavior20,
    enemyBehavior21,
    enemyBehavior22,
    enemyBehavior23,
    enemyBehavior24,
    enemyBehavior25,
    enemyBehavior26,
    enemyBehavior27,
    enemyBehavior28,
    enemyBehavior29,
    enemyBehavior30,
    enemyBehavior31,
    enemyBehavior32,
    enemyBehavior33,
    enemyBehavior34,
    enemyBehavior35,
    enemyBehavior36,
    enemyBehavior37,
    enemyBehavior38,
    enemyBehavior39,
    enemyBehavior40,
    enemyBehavior41,
    enemyBehavior42,
    enemyBehavior43,
    enemyBehavior44,
    enemyBehavior45,
    enemyBehavior46,
    enemyBehavior47,
    enemyBehavior48,
    enemyBehavior49,
    enemyBehavior50,
    enemyBehavior51,
    enemyBehavior52,
    enemyBehavior53,
    enemyBehavior54,
    enemyBehavior55,
    enemyBehavior56,
    enemyBehavior57,
    enemyBehavior58,
    enemyBehavior59,
    enemyBehavior60,
    enemyBehavior61,
    enemyBehavior62,
    enemyBehavior63,
    enemyBehavior64,
    enemyBehavior65,
    enemyBehavior66,
    enemyBehavior67,
    enemyBehavior68,
    enemyBehavior69,
    enemyBehavior70,
    enemyBehavior71,
    enemyBehavior72,
    enemyBehavior73,
    enemyBehavior74,
    enemyBehavior75,
    enemyBehavior76,
    enemyBehavior77,
    enemyBehavior78,
    enemyBehavior79,
    enemyBehavior80,
    enemyBehavior81,
    enemyBehavior82,
    enemyBehavior83,
    enemyBehavior84,
    enemyBehavior85,
    enemyBehavior86,
    enemyBehavior87,
    enemyBehavior88,
    enemyBehavior89,
    enemyBehavior90,
    enemyBehavior91,
    enemyBehavior92,
    enemyBehavior93,
    enemyBehavior94,
    enemyBehavior95,
    enemyBehavior96,
    enemyBehavior97,
    enemyBehavior98,
    enemyBehavior99,
    enemyBehavior100,
    enemyBehavior101,
    enemyBehavior102,
    enemyBehavior103,
    enemyBehavior104,
    enemyBehavior105,
    enemyBehavior106,
    enemyBehavior107,
    enemyBehavior108,
    enemyBehavior109,
    enemyBehavior110,
    enemyBehavior111,
    enemyBehavior112,
    enemyBehavior113,
    enemyBehavior114,
    enemyBehavior115,
    enemyBehavior116,
    enemyBehavior117,
    enemyBehavior118,
    enemyBehavior119,
    enemyBehavior120,
    enemyBehavior121,
    enemyBehavior122,
    enemyBehavior123,
    enemyBehavior124,
    enemyBehavior125,
    enemyBehavior126,
    enemyBehavior127,
    enemyBehavior128,
    enemyBehavior129,
    enemyBehavior130,
    enemyBehavior131,
    enemyBehavior132,
    enemyBehavior133,
    enemyBehavior134,
    enemyBehavior135,
    enemyBehavior136,
    enemyBehavior137,
    enemyBehavior138,
    enemyBehavior139,
    enemyBehavior140,
    enemyBehavior141,
    enemyBehavior142,
    enemyBehavior143,
    enemyBehavior144,
    enemyBehavior145,
    enemyBehavior146,
    enemyBehavior147,
    enemyBehavior148,
    enemyBehavior149,
    enemyBehavior150,
};
