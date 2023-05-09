/**
 * \file instrumentation.h
 * \brief Main header file for the IHTA Instrumentation library.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2023-2023 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef INCLUDE_WATCHER_IHTA_INSTRUMENTATION
#define INCLUDE_WATCHER_IHTA_INSTRUMENTATION

#include <IHTA_instrumentation_export.h>
#include <memory>
#include <spdlog/spdlog.h>
#include <string>
#include <vector>

///
/// \brief Namespace containing all classes and methods belonging to the IHTA Instrumentation library.
///
namespace IHTA::Instrumentation
{
	///
	/// \brief Registry to hold all loggers and sinks of the library.
	///
	/// spdlog cannot share loggers over library/executable boundaries.
	/// By using this registry the loggers of all modules are contained in one library and can be adapted all together.
	/// \see https://github.com/gabime/spdlog/wiki/How-to-use-spdlog-in-DLLs
	///
	class IHTAINSTRUMENTATION_EXPORT LoggerRegistry
	{
	public:
		///
		/// \brief Create default sinks in the registry.
		///
		/// \param t_log_file_name file name for the log file, if empty, no file logger will be created.
		///
		static void create_default_sinks( std::string t_log_file_name = "" );

		///
		/// \brief Create a new logger with the given name.
		///
		/// Sinks in #sink_registry will be added to the created logger.
		/// \param t_logger_name the name of the new logger.
		/// \param t_developer_mode specifies if the logger should be in developer mode i.e. trace.
		/// \return std::shared_ptr<spdlog::logger> created shared pointer logger instance.
		///
		static std::shared_ptr<spdlog::logger> create_logger( std::string t_logger_name, bool t_developer_mode );

		///
		/// \brief Get a logger via its name.
		///
		/// If the logger with the requested name does not exist, this method creates a new logger via #create_logger.
		/// \param t_logger_name the name of the logger to get.
		/// \param t_developer_mode specifies if the logger should be in developer mode i.e. trace.
		/// \return std::shared_ptr<spdlog::logger> requested shared pointer logger instance.
		///
		static std::shared_ptr<spdlog::logger> get_logger( std::string t_logger_name, bool t_developer_mode );

		///
		/// \brief Get the all loggers of the registry.
		///
		/// \return const std::vector<std::shared_ptr<spdlog::logger>>& vector of registered loggers
		///
		static const std::vector<std::shared_ptr<spdlog::logger>>& get_all_loggers( );

		///
		/// \brief Add a sink to the sink registry.
		///
		/// \param t_sink sink to add to the registry.
		///
		static void add_sink( spdlog::sink_ptr t_sink );

		///
		/// \brief Set the given sinks on all loggers.
		///
		/// \param t_sinks sinks to add to all loggers.
		///
		static void set_sinks_on_loggers( std::vector<spdlog::sink_ptr> t_sinks );

	private:
		static std::vector<std::shared_ptr<spdlog::logger>> logger_registry; //< Registry of all loggers created with this class.

		///
		/// \brief Registry of all sinks known by the registry.
		///
		/// All sinks known by the registry will be added to loggers created with #create_logger.
		///
		static std::vector<spdlog::sink_ptr> sink_registry;
	};
} // namespace IHTA::Instrumentation

#endif