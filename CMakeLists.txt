cmake_minimum_required(VERSION 3.16)
project(geo_electricity)

set(CMAKE_CXX_STANDARD 17)

find_package(GDAL REQUIRED)

add_executable(geo_electricity
        main.cpp
        config.cpp
        geometry_utils.cpp
        gdal_provide/ring_operations.cpp
        gdal_provide/geojson_writer.cpp
        gdal_provide/geojson_reader.cpp
)

target_link_libraries(geo_electricity PRIVATE GDAL::GDAL)