project(
    IHTA3DMath
    LANGUAGES CXX
    VERSION 1.0.0
)

option(IHTA_3D_MATH_UNIT_TESTS "Add unit tests for IHTA3DMath" OFF)

CPMAddPackage(
    NAME GLM
    GITHUB_REPOSITORY g-truc/glm
    GIT_TAG 1.0.3
    OPTIONS "GLM_BUILD_LIBRARY OFF" "GLM_BUILD_INSTALL OFF"
)

# Header-only library: consumers compile the inline definitions themselves.
add_library(${PROJECT_NAME} INTERFACE)
add_library(IHTA::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(
    ${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(${PROJECT_NAME} INTERFACE cxx_std_17)

# Supply GLM while building this source tree. Installed consumers provide GLM.
target_link_libraries(${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:glm::glm>)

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
    VERSION_HEADER "IHTA_3d_math_version.h"
)

if(IHTA_3D_MATH_UNIT_TESTS)
    ihta_add_test(
        NAME ${PROJECT_NAME}_test
        IDE_FOLDER IHTAUtilityLibs
        SOURCES test/vector_test.cpp test/quaternion_test.cpp test/plane_test.cpp test/polygon_test.cpp test/ray_test.cpp test/line_segment_test.cpp
        COV_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(${PROJECT_NAME}_test PRIVATE IHTA::${PROJECT_NAME})
endif()
