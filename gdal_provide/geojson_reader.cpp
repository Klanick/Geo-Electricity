#include "geojson_reader.h"
#include <iostream>

using namespace std;

GeoJSONReader::GeoJSONReader() : dataset(nullptr) {
    GDALAllRegister();
}

GeoJSONReader::~GeoJSONReader() {
    close();
}

bool GeoJSONReader::open(const std::string& filename) {
    close();

    dataset = (GDALDataset*)GDALOpenEx(filename.c_str(), GDAL_OF_VECTOR, nullptr, nullptr, nullptr);
    if (!dataset) {
        cerr << "Can't open file: " << filename << std::endl;
        return false;
    }

    return true;
}

void GeoJSONReader::close() {
    if (dataset) {
        GDALClose(dataset);
        dataset = nullptr;
    }
}

std::vector<OGRGeometry*> GeoJSONReader::readGeometries(int layer_index) const {
    std::vector<OGRGeometry*> geometries;

    if (!dataset || layer_index >= dataset->GetLayerCount()) {
        return geometries;
    }

    OGRLayer* layer = dataset->GetLayer(layer_index);
    layer->ResetReading();

    OGRFeature* feature;
    while ((feature = layer->GetNextFeature()) != nullptr) {
        OGRGeometry* geometry = feature->GetGeometryRef();
        if (geometry) {
            geometries.push_back(geometry->clone());
        }
        OGRFeature::DestroyFeature(feature);
    }

    return geometries;
}

OGRSpatialReference* GeoJSONReader::getSpatialReference(int layer_index) const {
    if (!dataset || layer_index >= dataset->GetLayerCount()) {
        return nullptr;
    }

    OGRLayer* layer = dataset->GetLayer(layer_index);
    return layer->GetSpatialRef();
}