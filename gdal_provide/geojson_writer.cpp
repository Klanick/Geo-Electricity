#include "geojson_writer.h"

#include <gdal.h>
#include <ogrsf_frmts.h>
#include <ogr_spatialref.h>
#include <iostream>
#include <vector>
#include <optional>

using namespace std;

GeoJSONWriter::GeoJSONWriter(OGRSpatialReference *srs)
        : spatial_reference(srs) {
    GDALAllRegister();
    driver = GetGDALDriverManager()->GetDriverByName("GeoJSON");
    if (!driver) {
        cerr << "GeoJSON driver not available." << std::endl;
    }
}

void GeoJSONWriter::saveLineLayer(const string &filename, const string &layer_name, const vector<OGRLineString> &lines) const {
    GDALDataset *ds = driver->Create(filename.c_str(), 0, 0, 0, GDT_Unknown, nullptr);
    OGRLayer *layer = ds->CreateLayer(layer_name.c_str(), spatial_reference, wkbLineString, nullptr);

    for (const auto &line: lines) {
        OGRFeature *feat = OGRFeature::CreateFeature(layer->GetLayerDefn());
        feat->SetGeometry(const_cast<OGRLineString *>(&line));
        OGRErr err = layer->CreateFeature(feat);
        if (err != OGRERR_NONE) {
            std::cerr << "Failed to create feature in layer: " << layer_name << std::endl;
        }
        OGRFeature::DestroyFeature(feat);
    }
    GDALClose(ds);
}

void GeoJSONWriter::savePointLayer(const string &filename, const string &layer_name, const vector<OGRPoint> &points) const {
    GDALDataset *ds = driver->Create(filename.c_str(), 0, 0, 0, GDT_Unknown, nullptr);
    OGRLayer *layer = ds->CreateLayer(layer_name.c_str(), spatial_reference, wkbPoint, nullptr);

    for (const auto &point: points) {
        OGRFeature *feat = OGRFeature::CreateFeature(layer->GetLayerDefn());
        feat->SetGeometry(const_cast<OGRPoint *>(&point));
        OGRErr err = layer->CreateFeature(feat);
        if (err != OGRERR_NONE) {
            std::cerr << "Failed to create feature in layer: " << layer_name << std::endl;
        }
        OGRFeature::DestroyFeature(feat);
    }
    GDALClose(ds);
}