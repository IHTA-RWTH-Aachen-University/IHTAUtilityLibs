add_executable (instrumentation_test_exe test_executable/test_exe.cpp)

target_add_instrumentation (
	instrumentation_test_exe
	LOGGER_NAME
	Logger
	MACRO_PREFIX
	TEST
	INSTRUMENTATION_HEADER
	test_instrumentation.hpp
)
