/**
 * \file thread_event.cpp
 * \brief IHTAThreadEvent src file for the IHTA Threading library.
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

#include "IHTA/Threading/thread_event.h"

void IHTA::Threading::CIHTAThreadEvent::SignalEvent( ENotificationBehavior eBehavior) {
	{ // lock trigger, set signal
		std::lock_guard<std::mutex> guard( m_mTriggerLock );
		m_bTrigger = true;
	}

	switch( eBehavior )
	{
		case ENotificationBehavior::AllThreads:
			m_cvTrigger.notify_all( );
			return;
		case ENotificationBehavior::NextScheduledThread:
			m_cvTrigger.notify_one( );
			return;
	}
}

void IHTA::Threading::CIHTAThreadEvent::WaitForEvent( ) {
	std::unique_lock<std::mutex> lock( m_mTriggerLock );
	m_cvTrigger.wait( lock, [=]( ) { return m_bTrigger; } );
}

void IHTA::Threading::CIHTAThreadEvent::ResetThisEvent() {
	// lock trigger
	{
		std::lock_guard<std::mutex> guard( m_mTriggerLock );
		m_bTrigger = false;
	}
}
