add_executable (instrumentation_example_exe example_exe/example_exe.cpp)

target_add_instrumentation (
	instrumentation_example_exe
	LOGGER_NAME
	Logger
	MACRO_PREFIX
	TEST
	INSTRUMENTATION_HEADER
	test_instrumentation.hpp
)
