/**
 * \file thread_loop.cpp
 * \brief IHTAThreadLoop source file for the IHTA Threading library.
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

#include "IHTA/Threading/thread_loop.h"

IHTA::Threading::CIHTAThreadLoop::CIHTAThreadLoop( ) : IIHTAThread( ), m_bDoLoop( false )
{
	m_tThread = std::thread(
	    [=]( )
	    {
		    std::unique_lock<std::mutex> lock( m_mStart );
		    m_cvStart.wait( lock, [=] { return m_bStarted; } );

		    if( !m_bDoLoop )
			    return;

		    PreLoop( );

		    while( m_bDoLoop )
		    {
			    ThreadBody( );
		    }

		    PostLoop( );
	    } );
}

IHTA::Threading::CIHTAThreadLoop::~CIHTAThreadLoop( )
{
	// fail save - if ThreadLoop is destroyed, stop the thread loop
	if( m_tThread.joinable( ) )
	{
		Join( );
	}
}

bool IHTA::Threading::CIHTAThreadLoop::StartLoop( )
{
	if( IsRunning( ) )
		return false;

	// scoped-lock m_bStarted, so m_tThread has to wait for unlocking after m_bStarted is changed
	{
		std::lock_guard<std::mutex> guard( m_mStart );
		m_bDoLoop  = true;
		m_bStarted = true;
	}
	// notify m_tThread that m_bStarted has changed
	m_cvStart.notify_all( );

	return true;
}

void IHTA::Threading::CIHTAThreadLoop::StopLoop( )
{
	if( IsRunning( ) )
		m_bDoLoop = false;
	else
	{ // allow thread to stop waiting, even if StartLoop was not called
		std::lock_guard<std::mutex> guard( m_mStart );
		m_bDoLoop  = false;
		m_bStarted = true;
	}
}

bool IHTA::Threading::CIHTAThreadLoop::Join( )
{
	StopLoop( );
	m_tThread.join( );
	return true;
}
