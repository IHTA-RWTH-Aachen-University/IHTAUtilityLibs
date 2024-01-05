/**
 * \file thread_interface.cpp
 * \brief IIHTAThread source file for the IHTA Threading library.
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

#include "IHTA/Threading/thread_interface.h"

#include "IHTA/Threading/thread_model.h"
#if defined( IHTA_THREADING_WIN32 )
#	if !defined( _WINDOWS_ )
#		include <Windows.h>
#	endif
#elif defined( IHTA_THREADING_POSIX )
#	include <pthread.h>
#endif

/* Declare helpers */

int EThreadPriorityToSystemPriority( const IHTA::Threading::IIHTAThread::EThreadPriority& oPrio );
IHTA::Threading::IIHTAThread::EThreadPriority SystemPriorityToEThreadPriority( const int sysPrio );

/* Priority handling */

void IHTA::Threading::IIHTAThread::SetPriority( const EThreadPriority& oPrio )
{
	int prio = EThreadPriorityToSystemPriority( oPrio );
#if defined( IHTA_THREADING_WIN32 )
	SetThreadPriority( reinterpret_cast<HANDLE>( m_tThread.native_handle( ) ), prio );
#elif defined( IHTA_THREADING_POSIX )
	sched_param sch;
	int policy;
	pthread_getschedparam( m_pThread.native_handle( ), &policy, &sch );
	sch.sched_priority = prio;
	pthread_setschedparam( m_pThread.native_handle( ), SCHED_FIFO, &sch )
#endif
}

IHTA::Threading::IIHTAThread::EThreadPriority IHTA::Threading::IIHTAThread::GetPriority( )
{
	int sysPrio;
#if defined( IHTA_THREADING_WIN32 )
	sysPrio = GetThreadPriority( reinterpret_cast<HANDLE>( m_tThread.native_handle( ) ) );
#elif defined( IHTA_THREADING_POSIX )
	sched_param sch;
	int policy;
	pthread_getschedparam( m_pThread.native_handle( ), &policy, &sch );
	sysPrio = sch.sched_priority;
#endif

	return SystemPriorityToEThreadPriority( sysPrio );
}

/* Thread state & execution requests */

std::thread::id IHTA::Threading::IIHTAThread::GetThreadIdentity( ) const
{
	return m_tThread.get_id( );
}

std::thread::id IHTA::Threading::IIHTAThread::GetCallingThreadIdentity( )
{
	return std::this_thread::get_id( );
}

bool IHTA::Threading::IIHTAThread::IsRunning( ) const
{
	return m_bStarted && m_tThread.joinable( );
}

void IHTA::Threading::IIHTAThread::YieldThread( )
{
	// Only yield the thread if it's the contained thread, not the calling one.
	if( m_tThread.get_id( ) == std::this_thread::get_id( ) )
	{
		std::this_thread::yield( );
	}
}

/* Helper implementations*/

///
/// \brief EThreadPriority to System Priority conversion
/// \remark implementation dependent
///
int EThreadPriorityToSystemPriority( const IHTA::Threading::IIHTAThread::EThreadPriority& oPrio )
{
	int low, high;
#if defined( IHTA_THREADING_WIN32 )
	low  = THREAD_PRIORITY_LOWEST;
	high = THREAD_PRIORITY_HIGHEST;
#elif defined( IHTA_THREADING_POSIX )
	low     = sched_get_priority_min( SCHED_RR );
	high    = sched_get_priority_max( SCHED_RR );
#endif

	switch( oPrio )
	{
		case IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MAX_PRIORITY:
			return high;
		case IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MID_PRIORITY:
			return ( high - low ) / 2 + low;
		case IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MIN_PRIORITY:
			return low;
	}
}

///
/// \brief System priority to EThreadPriority conversion
/// \remark implementation dependent
///
IHTA::Threading::IIHTAThread::EThreadPriority SystemPriorityToEThreadPriority( const int sysPrio )
{
	int low, high;
#if defined( IHTA_THREADING_WIN32 )
	low  = THREAD_PRIORITY_LOWEST;
	high = THREAD_PRIORITY_HIGHEST;
#elif defined( IHTA_THREADING_POSIX )
	low     = sched_get_priority_min( SCHED_RR );
	high    = sched_get_priority_max( SCHED_RR );
#endif

	if( sysPrio == high )
		return IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MAX_PRIORITY;
	else if( sysPrio == low )
		return IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MIN_PRIORITY;
	else
		return IHTA::Threading::IIHTAThread::EThreadPriority::IHTA_MID_PRIORITY;
}
