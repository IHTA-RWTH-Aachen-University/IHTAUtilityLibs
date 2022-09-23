/**
 * \file ticker.h
 * \brief IHTATicker header file for the IHTA Threading library.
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

#ifndef INCLUDE_WATCHER_IHTA_TICKER
#define INCLUDE_WATCHER_IHTA_TICKER

#include <IHTA_threading_export.h>
#include "IHTA/Threading/thread_loop.h"
#include "IHTA/Threading/thread_event_trigger.h"

#include <chrono>
#include <memory>
#include <mutex>
#include <vector>
 
namespace IHTA::Threading
{
	///
	/// \brief Clocked signaling of registered IHTAThreadEvents
	///
	class IHTATHREADING_EXPORT CIHTATicker : public CIHTAThreadLoop
	{
	public:
		///
		/// \brief Constructor for IHTATicker
		/// \param iGranularity ticker granularity in ms
		/// 
		CIHTATicker( unsigned int iGranularity, unsigned int iStartDelay = 0 );

		bool RegisterTrigger( std::shared_ptr<IIHTAThreadEventTrigger> pTrigger );
		bool UnregisterTrigger( std::shared_ptr<IIHTAThreadEventTrigger> pTrigger );

	protected:
		virtual void PreLoop( ) override;
		virtual void ThreadBody( ) override;

	private:
		const std::chrono::milliseconds m_iStartDelay;
		const std::chrono::milliseconds m_iGranularity;
		std::mutex m_mTriggers;
		std::vector<std::shared_ptr<IIHTAThreadEventTrigger>> m_vpTriggers;
	};
} // namespace IHTA::Threading

#endif // INCLUDE_WATCHER_IHTA_THREAD
