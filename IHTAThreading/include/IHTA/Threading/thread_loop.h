/**
 * \file thread_loop.h
 * \brief IHTAThreadLoop header file for the IHTA Thread Implementation.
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

#ifndef INCLUDE_WATCHER_IHTA_THREAD_LOOP
#define INCLUDE_WATCHER_IHTA_THREAD_LOOP

#include <IHTA_threading_export.h>
#include "IHTA/Threading/thread_interface.h"

namespace IHTA::Threading
{
	/// 
	/// \brief Base class providing the framework to repeatedly execute code on the same thread
	/// \note Derive from this class and override ThreadBody[, PreLoop, PostLoop]
	/// 
	class IHTATHREADING_EXPORT CIHTAThreadLoop : public IIHTAThread
	{
	public:
		///
		/// \brief Constructor initializing the thread loop
		/// 
		CIHTAThreadLoop( );

		///
		/// \brief Fail-save destructor stopping loop execution when object is destroyed
		/// 
		virtual ~CIHTAThreadLoop( );

		virtual bool StartLoop( );
		virtual void StopLoop( );

		bool Join( ) override;

	protected:
		virtual void PreLoop( ) { }
		virtual void PostLoop( ) { }

		std::atomic<bool> m_bDoLoop;
	};
} // namespace IHTA::Threading

#endif // !INCLUDE_WATCHER_IHTA_THREAD_LOOP
