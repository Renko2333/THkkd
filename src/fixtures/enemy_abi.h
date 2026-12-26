#include "../shared_state.h"
#ifndef ENEMY_LIFECYCLE_ABI_FIXTURE_H
#define ENEMY_LIFECYCLE_ABI_FIXTURE_H
// Temporary physical ABI validation fixture ONLY.
// Unrecovered storage is not claimed source padding or unnamed original fields.
struct Enemy
{
    int active;
    int kind;
    int update;
    int count;
    int unknown16;
    int health;
    int maxHealth;
    int unknown28;
    int unknown32;
    int serial;
    int unknown40;
    int unknown44;
    int unknown48;
    int unknown52;
    double x;
    double y;
    double unknown72;
    double unknown80;
    unsigned char unrecovered88to111[24];
    double unknown112;
    double unknown120;
    // Shared scratch-capacity candidate, not an original declaration proof.
    int counter[10];
    double value[10];
};
extern Enemy enemies[80];
// 8 observed kind values from all 45 original direct callsites; row stride20.
// Neither a historical array size nor its unobserved members is claimed.
extern int bossPortraitGraphs[8][5];


extern int sceneMode, subMode, sceneProgress, enemySerial;
#endif
