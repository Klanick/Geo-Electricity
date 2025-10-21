#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <cmath>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Config {
    double MAX_HDD = 300.0;
    double MIN_HDD = 30.0;
    double ALPHA_HDD = 2* M_PI_2 / 3;
    double ALPHA_HDD_DEGREES = 60.0;
    double SEGMENT_STEP = 10.0;

    std::string INPUT_FILENAME = "data/input.geojson";
    std::string BASE_OUTPUT_FILENAME = "data/output_";

    bool loadFromFile(const std::string& filename = "config.json");

    void print() const;
};

extern Config config;

#endif //CONFIG_H