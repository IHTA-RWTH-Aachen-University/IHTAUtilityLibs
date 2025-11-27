CPMAddPackage (
	NAME zlib
	GITHUB_REPOSITORY madler/zlib
	GIT_TAG v1.2.13
)

set (AVAILABLE_SUB_PROJECTS zlib)
if (NOT TARGET ZLIB::ZLIB)
	add_library (ZLIB::ZLIB ALIAS zlibstatic)
endif ()

install (TARGETS zlibstatic EXPORT netCDFTargets)

set (HDF5_EXTERNALLY_CONFIGURED TRUE)
set (HDF5_LIB_DEPENDENCIES zlibstatic)
set (H5_ZLIB_HEADER "zlib.h")
set (H5_ZLIB_INCLUDE_DIRS ${zlib_SOURCE_DIR} ${zlib_BINARY_DIR})
set (H5_ZLIB_LIBRARIES zlibstatic)

CPMAddPackage (
	NAME hdf5
	GITHUB_REPOSITORY HDFGroup/hdf5
	GIT_TAG hdf5_1.14.6
	OPTIONS "BUILD_TESTING OFF" "HDF5_BUILD_EXAMPLES OFF" "HDF5_BUILD_TOOLS OFF" "DOXYGEN_FOUND FALSE"
			"BUILD_SHARED_LIBS OFF"
)

if (hdf5_ADDED)
	set_property (TARGET hdf5-static PROPERTY FOLDER "external_libs/hdf5/libraries")
	set_property (TARGET hdf5_hl-static PROPERTY FOLDER "external_libs/hdf5/libraries/hl")
	set_property (TARGET mirror_server mirror_server_stop PROPERTY FOLDER "external_libs/hdf5/utils")
	target_link_libraries (hdf5-static PRIVATE zlibstatic)
	target_link_libraries (hdf5_hl-static PRIVATE zlibstatic)

	set (AVAILABLE_SUB_PROJECTS ${AVAILABLE_SUB_PROJECTS} hdf5)
	set (HDF5_VERSION 1.14.6)
	set (HDF5_INCLUDE_DIRS "${hdf5_SOURCE_DIR}/src" "${hdf5_BINARY_DIR}/src")
	set (HDF5_INCLUDE_DIR "${hdf5_SOURCE_DIR}/src" "${hdf5_BINARY_DIR}/src")
	add_library (HDF5::HDF5 INTERFACE IMPORTED)
	target_link_libraries (HDF5::HDF5 INTERFACE hdf5-static hdf5_hl-static)
	add_library (hdf5::hdf5_hl INTERFACE IMPORTED)
	target_link_libraries (hdf5::hdf5_hl INTERFACE hdf5_hl-static)
endif ()

set (ZLIB_LIBRARY zlibstatic)

CPMAddPackage (
	NAME netcdf-c
	GITHUB_REPOSITORY Unidata/netcdf-c
	GIT_TAG v4.9.3
	OPTIONS "NETCDF_ENABLE_TESTS OFF"
			"NETCDF_ENABLE_EXAMPLES OFF"
			"NETCDF_ENABLE_REMOTE_FUNCTIONALITY OFF"
			"NETCDF_ENABLE_DAP_REMOTE_TESTS OFF"
			"NETCDF_BUILD_UTILITIES OFF"
			"NETCDF_ENABLE_NCZARR_ZIP OFF"
			"NETCDF_ENABLE_NCZARR OFF"
			"BUILD_SHARED_LIBS OFF"
			PATCHES
			${CMAKE_CURRENT_LIST_DIR}/patches/netcdf.patch
)

if (netcdf-c_ADDED)
	set_property (TARGET dispatch netcdf netcdf3 netcdf4 netcdfhdf5 PROPERTY FOLDER "external_libs/netcdf")

	if (TARGET nczstdfilters)
		set_property (
			TARGET h5bzip2
				   h5deflate
				   h5fletcher32
				   h5misc
				   h5noop
				   h5noop1
				   h5shuffle
				   h5unknown
				   ncpoco
				   nczhdf5filters
				   nczmisc
				   nczstdfilters
			PROPERTY FOLDER "external_libs/netcdf"
		)
	endif ()
endif ()

CPMAddPackage (
	NAME netcdf-cxx4
	GITHUB_REPOSITORY Unidata/netcdf-cxx4
	GIT_TAG v4.3.1
	SOURCE_SUBDIR cxx4
	OPTIONS "BUILD_SHARED_LIBS OFF"
)

if (netcdf-cxx4_ADDED)

	target_link_libraries (
		netcdf-cxx4
		PUBLIC netcdf
		PRIVATE HDF5::HDF5
	)
	set_property (TARGET netcdf-cxx4 PROPERTY FOLDER "external_libs/netcdf")
	set_property (TARGET netcdf-cxx4 PROPERTY WINDOWS_EXPORT_ALL_SYMBOLS TRUE)
endif ()

CPMAddPackage (
	NAME nanoflann
	GITHUB_REPOSITORY jlblancoc/nanoflann
	GIT_TAG v1.7.1
)

CPMAddPackage (
	NAME openDAFF
	GIT_REPOSITORY https://git.code.sf.net/p/opendaff/git
	GIT_TAG master
	# OPTIONS "OPENDAFF_BUILD_DAFFLIBS_SHARED ${BUILD_SHARED_LIBS}" EXCLUDE_FROM_ALL TRUE
	DOWNLOAD_ONLY ON
)

if (openDAFF_ADDED)
	add_library (
		DAFF
		"${openDAFF_SOURCE_DIR}/include/DAFF.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContent.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentDFT.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentIR.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentMPS.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentMS.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentPS.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFDefs.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFMetadata.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFProperties.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFReader.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFSCTransform.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFUtils.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFHeader.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFMetadataImpl.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFMetadataImpl.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFPropertiesImpl.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFReader.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFReaderImpl.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFReaderImpl.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFSCTransform.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFUtils.cpp"
		"${openDAFF_SOURCE_DIR}/src/Utils.h"
		"${openDAFF_SOURCE_DIR}/src/Utils.cpp"
	)

	target_include_directories (
		DAFF PUBLIC $<BUILD_INTERFACE:${openDAFF_SOURCE_DIR}/include>
					$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/openDAFF>
	)

	target_compile_definitions (DAFF PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,DAFF_DLL,> $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,DAFF_DLL_EXPORTS,>)

	set_target_properties (DAFF PROPERTIES FOLDER "external_libs")

	packageProject (
		NAME DAFF
		VERSION 17.0.0
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DIR ${openDAFF_SOURCE_DIR}/include
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/openDAFF
		COMPATIBILITY ExactVersion
		NAMESPACE DAFF
		DEPENDENCIES ""
		DISABLE_VERSION_SUFFIX YES
	)
endif ()
