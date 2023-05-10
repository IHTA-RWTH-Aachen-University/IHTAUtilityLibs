#include <IHTA/Instrumentation/instrumentation.h>
#include <catch2/catch_all.hpp>
#include <spdlog/sinks/null_sink.h>

TEST_CASE( "IHTAInstrumentation::LoggerRegistry/LoggerCreation", "[IHTAInstrumentation][LoggerCreation][PrioHigh]" )
{
	IHTA::Instrumentation::LoggerRegistry::drop_all_registered_sinks( );
	auto dev_mode = GENERATE( true, false );

	SECTION( "New logger with no sinks" )
	{
		std::string logger_name = dev_mode ? "NoSinksDevMode" : "NoSinks";

		auto logger = IHTA::Instrumentation::LoggerRegistry::create_logger( logger_name, dev_mode );

		REQUIRE( logger->sinks( ).empty( ) );
		REQUIRE( logger->level( ) == ( dev_mode ? spdlog::level::level_enum::trace : spdlog::level::level_enum::info ) );

		SECTION( "No double creation" )
		{
			auto second_logger = IHTA::Instrumentation::LoggerRegistry::create_logger( logger_name, dev_mode );

			REQUIRE( logger == second_logger );
		}
	}

	SECTION( "New logger with sinks in registry" )
	{
		std::string logger_name = dev_mode ? "WithSinksDevMode" : "WithSinks";

		auto sink = std::make_shared<spdlog::sinks::null_sink_mt>( );

		IHTA::Instrumentation::LoggerRegistry::add_sink( sink );

		auto logger = IHTA::Instrumentation::LoggerRegistry::create_logger( logger_name, dev_mode );

		REQUIRE( !logger->sinks( ).empty( ) );
		auto sink_in_logger = std::find( logger->sinks( ).begin( ), logger->sinks( ).end( ), sink ) != logger->sinks( ).end( );
		REQUIRE( sink_in_logger );

		REQUIRE( logger->level( ) == ( dev_mode ? spdlog::level::level_enum::trace : spdlog::level::level_enum::info ) );

		SECTION( "No double creation" )
		{
			auto second_logger = IHTA::Instrumentation::LoggerRegistry::create_logger( logger_name, dev_mode );

			REQUIRE( logger == second_logger );
		}
	}
}

TEST_CASE( "IHTAInstrumentation::LoggerRegistry/SinkHandling", "[IHTAInstrumentation][SinkHandling][PrioHigh]" )
{
	IHTA::Instrumentation::LoggerRegistry::drop_all_registered_sinks( );

	auto sink = std::make_shared<spdlog::sinks::null_sink_mt>( );

	IHTA::Instrumentation::LoggerRegistry::add_sink( sink );

	auto logger1 = IHTA::Instrumentation::LoggerRegistry::create_logger( "SinkHandling1", false );

	IHTA::Instrumentation::LoggerRegistry::add_sink( sink );

	auto logger2 = IHTA::Instrumentation::LoggerRegistry::create_logger( "SinkHandling2", false );

	REQUIRE( logger1->sinks( ).size( ) == 1 );
	REQUIRE( logger2->sinks( ).size( ) == 1 );

	auto sink2 = std::make_shared<spdlog::sinks::null_sink_mt>( );

	IHTA::Instrumentation::LoggerRegistry::set_sinks_on_loggers( { sink, sink2 } );

	REQUIRE( logger1->sinks( ).size( ) == 2 );
	REQUIRE( logger2->sinks( ).size( ) == 2 );
}