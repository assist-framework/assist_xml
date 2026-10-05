cmake_minimum_required(VERSION 3.10)
project(assist_xml)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(tinyXML)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

find_package(assist_core REQUIRED)
find_package(assist_ast REQUIRED)
find_package(tinyXML REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})

target_link_libraries(${PROJECT_NAME} assist_core assist_ast tinyXML)

assist_create_plugin(${PROJECT_NAME}
    "description=XML parser used by Assist XML, FLOW and VIEW files"
    "persistence=silent"
    "ast-loader=extensions=.xml,.flow ast=scene"
    "ast-loader=extension=.view ast=view")
