#include "test_utils.h"

#include <IHTA/Threading/thread_loop.h>

struct TestThreadLoop : public IHTA::Threading::CIHTAThreadLoop
{
	TestThreadLoop( ) : CIHTAThreadLoop( ) {}

	void ThreadBody( ) override
	{
		std::unique_lock lock { helperMutex };
		cv.wait( lock );

		threadBodyExecutions++;
	}

	void PreLoop( ) override
	{
		CIHTAThreadLoop::PreLoop( );
		PreLoopExecutions++;
	}
	void PostLoop( ) override
	{
		CIHTAThreadLoop::PostLoop( );
		PostLoopExecutions++;
	}

	std::atomic_int threadBodyExecutions { 0 };
	std::atomic_int PreLoopExecutions { 0 };
	std::atomic_int PostLoopExecutions { 0 };
	std::mutex helperMutex;
	std::condition_variable cv;
};

TEST_CASE( "ThreadLoop", "[IHTAUtilityLibs][IHTAThreading][Thread_Loop]" )
{
	TestThreadLoop threadLoop;

	CHECK( threadLoop.threadBodyExecutions == 0 );
	CHECK_FALSE( threadLoop.IsRunning( ) );

	CHECK( threadLoop.StartLoop( ) );
	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

	{
		std::lock_guard guard { threadLoop.helperMutex };
		std::this_thread::sleep_for( std::chrono::milliseconds( 5 ) );

		CHECK_FALSE( threadLoop.StartLoop( ) );
		CHECK( threadLoop.threadBodyExecutions == 0 );
		CHECK( threadLoop.PreLoopExecutions == 1 );
		CHECK( threadLoop.PostLoopExecutions == 0 );
		CHECK( threadLoop.IsRunning( ) );
	}

	threadLoop.cv.notify_all( );
	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

	{
		std::lock_guard guard { threadLoop.helperMutex };
		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

		CHECK_FALSE( threadLoop.StartLoop( ) );
		CHECK( threadLoop.threadBodyExecutions == 1 );
		CHECK( threadLoop.PreLoopExecutions == 1 );
		CHECK( threadLoop.PostLoopExecutions == 0 );
		CHECK( threadLoop.IsRunning( ) );
	}

	threadLoop.cv.notify_all( );
	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

	{
		std::lock_guard guard { threadLoop.helperMutex };
		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

		CHECK_FALSE( threadLoop.StartLoop( ) );
		CHECK( threadLoop.threadBodyExecutions == 2 );
		CHECK( threadLoop.PreLoopExecutions == 1 );
		CHECK( threadLoop.PostLoopExecutions == 0 );
		CHECK( threadLoop.IsRunning( ) );
	}

	threadLoop.StopLoop( );
	threadLoop.cv.notify_all( );
	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

	{
		std::lock_guard guard { threadLoop.helperMutex };
		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

		CHECK_FALSE( threadLoop.StartLoop( ) );
		CHECK( threadLoop.threadBodyExecutions == 3 );
		CHECK( threadLoop.PreLoopExecutions == 1 );
		CHECK( threadLoop.PostLoopExecutions == 1 );
		CHECK( threadLoop.IsRunning( ) ); // todo is a stopped thread loop still running?
	}

	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

	CHECK( threadLoop.IsRunning( ) );

	CHECK( threadLoop.Join( ) );

	std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

	CHECK_FALSE( threadLoop.IsRunning( ) );

	REQUIRE( true );
}

TEST_CASE( "ThreadLoop/correct destruction", "[IHTAUtilityLibs][IHTAThreading][Thread_Loop]" )
{
	auto thread = std::make_unique<TestThreadLoop>( );

	REQUIRE_NOTHROW( thread.reset( ) );
}