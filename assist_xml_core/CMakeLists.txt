cmake_minimum_required(VERSION 3.5)
project(assist_xml_core)

set(CMAKE_CXX_STANDARD 20)
add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

find_package(assist_core REQUIRED)
find_package(assist_xml REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES}
    src/assist/xml/core/InternalData.cpp)

target_link_libraries(${PROJECT_NAME} assist_core assist_xml)

assist_create_autoload(${PROJECT_NAME} assist_core assist_xml)

