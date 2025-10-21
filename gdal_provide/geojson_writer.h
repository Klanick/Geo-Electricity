#ifndef GEOJSON_WRITER_H
#define GEOJSON_WRITER_H

#include <vector>
#include <string>
#include <gdal.h>
#include <ogrsf_frmts.h>

class OGRLineString;
class OGRPoint;
class OGRSpatialReference;

class GeoJSONWriter {
private:
    GDALDriver* driver;
    OGRSpatialReference* spatial_reference;

public:
    explicit GeoJSONWriter(OGRSpatialReference* spatial_reference = nullptr);
    ~GeoJSONWriter() = default;

    void saveLineLayer(const std::string& filename,
                       const std::string& layer_name,
                       const std::vector<OGRLineString>& lines) const;

    void savePointLayer(const std::string& filename,
                        const std::string& layer_name,
                        const std::vector<OGRPoint>& points) const;

    void setSpatialReference(OGRSpatialReference* srs) { this->spatial_reference = srs; }
};

#endif // GEOJSON_WRITER_H