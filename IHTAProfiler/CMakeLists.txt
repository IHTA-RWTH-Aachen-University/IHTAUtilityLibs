project (
	IHTAProfiler
	LANGUAGES CXX
	VERSION 1.0.0
)

# Add any external libraries
add_subdirectory (external_libs)

# Add the library
add_library (
	${PROJECT_NAME}
	include/IHTA/Profiler/profiler.h include/IHTA/Profiler/profiler_types.h src/IHTA/Profiler/profiler.cpp
	src/IHTA/Profiler/profiler_data.h src/IHTA/Profiler/profiler_key.h src/IHTA/Profiler/profiler_thread_storage.h
)
add_library (IHTA::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Set include directory for library
target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Linking
target_link_libraries (${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json)

# Required compiler features
target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_17)

# Collect the libs in an folder in the IDEs
set_property (TARGET ${PROJECT_NAME} PROPERTY FOLDER "IHTAUtilityLibs")

# Organize sources in folders
GroupSourcesByFolder (${PROJECT_NAME})

# Install & export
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
	VERSION_HEADER "IHTA_profiler_version.h"
	EXPORT_HEADER "IHTA_profiler_export.h"
)
