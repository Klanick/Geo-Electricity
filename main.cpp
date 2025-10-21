#include <ogrsf_frmts.h>
#include <ogr_spatialref.h>
#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <optional>
#include "config.h"
#include "geometry_utils.h"
#include "gdal_provide/ring_operations.h"
#include "gdal_provide/geojson_writer.h"
#include "gdal_provide/geojson_reader.h"

using namespace std;

template<typename T>
void update_min(std::optional<T>& current_min, const T& candidate) {
    if (!current_min.has_value() || candidate < current_min.value()) {
        current_min = candidate;
    }
}

template<typename K, typename V>
void update_min(std::unordered_map<K, V>& map, const K& key, const V& candidate) {
    auto it = map.find(key);
    if (it == map.end()) {
        map.emplace(key, candidate);
    } else if (candidate < it->second) {
        it->second = candidate;
    }
}

void saveGraphGeoJSONs(
        const vector<OGRLinearRing*>& trench_rings,
        const vector<Edge>& hdd_edges,
        OGRSpatialReference* srs,
        const string& basename
) {
    GeoJSONWriter geoJsonWriter(srs);

    vector<OGRPoint> trench_points;
    vector<OGRLineString> trench_lines;
    for (auto* ring : trench_rings) {
        for (int i = 0; i < ring->getNumPoints() - 1; ++i) {
            OGRPoint p1;
            ring->getPoint(i, &p1);
            trench_points.push_back(p1);

            OGRPoint p2;
            ring->getPoint(i + 1, &p2);
            OGRLineString line;
            line.addPoint(p1.getX(), p1.getY());
            line.addPoint(p2.getX(), p2.getY());
            trench_lines.push_back(line);
        }
    }

    set<Point> unique_hdd_vertices;
    vector<OGRLineString> hdd_lines;
    for (const auto& edge : hdd_edges) {
        unique_hdd_vertices.insert(edge.first);
        unique_hdd_vertices.insert(edge.second);

        OGRLineString line;
        line.addPoint(edge.first.x, edge.first.y);
        line.addPoint(edge.second.x, edge.second.y);
        hdd_lines.push_back(line);
    }

    vector<OGRPoint> hdd_points;
    vector<OGRLineString> transition_lines;
    for (const auto& p : unique_hdd_vertices) {
        hdd_points.emplace_back(p.x, p.y);

        OGRLineString line;
        line.addPoint(p.x, p.y);
        line.addPoint(p.x, p.y);
        transition_lines.push_back(line);
    }

    geoJsonWriter.savePointLayer(basename + "trench_vertices.geojson", "trench_vertices", trench_points);
    geoJsonWriter.savePointLayer(basename + "hdd_vertices.geojson", "hdd_vertices", hdd_points);


    geoJsonWriter.saveLineLayer(basename + "trench_edges.geojson", "trench_edges", trench_lines);
    geoJsonWriter.saveLineLayer(basename + "transition_edges.geojson", "transition_edges", transition_lines);
    geoJsonWriter.saveLineLayer(basename + "hdd_edges.geojson", "hdd_edges", hdd_lines);
}

int main() {
    config.loadFromFile();
    config.print();

    GeoJSONReader geoJsonReader;
    if (geoJsonReader.open(config.INPUT_FILENAME)) {
        OGRSpatialReference* srcSRS = geoJsonReader.getSpatialReference(0);
        vector<OGRGeometry *> geometries = geoJsonReader.readGeometries(0);
        geoJsonReader.close();

        if (geometries.empty()) {
            cerr << "Empty geometry collection at input" << endl;
            return 0;
        }

        OGRGeometry *unionGeometry = nullptr;
        for (auto &geometry : geometries) {
            if (unionGeometry == nullptr) {
                unionGeometry = geometry->clone();
            } else {
                OGRGeometry *temp = unionGeometry->Union(geometry);
                delete unionGeometry;
                unionGeometry = temp;
            }
        }
        if (unionGeometry) unionGeometry->segmentize(config.SEGMENT_STEP);

        vector<OGRLinearRing *> rings;
        extractRings(rings, unionGeometry);

        map<Point, PairIndex> search_field;
        for (int i = 0; i < rings.size(); i++) {
            int N = rings[i]->getNumPoints();
            for (int j = 0; j < N; j++) {
                search_field[getPoint(rings, {i, j})] = {i, j};
            }
        }

        vector<Edge> hdd_edges;
        for (int i1 = 0; i1 < rings.size(); i1++) {
            for (int j1 = 0; j1 < rings[i1]->getNumPoints(); j1++) {
                Point p1 = getPoint(rings, {i1, j1});

                unordered_map<int, WeightEdge> min_cross_edge_to_ring;
                pair<optional<WeightEdge>, optional<WeightEdge>> min_along_edges;

                auto lower_bound = search_field.lower_bound(p1 - config.MAX_HDD);
                auto upper_bound = search_field.upper_bound(p1 + config.MAX_HDD);
                for (auto it = lower_bound; it != upper_bound; it++) {
                    Point p2 = it->first;
                    auto [i2, j2] = it->second;

                    double dist = distance(p1, p2);
                    if (dist < config.MIN_HDD || dist > config.MAX_HDD) continue;
                    WeightEdge candidate = {dist, {p1, p2}};

                    Angle angle1 = getAngle(rings, {i1, j1});
                    Angle angle2 = getAngle(rings, {i2, j2});
                    if (isInsideAngle(angle1, p2)) {
                        if (checkRightAngleCondition(angle1, angle2, config.ALPHA_HDD)) {
                            update_min(min_cross_edge_to_ring, i2, candidate);
                        }
                    } else if (!isInsideAngle(angle2, p1)) {
                        if (i1 == i2) {
                            if (IsForwardRingDirection(rings[i1], j1, j2)) {
                                update_min(min_along_edges.first, candidate);
                            } else {
                                update_min(min_along_edges.second, candidate);
                            }
                        }
                    }
                }

                for (auto min_edge: min_cross_edge_to_ring) {
                    hdd_edges.push_back(min_edge.second.second);
                }
                hdd_edges.push_back(min_along_edges.first->second);
                hdd_edges.push_back(min_along_edges.second->second);
            }
        }

        saveGraphGeoJSONs(rings, hdd_edges, srcSRS, config.BASE_OUTPUT_FILENAME);

        for (auto geometry : geometries) delete geometry;
        delete unionGeometry;
    }

    cout << "Program completed" << endl;
    return 0;
}