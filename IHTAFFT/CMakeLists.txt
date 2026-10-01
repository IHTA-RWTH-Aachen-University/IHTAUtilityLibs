project(
    IHTAFFT
    LANGUAGES CXX
    VERSION 1.0.0
)

option(IHTA_FFT_TESTS "Add unit test for IHTAInstrumentation" OFF)

add_subdirectory(external_libs)

add_library(${PROJECT_NAME} INTERFACE)
add_library(IHTA::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories(
    ${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}>
)

target_link_libraries(${PROJECT_NAME} INTERFACE pocketFFT::pocketFFT)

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
    VERSION_HEADER "IHTA_fft_version.h"
    EXPORT_HEADER "IHTA_fft_export.h"
)

if(IHTA_FFT_TESTS)
    ihta_add_test(
        NAME ${PROJECT_NAME}_test
        IDE_FOLDER IHTAUtilityLibs
        SOURCES test/fft_test.cpp
        COV_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(${PROJECT_NAME}_test PRIVATE IHTA::${PROJECT_NAME})

    target_compile_definitions(
        ${PROJECT_NAME}_test PRIVATE IHTA_TEST_RESOURCE_DIR="${CMAKE_CURRENT_LIST_DIR}/test/resources"
    )

    # increase the warning level for the test and enable all warnings and enable warnings as errors
    if(MSVC)
        target_compile_options(${PROJECT_NAME}_test PRIVATE /W4 /WX)
    else()
        target_compile_options(${PROJECT_NAME}_test PRIVATE -Wall -Wextra -pedantic -Werror)
    endif()
endif()
