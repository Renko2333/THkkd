#include "scalar.h"
#include <math.h>

void approachValue(double *value, double target, double divisor)
{
    *value = (target - *value) / divisor + *value;
}
