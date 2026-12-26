#include "scalar.h"
#include <math.h>

double nextSequenceValue(double maximum)
{
    sequenceIndex++;
    if (sequenceIndex >= 1024)
        sequenceIndex = 0;
    return (double)sequenceTable[sequenceIndex] / 10000.0 * (maximum + 1.0);
}

double radiansToDegrees(double angle)
{
    return angle * 180.0 / 3.1415926535898;
}

double degreesToRadians(double angle)
{
    return angle * 3.1415926535898 / 180.0;
}
