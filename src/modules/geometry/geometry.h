#ifndef GEOMETRY_CANDIDATES_H
#define GEOMETRY_CANDIDATES_H

struct Point {
    double x, y;
};

double pointWithinRadius(Point a, Point b, double radius);
double crossProduct(Point *a, Point *b);
double dotProduct(Point *a, Point *b);
void subtractPoints(Point *result, Point *a, Point *b);
double directedAngle(Point origin, Point first, Point second);
int circleIntersectsQuad(Point *corners, Point center, double radius);
int circlesOverlap(double x1, double y1, double x2, double y2, double radius1, double radius2);

#endif
