cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

include (FetchContent)
FetchContent_Declare (
	IHTACMakeCommon
	GIT_REPOSITORY https://github.com/IHTA-RWTH-Aachen-University/IHTACMakeCommon
	GIT_TAG main
)
FetchContent_MakeAvailable (IHTACMakeCommon)

project (IHTAUtilityLibs LANGUAGES CXX C)

init_project ()

# ---Options---

# Shared libs switch
option (BUILD_SHARED_LIBS "Build shared librarys" ON)

option (WITH_IHTA_THREADING "Add IHTA Threading library" ON)
option (WITH_IHTA_TRACKING "Add IHTA Tracking library" ON)
option (WITH_IHTA_PROFILER "Add IHTA Profiler library" ON)
option (WITH_IHTA_INSTRUMENTATION "Add IHTA Instrumentation library" ON)
option (WITH_IHTA_3D_MATH "Add IHTA 3D math library" ON)
option (WITH_IHTA_FFT "Add IHTA Instrumentation library" ON)
option (WITH_IHTA_DIRECTIVITY "Add IHTA directivity library" ON)

# ---End: Options---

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
	add_subdirectory (IHTAProfiler)
	add_dependencies (${PROJECT_NAME} IHTA::IHTAProfiler)
	list (APPEND doc_folder IHTAProfiler)
endif ()

if (WITH_IHTA_INSTRUMENTATION)
	add_subdirectory (IHTAInstrumentation)
	add_dependencies (${PROJECT_NAME} IHTA::IHTAInstrumentation)
	list (APPEND doc_folder IHTAInstrumentation)
endif ()

if (WITH_IHTA_3D_MATH)
	add_subdirectory (IHTA3DMath)
	add_dependencies (${PROJECT_NAME} IHTA::IHTA3DMath)
	list (APPEND doc_folder IHTA3DMath)
endif ()

if (WITH_IHTA_FFT)
	add_subdirectory (IHTAFFT)
	add_dependencies (${PROJECT_NAME} IHTA::IHTAFFT)
	list (APPEND doc_folder IHTAFFT)
endif ()

if (WITH_IHTA_DIRECTIVITY)
	add_subdirectory (IHTADirectivity)
	add_dependencies (${PROJECT_NAME} IHTA::IHTADirectivity)
	list (APPEND doc_folder IHTADirectivity)
endif ()

set (DOXY_THEME ${IHTA_CMAKE_COMMON_DOCSTYLE_LANDED})
if (DOXYGEN_FOUND)
	option (DOXYGEN_RWTH_THEME "Use RWTH theme for doxygen doc" OFF)
	option (DOXYGEN_ADD_DEV_DOC "Add the deveopment documentation to doxygen doc" OFF)

	list (APPEND doc_folder doc)

	if (DOXYGEN_RWTH_THEME)
		set (DOXY_THEME ${IHTA_CMAKE_COMMON_DOCSTYLE_RWTH})
	endif ()

	build_doc (
		NAME IHTA_utils_doc
		ADD_DEV_SECTION ${DOXYGEN_ADD_DEV_DOC}
		README_MAINPAGE ${CMAKE_CURRENT_SOURCE_DIR}/README.md
		COLOR_STYLE ${DOXY_THEME}
		SOURCES ${doc_folder}
	)
endif ()
