project(
    IHTAInstrumentation
    LANGUAGES CXX
    VERSION 1.0.0
)

option(IHTAINSTRUMENTATION_TESTS "Add unit test for IHTAInstrumentation" OFF)
option(IHTAINSTRUMENTATION_EXAMPLES "Add examples for IHTAInstrumentation" OFF)

add_subdirectory(external_libs)

ihta_add_library(
    NAME ${PROJECT_NAME}
    LIBRARY_TYPE SHARED
    SOURCES src/IHTA/Instrumentation/instrumentation.cpp include/IHTA/Instrumentation/instrumentation.h
    include/IHTA/Instrumentation/log_format.h
    NAMESPACE IHTA
    IDE_FOLDER IHTAUtilityLibs
    OUT_LIB LIB_TARGET
    TEST_SOURCES test/logger_registry_test.cpp
    ADD_UNIT_TEST ${IHTAINSTRUMENTATION_TESTS}
)

target_link_libraries(${LIB_TARGET} PUBLIC spdlog::spdlog_header_only)

include(cmake/add_instrumentation.cmake)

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
    VERSION_HEADER "IHTA_instrumentation_version.h"
    EXPORT_HEADER "IHTA_instrumentation_export.h"
)

# Needed so the object library knows the location of the generated headers from packageProject.
target_include_directories(${LIB_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")

if(IHTAINSTRUMENTATION_EXAMPLES)
    add_subdirectory(example)
endif()
