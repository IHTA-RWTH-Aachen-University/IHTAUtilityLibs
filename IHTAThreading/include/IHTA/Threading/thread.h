/**
 * \file thread.h
 * \brief Main header file for the IHTA Threading library.
 * \author Lukas Vollmer lvo@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2021-2022 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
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

#ifndef INCLUDE_WATCHER_IHTA_THREAD
#define INCLUDE_WATCHER_IHTA_THREAD

#include <IHTA_threading_export.h>

#include <thread>
#include <mutex>
#include <condition_variable>

///
/// \brief Namespace containing all classes and methods belonging to the IHTA Threading library
/// 
namespace IHTA::Threading
{
	///
	/// \brief Wrapper class for std::thread providing an Interface similar to VistaThread
	///
	class IHTATHREADING_EXPORT CIHTAThread
	{
	public:
		/// 
		/// \brief Enum representing thread priority states
		/// 
		enum class EThreadPriority
		{
			IHTA_MIN_PRIORITY,
			IHTA_MID_PRIORITY,
			IHTA_MAX_PRIORITY
		};

		/// 
		/// \brief Constructor initializing the thread
		/// 
		/// Constructs the thread that will execute ThreadBody( ) on call to Run( ).
		/// 
		CIHTAThread( );

		///
		/// \brief Destructor for IHTAThread
		/// 
		virtual ~CIHTAThread( ) { };

		/// 
		/// \brief Starts execution of thread
		/// 
		/// \return true, if thread execution was started
		/// 
		virtual bool Run( );

		///
		/// \brief Gets thread execution state
		///
		/// \return true, if thread is running
		/// 
		bool IsRunning( ) const;

		///
		/// \brief Wait for thread execution to finish
		///
		/// \return true, when thread execution is finished
		/// 
		virtual bool Join( );

		///
		/// \brief Set thread execution priority
		/// \remark Must be called before Run( ) on Windows to take effect
		/// 
		void SetPriority( const EThreadPriority& oPrio );

		///
		/// \brief Get thread execution priority
		/// \return Thread priority
		/// 
		EThreadPriority GetPriority( );

		///
		/// \brief Thread execution function
		/// \remark must be overriden by derived class
		/// 
		virtual void ThreadBody( ) = 0;

		///
		/// \brief Suspend thread execution function to allow OS to re-schedule threads
		///
		void YieldThread( );
		
		///
		/// \brief Get ID of thread that executes ThreadBody( )
		/// \return thread ID
		///
		std::thread::id GetThreadIdentity( ) const;
		///
		/// \brief Get ID of the thread that holds IHTAThread object
		/// \return thread ID
		///
		static std::thread::id GetCallingThreadIdentity( );

	protected:

		virtual void InitializeThread( );

		std::atomic<bool> m_bIsRunning;
		bool m_bStarted;
		std::mutex m_mStart;
		std::condition_variable m_cvStart;
		std::thread m_tThread;
	};
} // namespace IHTA::Threading

#endif // INCLUDE_WATCHER_IHTA_THREAD
