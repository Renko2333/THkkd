#include "../all_bindings.h"
#include "../modules/geometry/geometry.h"
#include "../modules/scalar-helpers/scalar.h"
#include <math.h>

int circleIntersectsQuad(Point *corners, Point incomingCenter, double radius)
{
    // Preserve an observed, write-only floating-point point copy. This is
    // not invented alignment storage; why it was retained is unknown.
    Point center = {incomingCenter.x, incomingCenter.y};
    int i;
    double angle1, angle2;
    for (i = 0; i < 4; i++) {
        if (pointWithinRadius(corners[i], incomingCenter, radius) == 1.0)
            return 1;
    }
    angle1 = directedAngle(corners[0], corners[1], incomingCenter);
    angle2 = directedAngle(corners[2], corners[3], incomingCenter);
    if (0.0 <= angle1 && angle1 <= 1.5707963267949 &&
        0.0 <= angle2 && angle2 <= 1.5707963267949)
        return 1;
    for (i = 0; i < 4; i++) {
        if (pointSegmentDistance(incomingCenter.x, incomingCenter.y, corners[i].x, corners[i].y,
                                 corners[(i + 1) % 4].x, corners[(i + 1) % 4].y) < radius)
            return 1;
    }
    return 0;
}

double directedAngle(Point originPoint, Point firstPoint, Point secondPoint)
{
    // The original contains three separate field-wise floating-point copies.
    // Their source-level purpose and names are not uniquely recoverable.
    Point origin = {originPoint.x, originPoint.y};
    Point first = {firstPoint.x, firstPoint.y};
    Point second = {secondPoint.x, secondPoint.y};
    Point vA, vB;
    subtractPoints(&vA, &first, &origin);
    subtractPoints(&vB, &second, &origin);
    double crossZ = crossProduct(&vA, &vB);
    double dotValue = dotProduct(&vA, &vB);
    double theta = atan2(crossZ, dotValue);
    return theta;
}

void subtractPoints(Point *result, Point *a, Point *b)
{
    result->x = a->x - b->x;
    result->y = a->y - b->y;
}

double dotProduct(Point *a, Point *b)
{
    return a->x * b->x + a->y * b->y;
}

double crossProduct(Point *a, Point *b)
{
    return a->x * b->y - a->y * b->x;
}

double pointSegmentDistance(double x, double y, double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    double a = dx * dx + dy * dy;
    double b = (x1 - x) * dx + (y1 - y) * dy;
    double t = -b / a;
    if (t < 0.0)
        t = 0.0;
    else if (t > 1.0)
        t = 1.0;
    double tx = dx * t + x1;
    double ty = dy * t + y1;
    double distance = sqrt((x - tx) * (x - tx) + (y - ty) * (y - ty));
    return distance;
}

double pointWithinRadius(Point a, Point b, double radius)
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    if (dx * dx + dy * dy < radius * radius)
        return 1.0;
    else
        return 0.0;
}

