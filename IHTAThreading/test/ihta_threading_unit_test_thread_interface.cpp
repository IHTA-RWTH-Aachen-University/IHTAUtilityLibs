#include "test_utils.h"

#include <IHTA/Threading/thread.h>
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

	SECTION( "Yield" )
	{
		REQUIRE_NOTHROW( thread.YieldThread( ) );
	}
}

struct YieldTestThread : public IHTA::Threading::CIHTAThread
{
	YieldTestThread( ) : CIHTAThread( ) {}

	void ThreadBody( ) override
	{
		auto start = std::chrono::high_resolution_clock::now( );
		auto end   = start + std::chrono::microseconds( 1000 );
		do
		{
			YieldThread( );
		} while( std::chrono::high_resolution_clock::now( ) < end );
		auto actual_end = std::chrono::high_resolution_clock::now( );
		thread_sleep    = std::chrono::duration_cast<std::chrono::microseconds>( actual_end - start ).count( );
	}

	std::atomic<double> thread_sleep { 0 };
};

TEST_CASE( "Thread Interface/yielding", "[IHTAUtilityLibs][IHTAThreading][Thread_Interface]" )
{
	YieldTestThread thread;

	auto start = std::chrono::high_resolution_clock::now( );
	thread.YieldThread( );
	auto end = std::chrono::high_resolution_clock::now( );

	REQUIRE( ( end - start ) < std::chrono::microseconds( 250 ) );

	thread.Run( );
	thread.Join( );

	REQUIRE( thread.thread_sleep >= std::chrono::microseconds( 1000 ).count( ) );
}