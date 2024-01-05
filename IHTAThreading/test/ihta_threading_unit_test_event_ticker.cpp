#include "test_utils.h"

#include <IHTA/Threading/thread_event_trigger.h>
#include <IHTA/Threading/ticker.h>
#include <numeric>

TEST_CASE( "ThreadEventTicker", "[IHTAUtilityLibs][IHTAThreading][EventTrigger][EventTicker]" )
{
	using namespace std::chrono_literals;

	IHTA::Threading::CIHTAThreadEvent overwrite_event;
	auto event          = std::make_shared<IHTA::Threading::CIHTAThreadEvent>( );
	auto single_shot    = std::make_shared<IHTA::Threading::CIHTAThreadEventTriggerSingleshot>( event );
	auto repeated_quick = std::make_shared<IHTA::Threading::CIHTAThreadEventTriggerRepeated>( event, 1 );
	auto repeated_slow  = std::make_shared<IHTA::Threading::CIHTAThreadEventTriggerRepeated>( event, 10 );

	std::atomic_int counter { 0 };
	std::atomic_bool running { true };
	std::chrono::high_resolution_clock::time_point start;
	std::chrono::high_resolution_clock::time_point end;

	std::vector<std::chrono::duration<double>> durations;

	std::thread testThread(
	    [&]( )
	    {
		    event->WaitForEvent( );
		    counter++;
		    end = std::chrono::high_resolution_clock::now( );
		    overwrite_event.SignalEvent( );
		    event->ResetThisEvent( );

		    overwrite_event.WaitForEvent( );

		    while( running )
		    {
			    start = std::chrono::high_resolution_clock::now( );
			    event->WaitForEvent( );
			    event->ResetThisEvent( );
			    end = std::chrono::high_resolution_clock::now( );
			    durations.emplace_back( end - start );
		    }
	    } );

	auto start_delay = 5;
	auto granularity = 2;

	auto ticker = std::make_unique<IHTA::Threading::CIHTATicker>( granularity, start_delay );
	REQUIRE( ticker->RegisterTrigger( single_shot ) );

	auto start_start = std::chrono::high_resolution_clock::now( );

	overwrite_event.WaitForEvent( );

	auto measured_delay = end - start_start;

	REQUIRE( measured_delay >= std::chrono::milliseconds( start_delay ) );
	REQUIRE( counter == 1 );

	overwrite_event.SignalEvent( );

	std::this_thread::sleep_for( std::chrono::milliseconds( 2 * granularity ) );
	REQUIRE( counter == 1 );
	REQUIRE( ticker->UnregisterTrigger( single_shot ) );
	REQUIRE_FALSE( ticker->UnregisterTrigger( single_shot ) );

	REQUIRE( ticker->RegisterTrigger( repeated_quick ) );

	std::this_thread::sleep_for( std::chrono::milliseconds( 50 * granularity ) );

	REQUIRE( ticker->UnregisterTrigger( repeated_quick ) );
	// Now the loop should not be triggered.
	REQUIRE_FALSE( durations.empty( ) );
	auto mean_duration = std::reduce( durations.begin( ), durations.end( ) ) / durations.size( );
	REQUIRE( mean_duration > 1ms );
	REQUIRE( mean_duration > 0.8 * granularity * 1ms );
	REQUIRE( mean_duration < 1.2 * granularity * 1ms );
	durations.clear( );

	REQUIRE( ticker->RegisterTrigger( repeated_slow ) );

	std::this_thread::sleep_for( std::chrono::milliseconds( 50 * granularity ) );

	REQUIRE( ticker->UnregisterTrigger( repeated_slow ) );
	// Now the loop should not be triggered.
	REQUIRE_FALSE( durations.empty( ) );
	mean_duration = std::reduce( durations.begin( ), durations.end( ) ) / durations.size( );
	REQUIRE( mean_duration > 0.8 * 10 * 1ms );
	REQUIRE( mean_duration < 1.2 * 10 * 1ms );

	// shutdown
	running = false;
	overwrite_event.SignalEvent( );
	event->SignalEvent( );

	testThread.join( );

	std::this_thread::sleep_for( 5ms );
	ticker->Join( );

	overwrite_event.SignalEvent( );
	event->SignalEvent( );
	ticker.reset( );
}