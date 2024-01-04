#include "test_utils.h"

#include <IHTA/Threading/thread_event.h>


TEST_CASE( "ThreadEvent", "[IHTAUtilityLibs][IHTAThreading][Thread_Event]" )
{
	IHTA::Threading::CIHTAThreadEvent event;

	SECTION( "SingleThread" )
	{
		std::atomic_int counter { 0 };

		std::thread testThread(
		    [&]( )
		    {
			    event.WaitForEvent( );
			    counter++;
			    event.ResetThisEvent( );

			    event.WaitForEvent( );
			    counter++;
			    event.ResetThisEvent( );
		    } );

		std::this_thread::sleep_for( std::chrono::milliseconds( 10 ) );

		CHECK( counter == 0 );

		event.SignalEvent( );
		std::this_thread::sleep_for( std::chrono::milliseconds( 10 ) );

		CHECK( counter == 1 );

		event.SignalEvent( );
		std::this_thread::sleep_for( std::chrono::milliseconds( 10 ) );

		REQUIRE( counter == 2 );

		testThread.join( );
	}

	SECTION( "MultipleThread" )
	{
		std::atomic_int counterFirst { 0 };
		std::atomic_int counterSecond { 0 };

		std::thread testThreadFirst(
		    [&]( )
		    {
			    event.WaitForEvent( );
			    counterFirst++;
			    event.ResetThisEvent( );

			    event.WaitForEvent( );
			    counterFirst++;
			    event.ResetThisEvent( );
		    } );

		std::thread testThreadSecond(
		    [&]( )
		    {
			    std::this_thread::sleep_for( std::chrono::milliseconds( 10 ) );
			    event.WaitForEvent( );
			    counterSecond++;
			    event.ResetThisEvent( );

			    event.WaitForEvent( );
			    counterSecond++;
			    event.ResetThisEvent( );
		    } );

		std::this_thread::sleep_for( std::chrono::milliseconds( 20 ) );

		CHECK( counterFirst == 0 );
		CHECK( counterSecond == 0 );

		event.SignalEvent( IHTA::Threading::CIHTAThreadEvent::ENotificationBehavior::NextScheduledThread );
		std::this_thread::sleep_for( std::chrono::milliseconds( 20 ) );

		CHECK( counterFirst == 1 );
		CHECK( counterSecond == 0 );

		event.SignalEvent( IHTA::Threading::CIHTAThreadEvent::ENotificationBehavior::NextScheduledThread );
		std::this_thread::sleep_for( std::chrono::milliseconds( 20 ) );

		CHECK( counterFirst == 1 );
		CHECK( counterSecond == 1 );

		// todo should a single invocation suffice to unlock all threads?
		event.SignalEvent( );
		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

		event.SignalEvent( );
		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

		CHECK( counterFirst == 2 );
		CHECK( counterSecond == 2 );

		testThreadFirst.join( );
		testThreadSecond.join( );
	}
}