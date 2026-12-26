#include "../modules/effects-and-shake/abi_fixture.h"
#include "../modules/scalar-helpers/scalar.h"
#include "../shared_state.h"

void updateVisualEffects()
{
    updateScreenShake();
    updateEffectLifetimes();
}

int createEffect(int kind, int color, double x, double y)
{
    for (int i = 0; i < 50; i++) {
        if (effects[i].active == 0) {
            effects[i].active = 1;
            effects[i].frame = 0;
            effects[i].x = x;
            effects[i].y = y;
            effects[i].kind = kind;
            effects[i].color = color;
            switch (kind) {
            case 0:
                soundRequests[21] = 1;
                break;
            case 1:
                soundRequests[30] = 1;
                break;
            case 10:
            case 12:
            case 13:
            case 15:
                soundRequests[23] = 1;
                break;
            }
            return i;
        }
    }
    return -1;
}

void updateEffectLifetimes()
{
    for (int i = 0; i < 50; i++) {
        if (effects[i].active == 1) {
            switch (effects[i].kind) {
            case 0:
                if (effects[i].frame == 20)
                    effects[i].active = 0;
                break;
            case 1:
                if (effects[i].frame == 32)
                    effects[i].active = 0;
                break;
            case 2:
                if (effects[i].frame == 32)
                    effects[i].active = 0;
                break;
            case 10:
                if (effects[i].frame == 40)
                    effects[i].active = 0;
                break;
            case 11:
                if (effects[i].frame == 20)
                    effects[i].active = 0;
                break;
            case 12:
                if (effects[i].frame == 40)
                    effects[i].active = 0;
                break;
            case 13:
                if (effects[i].frame == 40)
                    effects[i].active = 0;
                break;
            case 14:
                if (effects[i].frame == 32)
                    effects[i].active = 0;
                break;
            case 15:
                if (effects[i].frame == 40)
                    effects[i].active = 0;
                break;
            }
            effects[i].frame++;
        }
    }
}

