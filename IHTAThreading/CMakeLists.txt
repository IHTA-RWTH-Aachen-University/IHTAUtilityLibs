project (
	IHTAThreading
	LANGUAGES CXX
	VERSION 0.0.1
)

option (IHTATHREADING_UNIT_TESTS "Add unit tests for IHTATracking" OFF)

# Add the library
ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES include/IHTA/Threading/thread_interface.h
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
	NAMESPACE IHTA
	IDE_FOLDER IHTAUtilityLibs
	OUT_LIB LIB_TARGET
	OUT_TEST TEST_TARGET
	TEST_SOURCES
		test/ihta_threading_unit_test_thread_interface.cpp test/ihta_threading_unit_test_thread.cpp
		test/ihta_threading_unit_test_thread_loop.cpp test/ihta_threading_unit_test_thread_event.cpp
		test/ihta_threading_unit_test_event_ticker.cpp test/test_utils.h
	ADD_UNIT_TEST ${IHTATHREADING_UNIT_TESTS}
)

if (UNIX)
	find_package (Threads REQUIRED)
	target_link_libraries (${LIB_TARGET} PRIVATE Threads::Threads)
endif ()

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

# Needed so the object library knows the location of the generated headers from packageProject.
target_include_directories (${LIB_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")

if (IHTATHREADING_UNIT_TESTS)
	target_include_directories (${TEST_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")
endif ()
