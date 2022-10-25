#include "test_utils.h"

#include <IHTA/Threading/thread.h>

struct TestThread : public IHTA::Threading::CIHTAThread
{
	TestThread( ) : CIHTAThread( ) {}

	void ThreadBody( ) override
	{
		std::lock_guard guard { helperMutex };
		threadWasExecuted = true;
	}

	std::atomic_bool threadWasExecuted { false };
	std::mutex helperMutex;
};

TEST_CASE( "Thread", "[IHTAUtilityLibs][IHTAThreading][Thread]" )
{
	TestThread thread;

	REQUIRE_FALSE( thread.threadWasExecuted );
	REQUIRE_FALSE( thread.IsRunning( ) );

	{
		std::lock_guard guard { thread.helperMutex };

		thread.Run( );
		REQUIRE_FALSE( thread.threadWasExecuted );
		REQUIRE( thread.IsRunning( ) );
	}

	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

	REQUIRE( thread.threadWasExecuted );
	REQUIRE( thread.IsRunning( ) );

	REQUIRE( thread.Join( ) );
	REQUIRE_FALSE( thread.IsRunning( ) );
}