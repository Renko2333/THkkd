#ifndef SCALAR_HELPERS_H
#define SCALAR_HELPERS_H

extern int sequenceIndex;
extern int sequenceTable[1024];

double degreesToRadians(double angle);
double radiansToDegrees(double angle);
double nextSequenceValue(double maximum);
void approachValue(double *value, double target, double divisor);
double pointSegmentDistance(double x, double y, double x1, double y1, double x2, double y2);

#endif
