#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include <vector>
#include <cmath>
#include <map>
#include <tuple>

struct Point {
    double x, y;

    Point(double _x, double _y);

    Point operator+(double value) const;
    Point operator-(double value) const;
    Point operator+(const Point &p) const;
    Point operator-(const Point &p) const;

    bool operator<(const Point &other) const;
};

typedef std::tuple<Point, Point, Point> Angle;
typedef std::pair<Point, Point> Edge;
typedef std::pair<double, Edge> WeightEdge;
typedef std::pair<int, int> PairIndex;

double distance(const Point &a, const Point &b);
double angleValue(const Point &a, const Point &o, const Point &b);
bool isRightAngle(const Angle &angle, double tolerance);
bool isInsideAngle(const Angle &angle, const Point &v, double eps = 1e-3);
bool checkRightAngleCondition(const Angle &from, const Point &p, double alpha);
bool checkRightAngleCondition(const Angle &from, const Angle &to, double alpha);

#endif //GEOMETRY_UTILS_H