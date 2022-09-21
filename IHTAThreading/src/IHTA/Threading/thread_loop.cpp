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

#include "IHTA/Threading/thread_loop.h"

IHTA::Threading::CIHTAThreadLoop::CIHTAThreadLoop( ) : CIHTAThread( ), m_bIsLooping( false ) {
}

IHTA::Threading::CIHTAThreadLoop::~CIHTAThreadLoop() {
	// fail save - if ThreadLoop is destroyed, stop the thread loop
	Join( );
}

void IHTA::Threading::CIHTAThreadLoop::InitializeThread() {
	m_tThread = std::thread(
	    [=]( )
	    {
		    std::unique_lock<std::mutex> lock( m_mStart );
		    m_cvStart.wait( lock, [=] { return m_bStarted; } );

		    m_bIsRunning = true;

		    while( m_bIsLooping )
		    {
			    ThreadBody( );
		    }
	    } );
}


void IHTA::Threading::CIHTAThreadLoop::StartLoop( )
{
	m_bIsLooping = true;
	Run( );
}

void IHTA::Threading::CIHTAThreadLoop::StopLoop() {
	m_bIsLooping = false;
}

bool IHTA::Threading::CIHTAThreadLoop::Join() {
	if( m_bIsLooping || m_bIsRunning )
	{
		StopLoop( );
		return true;
	}
	return false;
}