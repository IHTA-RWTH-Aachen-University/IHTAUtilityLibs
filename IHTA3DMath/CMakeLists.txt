project (
	IHTA3DMath
	LANGUAGES CXX
	VERSION 1.0.0
)

option (IHTA_3D_MATH_UNIT_TESTS "Add unit tests for IHTA3DMath" OFF)

set (IHTA_3D_MATH_GLM_VERSION 1.0.3)
CPMAddPackage (
	NAME GLM
	GITHUB_REPOSITORY g-truc/glm
	GIT_TAG ${IHTA_3D_MATH_GLM_VERSION}
	OPTIONS "GLM_BUILD_LIBRARY OFF" "GLM_BUILD_INSTALL OFF"
)

# GLM's own install option also creates a global "uninstall" target, which
# collides with Eigen when both are dependencies. Install its headers and CMake
# targets here so the public GLM dependency works for installed consumers too.
if (GLM_ADDED)
	include (GNUInstallDirs)
	include (CMakePackageConfigHelpers)
	install (TARGETS glm glm-header-only EXPORT IHTA3DMathGLMTargets)
	install (DIRECTORY "${GLM_SOURCE_DIR}/glm" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
			 PATTERN "CMakeLists.txt" EXCLUDE)
	install (EXPORT IHTA3DMathGLMTargets NAMESPACE glm:: FILE glmConfig.cmake
			 DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/glm)
	write_basic_package_version_file (
		"${CMAKE_CURRENT_BINARY_DIR}/glmConfigVersion.cmake"
		VERSION ${IHTA_3D_MATH_GLM_VERSION}
		COMPATIBILITY AnyNewerVersion
		ARCH_INDEPENDENT
	)
	install (FILES "${CMAKE_CURRENT_BINARY_DIR}/glmConfigVersion.cmake"
			 DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/glm)
endif ()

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

target_link_libraries (${LIB_TARGET} PUBLIC glm::glm)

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
