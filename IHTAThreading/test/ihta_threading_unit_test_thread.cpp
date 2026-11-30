#include "test_utils.h"

#include <IHTA/Threading/thread.h>
#include <IHTA/Threading/thread_model.h>

#if defined( IHTA_THREADING_POSIX )
bool CanSetRealtimePriority( )
{
	int policy = 0;
	sched_param orig_param {};
	if( pthread_getschedparam( pthread_self( ), &policy, &orig_param ) != 0 )
	{
		return false;
	}

	sched_param probe_param {};
	probe_param.sched_priority = sched_get_priority_min( SCHED_RR );
	int rc                     = pthread_setschedparam( pthread_self( ), SCHED_RR, &probe_param );
	if( rc == 0 )
	{
		// Restore original policy and priority so the test runner thread stays untouched
		pthread_setschedparam( pthread_self( ), policy, &orig_param );
		return true;
	}

	return rc != EPERM; // true for other errors (e.g., EINVAL), false when denied by permission
}
#endif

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

	SECTION( "Not started thread" )
	{
		REQUIRE( thread.Join( ) );
	}

	SECTION( "Started thread" )
	{
		{
			std::lock_guard guard { thread.helperMutex };

			REQUIRE( thread.Run( ) );
			REQUIRE_FALSE( thread.Run( ) );
			REQUIRE_FALSE( thread.threadWasExecuted );
			REQUIRE( thread.IsRunning( ) );
		}

		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

		REQUIRE( thread.threadWasExecuted );
		REQUIRE( thread.IsRunning( ) );

		REQUIRE( thread.Join( ) );
		REQUIRE_FALSE( thread.IsRunning( ) );
	}
}

TEST_CASE( "Thread Interface::Priority", "[IHTAUtilityLibs][IHTAThreading][Thread_Interface]" )
{
#if defined( IHTA_THREADING_POSIX )
	if( !CanSetRealtimePriority( ) )
	{
		SKIP( "SCHED_RR requires CAP_SYS_NICE / elevated privileges (EPERM)" );
	}
#endif

	TestThread thread;

	auto currentPriority = GENERATE( IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MIN_PRIORITY, IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MID_PRIORITY,
	                                 IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MAX_PRIORITY );

	REQUIRE_NOTHROW( thread.SetPriority( currentPriority ) );

	REQUIRE( thread.GetPriority( ) == currentPriority );

	thread.Run( );
	thread.Join( );
}

TEST_CASE( "Thread Interface::Auto join", "[IHTAUtilityLibs][IHTAThreading][Thread]" )
{
	auto thread = std::make_unique<TestThread>( );

	REQUIRE_NOTHROW( thread.reset( ) );
}