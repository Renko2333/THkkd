#include "../../fixtures/player_abi.h"
#pragma once
#include "DxLib.h"
struct BackgroundSlice {
    VECTOR center;
    VERTEX_3D vertices[6];
};
struct BackgroundPanel {
    int mode;
    int graph;
    int textureSize;
    int left, right, top, bottom;
    float halfWidth, halfHeight;
    float step;
    float front, back, frontLimit, backLimit;
    int sliceCount;
    BackgroundSlice slices[11];
};
extern BackgroundPanel backgroundPanels[11];
extern int backgroundPanelCount;
extern float quad[6][4];
void addBackgroundPanel(int graph,int textureSize,int left,int top,int right,int bottom,float halfWidth,float halfHeight,int mode,float front,float frontLimit,float backLimit,float back,float x,float y,int slices);

extern int sceneGraphs[8], backgroundCounters[10], subMode;
extern double backgroundValues[20];
void loadSceneGraphics(int);

void swapBackgroundSlices(BackgroundSlice*,BackgroundSlice*);
void updateBackgroundPanels();
void sortBackgroundSlices();
void drawBackgroundPanels();
