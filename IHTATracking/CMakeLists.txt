project (
	IHTATracking
	LANGUAGES CXX
	VERSION 1.0.0
)

option (DTRACK_EXAMPLES "Add the example executables for DTrackSDK" OFF)
option (IHTATRACKING_APPS "Add the applications for the IHTATracking lib" ON)

add_subdirectory (external_libs)

# Find package settings
list (INSERT CMAKE_MODULE_PATH 0 ${CMAKE_CURRENT_SOURCE_DIR}/external_libs)
find_package (NatNetSDK REQUIRED)

add_library (
	${PROJECT_NAME} include/IHTA/Tracking/tracking.h include/IHTA/Tracking/utils.h src/IHTA/Tracking/tracking.cpp src/IHTA/Tracking/ART_tracking.h
					src/IHTA/Tracking/OptiTrack_tracking.h )
add_library (IHTA::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries (${PROJECT_NAME} PRIVATE ART::DTrackSDK)

if (WIN32)
	target_link_libraries (${PROJECT_NAME} PRIVATE NatNetSDK::NatNetSDK)
endif ()

add_custom_command (
	TARGET ${PROJECT_NAME}
	POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${NatNetSDK_BINARIES} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_17)

# If build out of ITACoreLibs project, add parent folder "ITACoreLibs"
if (NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set_property (TARGET ${PROJECT_NAME} PROPERTY FOLDER "IHTAUtilityLibs")
endif ()

# Organize sources in folders
GroupSourcesByFolder (${PROJECT_NAME})

packageProject (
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

if (WIN32)
	install (
		FILES ${NatNetSDK_BINARIES}
		DESTINATION ${CMAKE_INSTALL_BINDIR}
		COMPONENT ${PROJECT_NAME}
	)
endif ()

if (IHTATRACKING_APPS)
	add_subdirectory (apps)
endif ()
