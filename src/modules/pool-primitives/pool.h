#pragma once
// Independent candidate physical model; names are provisional, not recovered symbols.
struct PlayerAttack {
    int active;
    int damage;
    int count;
    double x;
    double y;
    double move;
    double angle;
    double scale;
};

struct SmallPlayerAttack {
    int active;
    int damage;
    double x;
    double y;
};

extern PlayerAttack moving[80];
extern SmallPlayerAttack small[20];

void updateRising();
void updateDrifting();
void updateAngled();
void updateVertical32();
void updateVertical40();
void updateVertical56();
void updateSmallVertical();

int findRisingSlot();
int findDriftingSlot();
int findAngledSlot();
int findVertical32Slot();
int findVertical40Slot();
int findVertical56Slot();
int findSmallSlot();
