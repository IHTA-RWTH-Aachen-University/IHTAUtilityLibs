#include "IHTA/Instrumentation/instrumentation.h"

std::vector<std::shared_ptr<spdlog::logger>> IHTA::Instrumentation::LoggerRegistry::logger_registry = { };
std::vector<spdlog::sink_ptr> IHTA::Instrumentation::LoggerRegistry::sink_registry                  = { };


std::shared_ptr<spdlog::logger> IHTA::Instrumentation::LoggerRegistry::create_logger( std::string t_logger_name )
{
	auto logger = spdlog::get( t_logger_name );

	if( !logger )
	{
		if( sink_registry.empty( ) )
		{
			logger = std::make_shared<spdlog::logger>( t_logger_name );
			spdlog::register_logger( logger );
		}
		else
		{
			logger = std::make_shared<spdlog::logger>( t_logger_name, std::begin( sink_registry ), std::end( sink_registry ) );
			spdlog::register_logger( logger );
		}

		logger_registry.push_back( logger );
	}

	return logger;
}

std::shared_ptr<spdlog::logger> IHTA::Instrumentation::LoggerRegistry::get_logger( std::string t_logger_name )
{
	auto logger = spdlog::get( t_logger_name );

	if( !logger )
	{
		return create_logger( t_logger_name );
	}

	return logger;
}

const std::vector<std::shared_ptr<spdlog::logger>>& IHTA::Instrumentation::LoggerRegistry::get_all_loggers( )
{
	return logger_registry;
}

void IHTA::Instrumentation::LoggerRegistry::add_sink( spdlog::sink_ptr t_sink )
{
	sink_registry.push_back( t_sink );
}

void IHTA::Instrumentation::LoggerRegistry::set_sinks_on_loggers( std::vector<spdlog::sink_ptr> t_sinks )
{
	for( auto&& logger: logger_registry )
	{
		for( auto&& sink: t_sinks )
		{
			auto& logger_sinks = logger->sinks( );
			if( std::find( logger_sinks.begin( ), logger_sinks.end( ), sink ) == logger_sinks.end( ) )
				logger->sinks( ).push_back( sink );
		}
	}
}
