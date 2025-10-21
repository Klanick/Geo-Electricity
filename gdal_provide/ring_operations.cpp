#include "ring_operations.h"

#include <gdal.h>
#include <ogrsf_frmts.h>
#include <iostream>
#include <vector>
#include <map>

using namespace std;

Point getPoint(const OGRLinearRing *ring, int index) {
    return {ring->getX(index), ring->getY(index)};
}

Point getPoint(const vector<OGRLinearRing*> & rings, PairIndex index) {
    auto [i, j] = index;
    return getPoint(rings[i], j);
}

bool IsForwardRingDirection(OGRLinearRing *ring, int from, int to) {
    int n = ring->getNumPoints() - 1;
    int forward_distance = ((to - from) + n) % n;
    return forward_distance <= n / 2;
}

Angle getAngle(const OGRLinearRing *ring, int index) {
    int n = ring->getNumPoints() - 1;
    int prev = ((index - 1) + n) % n;
    int next = (index + 1) % n;

    return {getPoint(ring, prev), getPoint(ring, index), getPoint(ring, next)};
}

Angle getAngle(const vector<OGRLinearRing*> & rings, PairIndex index) {
    auto [i, j] = index;
    return getAngle(rings[i], j);
}

void extractRings(vector<OGRLinearRing *> &to, OGRPolygon *from) {
    to.push_back(from->getExteriorRing());
    for (int i = 0; i < from->getNumInteriorRings(); i++) {
        to.push_back(from->getInteriorRing(i));
    }
}

void extractRings(vector<OGRLinearRing *> &to, OGRMultiPolygon *from) {
    for (int i = 0; i < from->getNumGeometries(); i++) {
        extractRings(to, (OGRPolygon *) from->getGeometryRef(i));
    }
}

void extractRings(vector<OGRLinearRing *> &to, OGRGeometry *from) {
    if (!from) return;

    switch (wkbFlatten(from->getGeometryType())) {
        case wkbPolygon:
            extractRings(to, (OGRPolygon *) from);
            break;
        case wkbMultiPolygon:
            extractRings(to, (OGRMultiPolygon *) from);
            break;
        case wkbLinearRing:
            to.push_back((OGRLinearRing *) from);
            break;
        default:
            cerr << "Unsupported geometry type for ring extracting: " << from->getGeometryName() << endl;
    }
}