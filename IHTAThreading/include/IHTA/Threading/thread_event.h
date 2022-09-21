/**
 * \file thread_event.h
 * \brief IHTAThreadEvent header file for the IHTA Threading library.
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

#ifndef INCLUDE_WATCHER_IHTA_THREAD_EVENT
#define INCLUDE_WATCHER_IHTA_THREAD_EVENT

#include <IHTA_threading_export.h>
#include <mutex>
#include <condition_variable>

namespace IHTA::Threading
{
	class IHTATHREADING_EXPORT CIHTAThreadEvent
	{
	public:
		void SignalEvent( );
		void WaitForEvent( );
		void ResetThisEvent( );
	private:
		std::mutex m_mTriggerLock;
		bool m_bTrigger;
		std::condition_variable m_cvTrigger;
	};
}

#endif // INCLUDE_WATCHER_IHTA_THREAD_EVENT
