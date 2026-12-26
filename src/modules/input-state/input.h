#ifndef INPUT_STATE_CANDIDATES_H
#define INPUT_STATE_CANDIDATES_H

#include "../../input-data.h"
#include "../../pad-config.h"

int CheckStatePadOrKey(unsigned int key);
void mergeInputTime(int *current, int value);
int checkKeyboardTime(unsigned char key);
int updateKeyboardTime();
void updatePadOrKeyTime();

#endif
