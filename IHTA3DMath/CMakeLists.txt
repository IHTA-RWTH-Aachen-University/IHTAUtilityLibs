project (
	IHTA3DMath
	LANGUAGES CXX
	VERSION 1.0.0
)

option (IHTA_3D_MATH_UNIT_TESTS "Add unit tests for IHTA3DMath" OFF)

CPMAddPackage (
	NAME GLM
	GITHUB_REPOSITORY g-truc/glm
	GIT_TAG 1.0.3
	OPTIONS "GLM_BUILD_LIBRARY OFF" "GLM_BUILD_INSTALL OFF"
)


ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES include/IHTA/3DMath/3d_math.h include/IHTA/3DMath/vector.h include/IHTA/3DMath/quaternion.h src/IHTA/3DMath/vector.cpp
	NAMESPACE IHTA
	IDE_FOLDER IHTAUtilityLibs
	OUT_LIB LIB_TARGET
	OUT_TEST TEST_TARGET
	TEST_SOURCES test/dummy.cpp
	ADD_UNIT_TEST ${IHTA_3D_MATH_UNIT_TESTS}
)

target_link_libraries (${LIB_TARGET} PUBLIC $<BUILD_INTERFACE:glm::glm>)

packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
	DEPENDENCIES "glm"
	COMPATIBILITY ExactVersion
	NAMESPACE IHTA
	DISABLE_VERSION_SUFFIX YES
	VERSION_HEADER "IHTA_3d_math_version.h"
	EXPORT_HEADER "IHTA_3d_math_export.h"
)

# Needed so the object library knows the location of the generated headers from packageProject.
target_include_directories (${LIB_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")

if (IHTA_3D_MATH_UNIT_TESTS)
	target_include_directories (${TEST_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")
endif ()
