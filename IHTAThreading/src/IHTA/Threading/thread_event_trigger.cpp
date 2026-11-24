/**
 * \file thread_event_trigger.cpp
 * \brief IHTATicker src file for the IHTA Threading library.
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

#include "IHTA/Threading/thread_event_trigger.h"

#include <chrono>
#include <iostream>

void IHTA::Threading::IIHTAThreadEventTrigger::Reset( )
{
	m_pThreadEvent->ResetThisEvent( );
}

void IHTA::Threading::CIHTAThreadEventTriggerSingleshot::TriggerEvent( CIHTAThreadEvent::ENotificationBehavior eBehavior )
{
	if( !m_bActive )
	{
		return;
	}

	m_pThreadEvent->SignalEvent( eBehavior );
	m_bActive = false;
}

void IHTA::Threading::CIHTAThreadEventTriggerRepeated::TriggerEvent( CIHTAThreadEvent::ENotificationBehavior eBehavior )
{
	auto tpNow               = std::chrono::steady_clock::now( );
	auto dSinceLastExecution = std::chrono::duration_cast<std::chrono::milliseconds>( tpNow - m_tpLastExecution );
	if( dSinceLastExecution > m_iTimeout )
	{
		m_pThreadEvent->SignalEvent( eBehavior );
		m_tpLastExecution = tpNow;
	}
}