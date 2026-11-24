/**
 * \file thread_event_trigger.h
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

#ifndef INCLUDE_WATCHER_IHTA_TRIGGER
#define INCLUDE_WATCHER_IHTA_TRIGGER

#include "IHTA/Threading/thread_event.h"

#include <IHTA_threading_export.h>
#include <memory>

namespace IHTA::Threading
{
	///
	/// \brief Interface for singleshot or repeated IHTAThreadEventTriggers
	///
	class IHTATHREADING_EXPORT IIHTAThreadEventTrigger
	{
	public:
		IIHTAThreadEventTrigger( std::shared_ptr<CIHTAThreadEvent> pThreadEvent, unsigned int iStartDelay = 0 )
		    : m_pThreadEvent( pThreadEvent )
		    , m_iStartDelay( iStartDelay )
		{
		}

		virtual void TriggerEvent( CIHTAThreadEvent::ENotificationBehavior eBehavior = CIHTAThreadEvent::ENotificationBehavior::AllThreads ) = 0;
		virtual void Reset( );

	protected:
		const std::chrono::milliseconds m_iStartDelay;
		std::shared_ptr<CIHTAThreadEvent> m_pThreadEvent;
	};

	///
	/// \brief Singleshot IHTAThreadEventTrigger
	///
	class IHTATHREADING_EXPORT CIHTAThreadEventTriggerSingleshot : public IIHTAThreadEventTrigger
	{
	public:
		CIHTAThreadEventTriggerSingleshot( std::shared_ptr<CIHTAThreadEvent> pThreadEvent, unsigned int iStartDelay = 0 )
		    : IIHTAThreadEventTrigger( pThreadEvent, iStartDelay )
		{
		}

	private:
		virtual void TriggerEvent( CIHTAThreadEvent::ENotificationBehavior eBehavior );

		bool m_bActive { true };
	};

	///
	/// \brief Repeated IHTAThreadEventTrigger w/o max repetitions
	///
	class IHTATHREADING_EXPORT CIHTAThreadEventTriggerRepeated : public IIHTAThreadEventTrigger
	{
	public:
		CIHTAThreadEventTriggerRepeated( std::shared_ptr<CIHTAThreadEvent> pThreadEvent, unsigned int iTimeout, unsigned int iStartDelay = 0 )
		    : IIHTAThreadEventTrigger( pThreadEvent, iStartDelay )
		    , m_iTimeout( iTimeout )
		    , m_tpLastExecution( std::chrono::steady_clock::now( ) )
		{
		}

	private:
		virtual void TriggerEvent( CIHTAThreadEvent::ENotificationBehavior eBehavior );

		const std::chrono::milliseconds m_iTimeout;
		std::chrono::time_point<std::chrono::steady_clock> m_tpLastExecution;
	};

} // namespace IHTA::Threading

#endif // INCLUDE_WATCHER_IHTA_TRIGGER
