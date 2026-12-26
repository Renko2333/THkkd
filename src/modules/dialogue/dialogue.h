#pragma once
// Physical candidate from the original 192-byte reset at A73058 plus exact accesses.
// No original identifier/array-declaration uniqueness claimed. lineStep is the
// SAME location as prior coherent attackInhibit, not a separate global.
struct DialoguePosition { double x,y; };
struct DialogueState
{
    int event, frame, lineStep, waitFrames, speaker;
    int playerIds[3], enemyIds[3];
    int playerExpressions[3], enemyExpressions[3];
    int speakingCharacter;
    DialoguePosition playerPosition[3];
    double playerOffset;
    DialoguePosition enemyPosition[3];
    double enemyOffset,scale;
};
extern DialogueState dialogue;
extern int dialogueTitleTimer,dialogueTitleAlpha;
void initializeDialogue(int event);
void drawSpecialSceneVisuals();
