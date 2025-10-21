#include "config.h"

#include <fstream>
#include <iostream>

Config config;

bool Config::loadFromFile(const std::string &filename) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Config file '" << filename << "' not found, using defaults" << std::endl;
            return false;
        }

        json j;
        file >> j;

        if (j.contains("MAX_HDD")) MAX_HDD = j["MAX_HDD"];
        if (j.contains("MIN_HDD")) MIN_HDD = j["MIN_HDD"];
        if (j.contains("SEGMENT_STEP")) SEGMENT_STEP = j["SEGMENT_STEP"];
        if (j.contains("INPUT_FILENAME")) INPUT_FILENAME = j["INPUT_FILENAME"];
        if (j.contains("BASE_OUTPUT_FILENAME")) BASE_OUTPUT_FILENAME = j["BASE_OUTPUT_FILENAME"];

        if (j.contains("ALPHA_HDD_DEGREES")) {
            ALPHA_HDD_DEGREES = j["ALPHA_HDD_DEGREES"];
            ALPHA_HDD = ALPHA_HDD_DEGREES * M_PI / 180.0;
        } else if (j.contains("ALPHA_HDD")) {
            ALPHA_HDD = j["ALPHA_HDD"];
            ALPHA_HDD_DEGREES = ALPHA_HDD * 180.0 / M_PI;
        }

        std::clog << "Config loaded from '" << filename << "'" << std::endl;
        return true;

    } catch (const std::exception &e) {
        std::cerr << "Error loading config: " << e.what() << std::endl;
        return false;
    }
}

void Config::print() const {
    std::clog << "Configuration:" << std::endl;
    std::clog << "  MAX_HDD: " << MAX_HDD << std::endl;
    std::clog << "  MIN_HDD: " << MIN_HDD << std::endl;
    std::clog << "  ALPHA_HDD: " << ALPHA_HDD_DEGREES << " degrees, " << ALPHA_HDD << " radians" << std::endl;
    std::clog << "  SEGMENT_STEP: " << SEGMENT_STEP << std::endl;
    std::clog << "  INPUT_FILENAME: " << INPUT_FILENAME << std::endl;
    std::clog << "  BASE_OUTPUT_FILENAME: " << BASE_OUTPUT_FILENAME << std::endl;
}