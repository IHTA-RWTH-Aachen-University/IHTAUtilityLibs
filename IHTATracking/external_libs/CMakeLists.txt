CPMAddPackage(
    NAME DTrackSDK
    GIT_TAG 8250c335697953c10350d84a4dba28315246f3e8 # Version 2.7
    GITHUB_REPOSITORY ar-tracking/DTrackSDK
)

if(DTrackSDK_ADDED)
    add_library(
        DTrackSDK STATIC
        ${DTrackSDK_SOURCE_DIR}/src/DTrackSDK.cpp ${DTrackSDK_SOURCE_DIR}/src/DTrackData.cpp
        ${DTrackSDK_SOURCE_DIR}/src/DTrackNet.cpp ${DTrackSDK_SOURCE_DIR}/src/DTrackParse.cpp
        ${DTrackSDK_SOURCE_DIR}/src/DTrackParser.cpp ${DTrackSDK_SOURCE_DIR}/Compatibility/DTrack2/DTrack2.cpp
    )
    # DTrackSDK is linked into the shared IHTATracking library.
    set_target_properties(DTrackSDK PROPERTIES POSITION_INDEPENDENT_CODE ON)
    add_library(ART::DTrackSDK ALIAS DTrackSDK)

    target_include_directories(
        DTrackSDK PUBLIC $<BUILD_INTERFACE:${DTrackSDK_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/DTrack>
    )

    if(WIN32)
        target_link_libraries(DTrackSDK ws2_32)
        # Subsystem Console is the default witch cmake
    endif()

    set_property(TARGET DTrackSDK PROPERTY FOLDER "external_libs")

    packageProject(
        NAME DTrackSDK
        VERSION 2.7.0
        BINARY_DIR ${PROJECT_BINARY_DIR}
        INCLUDE_DIR ${DTrackSDK_SOURCE_DIR}/include
        INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/DTrack
        DEPENDENCIES ""
        COMPATIBILITY ExactVersion
        NAMESPACE ART
        DISABLE_VERSION_SUFFIX YES
    )

    if(DTRACK_EXAMPLES)

        add_executable(DTrackUniversal ${DTrackSDK_SOURCE_DIR}/examples/example_universal.cpp)
        target_link_libraries(DTrackUniversal PRIVATE DTrackSDK)

        add_executable(DTrackListening ${DTrackSDK_SOURCE_DIR}/examples/example_listening.cpp)
        target_link_libraries(DTrackListening PRIVATE DTrackSDK)

    endif()

endif()

# NatNetSDK
if(WIN32)

    # Download and set directory
    CPMAddPackage(
        NAME NatNetSDK
        URL https://s3.amazonaws.com/naturalpoint/software/NatNetSDK/NatNet_SDK_2.10.zip
        # Link to v2.10 https://s3.amazonaws.com/naturalpoint/software/NatNetSDK/NatNet_SDK_2.10.zip Link to v4.0
        # https://s3.amazonaws.com/naturalpoint/software/NatNetSDK/NatNet_SDK_4.0.zip
        DOWNLOAD_ONLY ON
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(NatNetSDK_VERSION 2.10) # TODO: Read version from downloaded files in FindNatNetSDK.cmake file
    set(
        NatNetSDK_DIR
        ${NatNetSDK_SOURCE_DIR}
        PARENT_SCOPE
    )
endif()
