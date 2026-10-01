project(
    IHTAProfiler
    LANGUAGES CXX
    VERSION 1.0.0
)

# Add any external libraries
add_subdirectory(external_libs)

ihta_add_library(
    NAME ${PROJECT_NAME}
    SOURCES include/IHTA/Profiler/profiler.h include/IHTA/Profiler/profiler_types.h src/IHTA/Profiler/profiler.cpp
    src/IHTA/Profiler/profiler_data.h src/IHTA/Profiler/profiler_key.h
    src/IHTA/Profiler/profiler_thread_storage.h
    NAMESPACE IHTA
    IDE_FOLDER IHTAUtilityLibs
    OUT_LIB LIB_TARGET
)

# Linking
target_link_libraries(${LIB_TARGET} PRIVATE nlohmann_json::nlohmann_json)

# Install & export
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
    VERSION_HEADER "IHTA_profiler_version.h"
    EXPORT_HEADER "IHTA_profiler_export.h"
)

# Needed so the object library knows the location of the generated headers from packageProject.
target_include_directories(${LIB_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")
