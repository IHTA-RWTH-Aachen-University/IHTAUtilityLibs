project(
    IHTADirectivity
    LANGUAGES CXX
    VERSION 1.0.0
)

option(IHTA_DIRECTIVITY_TESTS "Add unit test for IHTADirectivity" OFF)

# The shared library needs PIC in its object library and static dependencies.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_subdirectory(external_libs)

ihta_add_library(
    NAME ${PROJECT_NAME}
    LIBRARY_TYPE SHARED
    SOURCES src/IHTA/Directivity/directivity.cpp src/IHTA/Directivity/directivity_SOFA.hpp
    src/IHTA/Directivity/directivity_SOFA.cpp src/IHTA/Directivity/directivity_DAFF.hpp
    src/IHTA/Directivity/directivity_DAFF.cpp
    NAMESPACE IHTA
    IDE_FOLDER IHTAUtilityLibs
    OUT_LIB LIB_TARGET
    TEST_SOURCES tests/test_load_directivity.cpp
    ADD_UNIT_TEST ${IHTA_DIRECTIVITY_TESTS}
    TEST_INTERNALS
    OUT_TEST TEST_TARGET
)

target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE netcdf-cxx4
    PUBLIC nanoflann
)

target_link_libraries(
    ${PROJECT_NAME}_object
    PRIVATE netcdf-cxx4
    PUBLIC nanoflann
)

if(IHTA_DIRECTIVITY_TESTS)
    target_link_libraries(${TEST_TARGET} PRIVATE nanoflann)
    target_compile_definitions(${TEST_TARGET} PRIVATE TEST_RESOURCE_DIR="${CMAKE_CURRENT_LIST_DIR}/tests/resources")
endif()
install(TARGETS netcdf-cxx4 EXPORT ${PROJECT_NAME}Targets)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

packageProject(
    NAME ${PROJECT_NAME}
    VERSION ${PROJECT_VERSION}
    BINARY_DIR ${PROJECT_BINARY_DIR}
    INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
    INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    DEPENDENCIES ""
    COMPATIBILITY ExactVersion
    NAMESPACE IHTA
    DISABLE_VERSION_SUFFIX YES
    VERSION_HEADER "IHTA_directivity_version.h"
    EXPORT_HEADER "IHTA_directivity_export.h"
)

# Needed so the object library knows the location of the generated headers from packageProject.
target_include_directories(${LIB_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")
