#include "test_utils.h"

#include <IHTA/Threading/thread_interface.h>

TEST_CASE( "Thread Interface", "[IHTAUtilityLibs][IHTAThreading][Thread_Interface]" )
{
	fakeit::Mock<IHTA::Threading::IIHTAThread> threadMock;

	auto& thread = threadMock.get( );

	SECTION( "Identification" )
	{
		REQUIRE( thread.GetCallingThreadIdentity( ) == std::this_thread::get_id( ) );

		REQUIRE( thread.GetThreadIdentity( ) == std::thread::id { } );
	}

	SECTION( "Interface Methods" )
	{
		fakeit::Fake( Method( threadMock, Join ) );

		REQUIRE_NOTHROW( thread.Join( ) );

		fakeit::Verify( Method( threadMock, Join ) );
	}
}