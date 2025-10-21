#include "geometry_utils.h"

#include <vector>
#include <cmath>
#include <map>

using namespace std;

Point Point::operator+(double value) const { return {x + value, y + value}; }

Point Point::operator-(double value) const { return {x - value, y - value}; }

Point Point::operator+(const Point &p) const { return {x + p.x, y + p.y}; }

Point Point::operator-(const Point &p) const { return {x - p.x, y - p.y}; }

bool Point::operator<(const Point &other) const {
    if (x != other.x) return x < other.x;
    return y < other.y;
}

Point::Point(double _x, double _y) : x(_x), y(_y) {}

typedef tuple<Point, Point, Point> Angle;
typedef pair<Point, Point> Edge;
typedef pair<double, Edge> WeightEdge;
typedef pair<int, int> PairIndex;

double distance(const Point &a, const Point &b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double angleValue(const Point &a, const Point &o, const Point &b) {
    Point oa = a - o;
    Point ob = b - o;

    double dot = oa.x * ob.x + oa.y * ob.y;
    double det = oa.x * ob.y - oa.y * ob.x;

    return atan2(det, dot);
}

bool isRightAngle(const Angle &angle, double tolerance) {
    auto [a, o, b] = angle;
    return abs(M_PI_2 - abs(angleValue(a, o, b))) <= tolerance;
}

bool isInsideAngle(const Angle &angle, const Point &v, double eps) {
    auto [a, o, b] = angle;
    return angleValue(b, o, v) < -eps && angleValue(a, o, v) > eps;
}

bool checkRightAngleCondition(const Angle &from, const Point &p, double alpha) {
    auto [a, o, b] = from;
    return isRightAngle({b, o, p}, alpha) || isRightAngle({a, o, p}, alpha);
}

bool checkRightAngleCondition(const Angle &from, const Angle &to, double alpha) {
    Point from_point = get<1>(from);
    Point to_point = get<1>(to);
    return checkRightAngleCondition(from, to_point, alpha) && checkRightAngleCondition(to, from_point, alpha);
}