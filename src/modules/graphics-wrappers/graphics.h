#include "../../shared_state.h"
#ifndef GRAPHICS_WRAPPER_CANDIDATES_H
#define GRAPHICS_WRAPPER_CANDIDATES_H

extern unsigned char drawBrightness;


void setScaledDrawBright(double r, double g, double b);
void drawRightText(double x, double y, const char *text, int color, int font);
void drawCenterFormat(double x, double y, int color, const char *text);
void drawCenterText(double x, double y, const char *text, int color, int font);
void drawFieldGraph(int x, int y, int graph, int trans);
void drawModiGraphDouble(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans);
void drawRotaGraphDouble(double x, double y, double scale, double angle, int graph, int trans, int turn);
int decimalDigit(int number, int place);
void drawFieldModiGraph(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans);
void drawFieldRotaGraph(double x, double y, double scale, double angle, int graph, int trans, int turn);

#endif
