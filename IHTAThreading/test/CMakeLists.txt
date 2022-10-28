CPMAddPackage (
	NAME catch2
	GITHUB_REPOSITORY catchorg/Catch2
	VERSION 3.1.0
	OPTIONS "CATCH_INSTALL_DOCS OFF"
)

CPMAddPackage (
	NAME FakeIt
	GITHUB_REPOSITORY eranpeer/FakeIt
	GIT_TAG 2.3.0
	DOWNLOAD_ONLY ON
)

add_executable (
	IHTAThreadingUnitTest
	ihta_threading_unit_test_thread_interface.cpp ihta_threading_unit_test_thread.cpp
	ihta_threading_unit_test_thread_loop.cpp ihta_threading_unit_test_thread_event.cpp test_utils.h
)

target_include_directories (IHTAThreadingUnitTest PRIVATE ${FakeIt_SOURCE_DIR}/single_header/catch)

target_link_libraries (IHTAThreadingUnitTest PRIVATE Catch2::Catch2WithMain IHTA::IHTAThreading)

target_compile_features (IHTAThreadingUnitTest PUBLIC cxx_std_17)

set_property (TARGET IHTAThreadingUnitTest PROPERTY FOLDER "UnitTest/IHTAUtilityLibs")

set_property (TARGET Catch2 Catch2WithMain PROPERTY FOLDER "external_libs")
