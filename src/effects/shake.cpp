#include "../modules/effects-and-shake/abi_fixture.h"
#include "../modules/scalar-helpers/scalar.h"
#include "../shared_state.h"

void startScreenShake(int strength, int frames)
{
    shakeState.shakeActive = 1;
    shakeState.shakeFrames = frames;
    shakeState.shakeStrength = strength;
}

void updateScreenShake()
{
    if (shakeState.shakeActive == 1) {
        shakeState.screenOffsetX = nextSequenceValue(shakeState.shakeStrength * 20) / 10.0 - shakeState.shakeStrength;
        shakeState.screenOffsetY = nextSequenceValue(shakeState.shakeStrength * 20) / 10.0 - shakeState.shakeStrength;
        if (shakeState.shakeFrames-- == 0) {
            shakeState.shakeFrames = 0;
            shakeState.shakeActive = 0;
            shakeState.screenOffsetX = 0.0;
            shakeState.screenOffsetY = 0.0;
        }
    }
}

