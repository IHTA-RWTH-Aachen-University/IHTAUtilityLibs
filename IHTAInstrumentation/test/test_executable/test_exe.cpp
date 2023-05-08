#include "test_instrumentation.hpp"

int main( )
{
	IHTA::Instrumentation::LoggerRegistry::create_default_sinks( "test.log" );

	TEST_WARN( "Foo" );

	TEST_INFO( "Bar" );

	return 0;
}