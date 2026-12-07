cmake_minimum_required(VERSION 3.22)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(Couch-Keeper)
idf_build_set_property(CXX_COMPILE_OPTIONS "-std=gnu++23" APPEND)
