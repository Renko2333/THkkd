#include "../../shared_state.h"
#include "fixture.h"

void movePlayer()
{
    int leftDuration=CheckStatePadOrKey(configpad.left);
    int rightDuration=CheckStatePadOrKey(configpad.right);
    int upDuration=CheckStatePadOrKey(configpad.up);
    int downDuration=CheckStatePadOrKey(configpad.down);
    if(player.state==1) return;
    if(leftDuration && rightDuration) {
        leftDuration=0;
        rightDuration=0;
    }
    if(upDuration && downDuration) {
        upDuration=0;
        downDuration=0;
    }
    if(leftDuration>0) player.animationIndex+=8;
    else if(rightDuration>0) player.animationIndex+=4;
    if(CheckStatePadOrKey(configpad.slow)>0) {
        if(leftDuration) {
            if(upDuration) {
                player.x-=player.slowDiagonalSpeed;
                player.y-=player.slowDiagonalSpeed;
            } else if(downDuration) {
                player.x-=player.slowDiagonalSpeed;
                player.y+=player.slowDiagonalSpeed;
            } else {
                player.x-=player.slowSpeed;
            }
        } else if(rightDuration) {
            if(upDuration) {
                player.x+=player.slowDiagonalSpeed;
                player.y-=player.slowDiagonalSpeed;
            } else if(downDuration) {
                player.x+=player.slowDiagonalSpeed;
                player.y+=player.slowDiagonalSpeed;
            } else {
                player.x+=player.slowSpeed;
            }
        } else if(upDuration) {
            player.y-=player.slowSpeed;
        } else if(downDuration) {
            player.y+=player.slowSpeed;
        }
    } else {
        if(leftDuration) {
            if(upDuration) {
                player.x-=player.fastDiagonalSpeed;
                player.y-=player.fastDiagonalSpeed;
            } else if(downDuration) {
                player.x-=player.fastDiagonalSpeed;
                player.y+=player.fastDiagonalSpeed;
            } else {
                player.x-=player.fastSpeed;
            }
        } else if(rightDuration) {
            if(upDuration) {
                player.x+=player.fastDiagonalSpeed;
                player.y-=player.fastDiagonalSpeed;
            } else if(downDuration) {
                player.x+=player.fastDiagonalSpeed;
                player.y+=player.fastDiagonalSpeed;
            } else {
                player.x+=player.fastSpeed;
            }
        } else if(upDuration) {
            player.y-=player.fastSpeed;
        } else if(downDuration) {
            player.y+=player.fastSpeed;
        }
    }
    if(player.x<8.0) player.x=8.0;
    else if(376.0<player.x) player.x=376.0;
    if(player.y<16.0) player.y=16.0;
    else if(432.0<player.y && (player.state!=2 || player.stateFrame>39))
        player.y=432.0;
}

void updatePlayerLife()
{
    if(player.state==1) {
        drawBrightness=80;
        nextSequenceValue(1);
        if(player.stateFrame>selectCharacter(16,8,8)) {
            player.state=2;
            player.stateFrame=0;
            player.invulnerabilityTimer=310;
            bossState.phaseMiss=1;
            drawBrightness=255;
            if(difficulty==5) {
                suppressMusicBanner=5;
                menuValues[MENU_STATE]=0;
                menuValues[MENU_PAUSE_SELECTION]=0;
            } else if(player.lives--==0) {
                suppressMusicBanner=2+(practiceMode!=0);
                playMusic(17,1);
                menuValues[MENU_STATE]=0;
                menuValues[MENU_PAUSE_SELECTION]=0;
            } else {
                scatterPlayerPowerItems();
                createEffect(11,GetColor(255,255,255),player.x,player.y);
                player.power=0;
                initializeOptions(0,0);
                if(player.bombs<=1) player.bombs=2;
                player.x=192.0;
                player.y=480.0;
                if(sceneMode==5 && subMode==3 && sceneProgress==11 && bossState.specialCounter==2)
                    bubbles[0].targetRadius=50.0;
            }
        }
    }
    if(player.state==2) {
        nextSequenceValue(1);
        if(player.stateFrame<=39) player.y-=1.5;
        else if(player.stateFrame>=280) {
            player.state=0;
            player.stateFrame=0;
        }
    }
    if(player.invulnerabilityTimer>=1) {
        player.invulnerabilityTimer--;
        if(player.bombTimer>=1 && --player.bombTimer==0) {
            drawBrightness=255;
            setMovementScale(1.0);
        }
    }
    player.stateFrame++;
    player.animationFrame++;
    player.animationIndex=(int)(player.stateFrame*0.1)%4;
    if(player.clearBonusFrame!=0 && --player.clearBonusFrame==0 && practiceMode!=0) {
        suppressMusicBanner=4;
        menuValues[MENU_STATE]=0;
        menuValues[MENU_PAUSE_SELECTION]=0;
    }
}
