cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (IHTAUtilityLibs LANGUAGES CXX C)

# Set the install root folder if not specified by the user
if (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
	set (
		CMAKE_INSTALL_PREFIX
		${CMAKE_CURRENT_BINARY_DIR}/dist
		CACHE PATH "Install root directory" FORCE
	)
	set (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT OFF)
endif (CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)

if (NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY AND WIN32)
	set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/bin)
	set (CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/lib)
	set (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/lib)
endif ()

if (CMAKE_GENERATOR MATCHES "Visual Studio")
	set_property (GLOBAL PROPERTY USE_FOLDERS ON)
endif ()

# ---Options---

# Shared libs switch
option (BUILD_SHARED_LIBS "Build shared librarys" ON)

option (WITH_IHTA_THREADING "Add IHTA Threading library" ON)
option (WITH_IHTA_TRACKING "Add IHTA Tracking library" ON)
option (WITH_IHTA_PROFILER "Add IHTA Profiler library" ON)

# ---End: Options---

add_subdirectory (external_libs)

# Add all-build target (can also be used to check whether IHTAUtilityLibs are already included)
add_custom_target (
	${PROJECT_NAME}
	COMMAND ${CMAKE_COMMAND} -E echo "--------------------------------------------------"
	COMMAND ${CMAKE_COMMAND} -E echo "Finished building all IHTAUtilityLibs subprojects."
	COMMAND ${CMAKE_COMMAND} -E echo "--------------------------------------------------"
)
set_property (TARGET ${PROJECT_NAME} PROPERTY FOLDER "BuildProjectCollections")

# Add sub directories ...

set (doc_folder)

if (WITH_IHTA_THREADING)
	add_subdirectory (IHTAThreading)
	add_dependencies (${PROJECT_NAME} IHTA::IHTAThreading)
	list (APPEND doc_folder IHTAThreading)
endif ()

if (WITH_IHTA_TRACKING)
	add_subdirectory (IHTATracking)
	add_dependencies (${PROJECT_NAME} IHTA::IHTATracking)
	list (APPEND doc_folder IHTATracking)
endif ()

if (WITH_IHTA_PROFILER)
	add_subdirectory (IHTAPROFILER)
	add_dependencies (${PROJECT_NAME} IHTA::IHTAProfiler)
	list (APPEND doc_folder IHTAProfiler)
endif ()

include (cmake/doxygen.cmake)

set (DOXY_THEME ${CMAKE_CURRENT_SOURCE_DIR}/resources/landed.css)
if (DOXYGEN_FOUND)
	option (DOXYGEN_RWTH_THEME "Use RWTH theme for doxygen doc" OFF)
	option (DOXYGEN_ADD_DEV_DOC "Add the deveopment documentation to doxygen doc" OFF)

	if (DOXYGEN_RWTH_THEME)
		set (DOXY_THEME ${CMAKE_CURRENT_SOURCE_DIR}/resources/rwth.css)
	endif ()

	doxygen (
		ADD_DEV
		${DOXYGEN_ADD_DEV_DOC}
		README_MAINPAGE
		${CMAKE_CURRENT_SOURCE_DIR}/README.md
		LOGO
		${CMAKE_CURRENT_SOURCE_DIR}/resources/ihta.svg
		COLOR_STYLE
		${DOXY_THEME}
		SOURCES
		${doc_folder}
	)
endif ()
