project(
    IHTATracking
    LANGUAGES CXX
    VERSION 1.0.0
)

option(DTRACK_EXAMPLES "Add the example executables for DTrackSDK" OFF)
option(IHTATRACKING_APPS "Add the applications for the IHTATracking lib" ON)

add_subdirectory(external_libs)

if(WIN32)
    # Find package settings
    find_package(NatNetSDK REQUIRED)
endif()

ihta_add_library(
    NAME ${PROJECT_NAME}
    SOURCES include/IHTA/Tracking/tracking.h include/IHTA/Tracking/utils.h src/IHTA/Tracking/tracking.cpp
    src/IHTA/Tracking/ART_tracking.h src/IHTA/Tracking/OptiTrack_tracking.h
    NAMESPACE IHTA
    IDE_FOLDER IHTAUtilityLibs
    OUT_LIB LIB_TARGET
)

target_link_libraries(${LIB_TARGET} PRIVATE ART::DTrackSDK)

if(WIN32)
    target_link_libraries(${LIB_TARGET} PRIVATE NatNetSDK::NatNetSDK)

    add_custom_command(
        TARGET ${LIB_TARGET}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${NatNetSDK_BINARIES} $<TARGET_FILE_DIR:${LIB_TARGET}>
        VERBATIM
    )
endif()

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
    VERSION_HEADER "IHTA_tracking_version.h"
    EXPORT_HEADER "IHTA_tracking_export.h"
)

# Needed so the object library knows the location of the generated headers from packageProject.
target_include_directories(${LIB_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")

if(WIN32)
    install(
        FILES ${NatNetSDK_BINARIES}
        DESTINATION ${CMAKE_INSTALL_BINDIR}
        COMPONENT ${PROJECT_NAME}
    )
endif()

if(IHTATRACKING_APPS)
    #	add_subdirectory (apps)
endif()
