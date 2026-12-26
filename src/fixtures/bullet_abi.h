#include "player_abi.h"
#ifndef BULLET_LIFECYCLE_ABI_FIXTURE_H
#define BULLET_LIFECYCLE_ABI_FIXTURE_H

// TEMPORARY VALIDATION FIXTURE ONLY; not a reconstructed original header.
// Proven stride/offsets, provisional names, common scratch capacity hypothesis.
// Unobserved bytes below are unidentified storage, NOT a claim of original padding.
struct Bullet
{
    int active;
    int kind;
    int update;
    int count;
    int lifecycleCount;
    int unknown20;
    int red;
    int green;
    int blue;
    unsigned char unresolved36to43[8];
    int blendMode;
    int blendParam;
    int clearProtection;
    int unknown56;
    int unknown60;
    double x;
    double y;
    double moveX;
    double moveY;
    double angle;
    double speed;
    double unknown112;
    int counter[10];
    double value[10];
};

struct Bubble
{
    int active;
    int update;
    int count;
    int rangeMarker;
    double x;
    double y;
    double radius;
    double targetRadius;
    double red;
    double green;
    double blue;
    int counter[10];
    double value[10];
};

extern Bullet bullets[3000];
extern Bubble bubbles[32];


typedef void (*UpdateHandler)(int);
extern UpdateHandler updateHandlers[250];

#endif
