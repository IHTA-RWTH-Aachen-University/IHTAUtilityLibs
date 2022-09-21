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
#include "IHTA/Threading/thread_interface.h"
 
namespace IHTA::Threading
{
	///
	/// \brief Wrapper class using interface IIHTAThread
	///
	class IHTATHREADING_EXPORT CIHTAThread : public IIHTAThread
	{
	public:
		/// 
		/// \brief Constructor initializing the thread
		/// 
		/// Constructs the thread that will execute ThreadBody( ) on call to Run( ).
		/// 
		CIHTAThread( );

		virtual bool Join( ) override;

		/// 
		/// \brief Starts execution of thread
		/// 
		/// \return true, if thread execution was started
		/// 
		virtual bool Run( );
	};
} // namespace IHTA::Threading

#endif // INCLUDE_WATCHER_IHTA_THREAD
