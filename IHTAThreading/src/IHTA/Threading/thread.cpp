/**
 * \file thread.cpp
 * \brief IHTAThread source file for the IHTA Threading library.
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

IHTA::Threading::CIHTAThread::CIHTAThread( )
	: IIHTAThread( )
{
	m_tThread = std::thread( [=] ( )
	{
		// defer locking until m_bStarted is true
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
	if( m_bStarted || m_bIsRunning )
		return false;

	// scoped-lock m_bStarted, so m_tThread has to wait for unlocking after m_bStarted is changed
	{
		std::lock_guard<std::mutex> guard( m_mStart );
		m_bStarted = true;
	}
	// notify m_tThread that m_bStarted has changed
	m_cvStart.notify_all( );

	return true;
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
