#include "input.h"
#include "DxLib.h"

#include "../../input-data.h"
unsigned int stateKey[256];
pad_t pad;
#include "../../pad-config.h"

int updateKeyboardTime()
{
    char state[256];
    GetHitKeyStateAll(state);
    for (int i = 0; i < 256; i++) {
        if (state[i] == 1)
            stateKey[i]++;
        else
            stateKey[i] = 0;
    }
    return 0;
}

int checkKeyboardTime(unsigned char key)
{
    return stateKey[key];
}

void mergeInputTime(int *current, int value)
{
    *current = *current > value ? *current : value;
}

int CheckStatePadOrKey(unsigned int key)
{
    if (key >= 0 && key < 16)
        return pad.key[key];
    else {
        printfDx("CheckStatePadOrKey‚É“n‚µ‚½’l‚ª•s³‚Å‚·\n");
        return -1;
    }
}

void updatePadOrKeyTime()
{
    int i, PadInput, mul = 1;
    PadInput = GetJoypadInputState(DX_INPUT_PAD1);
    for (i = 0; i < 16; i++) {
        if (PadInput & mul)
            pad.key[i]++;
        else
            pad.key[i] = 0;
        mul *= 2;
    }
    mergeInputTime(&pad.key[configpad.left], checkKeyboardTime(KEY_INPUT_LEFT));
    mergeInputTime(&pad.key[configpad.up], checkKeyboardTime(KEY_INPUT_UP));
    mergeInputTime(&pad.key[configpad.right], checkKeyboardTime(KEY_INPUT_RIGHT));
    mergeInputTime(&pad.key[configpad.down], checkKeyboardTime(KEY_INPUT_DOWN));
    mergeInputTime(&pad.key[configpad.shot], checkKeyboardTime(KEY_INPUT_Z));
    mergeInputTime(&pad.key[configpad.bomb], checkKeyboardTime(KEY_INPUT_X));
    mergeInputTime(&pad.key[configpad.slow], checkKeyboardTime(KEY_INPUT_LSHIFT));
    mergeInputTime(&pad.key[configpad.pause], checkKeyboardTime(KEY_INPUT_ESCAPE));
    mergeInputTime(&pad.key[configpad.skip], checkKeyboardTime(KEY_INPUT_LCONTROL));
}
