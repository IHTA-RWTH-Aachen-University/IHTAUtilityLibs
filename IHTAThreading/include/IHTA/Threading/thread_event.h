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
#include <condition_variable>
#include <mutex>

namespace IHTA::Threading
{
	///
	/// \brief Event class to control event based thread execution
	/// \note Event must be manually reseted after call to WaitForEvent(). Having multiple
	/// threads waiting for the same event will cause race conditions.
	/// \remark To let multiple threads wait for the same event, we need a registry of listeners,
	/// e.g. their thread IDs, that can handle selective event deactivation
	///
	class IHTATHREADING_EXPORT CIHTAThreadEvent
	{
	public:
		///
		/// \brief Enum class to signify wether all threads or only the next scheduled thread schould be notified
		///
		enum class ENotificationBehavior
		{
			NextScheduledThread,
			AllThreads
		};

		///
		/// \brief Constructor for CIHTAThreadEvent
		///
		CIHTAThreadEvent( ) : m_bTrigger( false ) { };

		///
		/// \brief Trigger event and notify thread(s)
		/// \param eBehavior specifiy notification behavior
		///
		void SignalEvent( ENotificationBehavior eBehavior = ENotificationBehavior::AllThreads );

		///
		/// \brief Make current thread wait for SignalEvent( ) to be called
		/// \remark Currently only implements blocking wait behavior
		///
		void WaitForEvent( );

		///
		/// \brief Resets trigger from signaled state to non-signaled state
		/// \note Currently, the signaled state is ?not? reset automatically
		///
		void ResetThisEvent( );

	private:
		std::mutex m_mTriggerLock;           // mutex protecting access to m_bTrigger
		bool m_bTrigger;                     // trigger state memory, acts as a safeguard against spurious wake-ups
		std::condition_variable m_cvTrigger; // thread notification handling
	};
} // namespace IHTA::Threading

#endif // INCLUDE_WATCHER_IHTA_THREAD_EVENT
