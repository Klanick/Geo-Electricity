#ifndef GEOJSON_READER_H
#define GEOJSON_READER_H

#include <vector>
#include <string>
#include <gdal.h>
#include <ogrsf_frmts.h>

class OGRGeometry;
class OGRSpatialReference;

class GeoJSONReader {
private:
    GDALDataset* dataset;

public:
    GeoJSONReader();
    ~GeoJSONReader();

    bool open(const std::string& filename);
    void close();

    [[nodiscard]] std::vector<OGRGeometry*> readGeometries(int layer_index = 0) const;
    [[nodiscard]] OGRSpatialReference* getSpatialReference(int layer_index = 0) const;
};

#endif // GEOJSON_READER_H