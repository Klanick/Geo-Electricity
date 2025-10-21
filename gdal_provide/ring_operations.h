#ifndef RING_OPERATIONS_H
#define RING_OPERATIONS_H

#include <ogrsf_frmts.h>
#include <vector>
#include "../geometry_utils.h"

class OGRLinearRing;
class OGRPolygon;
class OGRMultiPolygon;
class OGRGeometry;

Point getPoint(const OGRLinearRing* ring, int index);
Point getPoint(const std::vector<OGRLinearRing*>& rings, PairIndex index);
bool IsForwardRingDirection(OGRLinearRing* ring, int from, int to);
Angle getAngle(const OGRLinearRing* ring, int index);
Angle getAngle(const std::vector<OGRLinearRing*>& rings, PairIndex index);
void extractRings(std::vector<OGRLinearRing*>& to, OGRPolygon* from);
void extractRings(std::vector<OGRLinearRing*>& to, OGRMultiPolygon* from);
void extractRings(std::vector<OGRLinearRing*>& to, OGRGeometry* from);

#endif // RING_OPERATIONS_H