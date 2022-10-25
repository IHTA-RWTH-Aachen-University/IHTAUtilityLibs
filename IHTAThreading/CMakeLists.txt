project (
	IHTAThreading
	LANGUAGES CXX
	VERSION 0.0.1
)

option (IHTATHREADING_UNIT_TESTS "Add unit tests for IHTATracking" OFF)

# Add the library
add_library (
	${PROJECT_NAME}
	include/IHTA/Threading/thread_interface.h
	src/IHTA/Threading/thread_interface.cpp
	include/IHTA/Threading/thread.h
	src/IHTA/Threading/thread.cpp
	include/IHTA/Threading/thread_loop.h
	src/IHTA/Threading/thread_loop.cpp
	include/IHTA/Threading/thread_event.h
	src/IHTA/Threading/thread_event.cpp
	include/IHTA/Threading/ticker.h
	src/IHTA/Threading/ticker.cpp
	include/IHTA/Threading/thread_event_trigger.h
	src/IHTA/Threading/thread_event_trigger.cpp
	include/IHTA/Threading/thread_model.h
)
add_library (IHTA::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Set include directory for library
target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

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
	VERSION_HEADER "IHTA_threading_version.h"
	EXPORT_HEADER "IHTA_threading_export.h"
)

if (IHTATHREADING_UNIT_TESTS)
	add_subdirectory (test)
endif ()
