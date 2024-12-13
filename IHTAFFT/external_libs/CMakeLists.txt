CPMAddPackage (
	NAME pocketFFT
	GIT_REPOSITORY https://gitlab.mpcdf.mpg.de/mtr/pocketfft
	DOWNLOAD_ONLY TRUE
	GIT_TAG cpp
)

if (pocketFFT_ADDED)
	add_library (pocketFFT INTERFACE)
	add_library (pocketFFT::pocketFFT ALIAS pocketFFT)
	target_include_directories (pocketFFT INTERFACE ${pocketFFT_SOURCE_DIR})

	target_include_directories (
		pocketFFT SYSTEM INTERFACE $<BUILD_INTERFACE:${pocketFFT_SOURCE_DIR}>
								   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/pocketFFT>
	)

	packageProject (
		NAME pocketFFT
		VERSION 1.0.0
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DIR ${pocketFFT_SOURCE_DIR}
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		DEPENDENCIES ""
		COMPATIBILITY ExactVersion
		NAMESPACE pocketFFT
		DISABLE_VERSION_SUFFIX YES
	)
endif ()

set_target_properties (pocketFFT PROPERTIES FOLDER "external_libs")
