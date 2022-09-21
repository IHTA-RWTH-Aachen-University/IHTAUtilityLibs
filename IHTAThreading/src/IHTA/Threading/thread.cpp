/**
 * \file thread.cpp
 * \brief Main source file for the IHTA Threading library.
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

#include "IHTA/Threading/thread.h"
#include "IHTA/Threading/thread_model.h"

#if defined( IHTA_THREADING_WIN32 )
#	if !defined( _WINDOWS_ )
#		include <Windows.h>
#	endif
#elif defined( IHTA_THREADING_POSIX )
#include <pthread.h>
#endif

IHTA::Threading::CIHTAThread::CIHTAThread( )
	: m_bStarted( false )
	, m_bIsRunning( false )
{
}

void IHTA::Threading::CIHTAThread::InitializeThread() {
	m_tThread = std::thread(
	    [=]( )
	    {
		    std::unique_lock<std::mutex> lock( m_mStart );
		    m_cvStart.wait( lock, [=] { return m_bStarted; } );

		    m_bIsRunning = true;

		    ThreadBody( );

		    m_bIsRunning = false;
	    } );
}

bool IHTA::Threading::CIHTAThread::Run()
{
	// Thread is running, don't start again
	if( m_bStarted )
		return false;

	InitializeThread( );

	{
		std::lock_guard<std::mutex> guard( m_mStart );
		m_bStarted = true;
	}
	m_cvStart.notify_all( );

	return true;
}

bool IHTA::Threading::CIHTAThread::IsRunning( ) const
{
	return m_bIsRunning;
}

bool IHTA::Threading::CIHTAThread::Join()
{
	if( m_bIsRunning )
	{
		m_tThread.join( );
		return true;
	}

	return false;
}

void IHTA::Threading::CIHTAThread::YieldThread() {
	// todo: no idea if this is the correct behavior
	std::this_thread::yield( );
}

std::thread::id IHTA::Threading::CIHTAThread::GetThreadIdentity() const {
	return m_tThread.get_id( );
}

std::thread::id IHTA::Threading::CIHTAThread::GetCallingThreadIdentity() {
	return std::this_thread::get_id( );
}

int EThreadPriorityToSystemPriority( const IHTA::Threading::CIHTAThread::EThreadPriority& oPrio ) {
	int low, high;
#if defined( IHTA_THREADING_WIN32 )
	low = THREAD_PRIORITY_LOWEST;
	high = THREAD_PRIORITY_HIGHEST;
#elif defined( IHTA_THREADING_POSIX )
	low  = sched_get_priority_min( SCHED_RR );
	high = sched_get_priority_max( SCHED_RR );
#endif

	switch( oPrio )
	{
		case IHTA::Threading::CIHTAThread::EThreadPriority::IHTA_MAX_PRIORITY:
			return high;
		case IHTA::Threading::CIHTAThread::EThreadPriority::IHTA_MID_PRIORITY:
			return ( high - low ) / 2 + low;
		case IHTA::Threading::CIHTAThread::EThreadPriority::IHTA_MIN_PRIORITY:
			return low;
	}
}

IHTA::Threading::CIHTAThread::EThreadPriority SystemPriorityToEThreadPriority(const int sysPrio) {
	int low, high;
#if defined( IHTA_THREADING_WIN32 )
	low  = THREAD_PRIORITY_LOWEST;
	high = THREAD_PRIORITY_HIGHEST;
#elif defined( IHTA_THREADING_POSIX )
	low  = sched_get_priority_min( SCHED_RR );
	high = sched_get_priority_max( SCHED_RR );
#endif

	if( sysPrio == high )
		return IHTA::Threading::CIHTAThread::EThreadPriority::IHTA_MAX_PRIORITY;
	else if( sysPrio == low)
		return IHTA::Threading::CIHTAThread::EThreadPriority::IHTA_MIN_PRIORITY;
	else
		return IHTA::Threading::CIHTAThread::EThreadPriority::IHTA_MID_PRIORITY;
}

void IHTA::Threading::CIHTAThread::SetPriority( const EThreadPriority& oPrio )
{
	int prio = EThreadPriorityToSystemPriority( oPrio );
#if defined( IHTA_THREADING_WIN32 )
	SetThreadPriority( reinterpret_cast<HANDLE>( m_tThread.native_handle( ) ), prio );
#elif defined( IHTA_THREADING_POSIX )
	sched_param sch;
	int policy;
	pthread_getschedparam( m_pThread.native_handle( ), &policy, &sch );
	sch.sched_priority = prio;
	return pthread_setschedparam( m_pThread.native_handle( ), SCHED_FIFO, &sch )
#endif
}

IHTA::Threading::CIHTAThread::EThreadPriority IHTA::Threading::CIHTAThread::GetPriority()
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
