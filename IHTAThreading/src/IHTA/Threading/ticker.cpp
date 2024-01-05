/**
 * \file ticker.cpp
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

#include "IHTA/Threading/ticker.h"

IHTA::Threading::CIHTATicker::CIHTATicker( unsigned int iGranularity, unsigned int iStartDelay )
    : CIHTAThreadLoop( )
    , m_iStartDelay( iStartDelay )
    , m_iGranularity( iGranularity )
{
	StartLoop( );
}

void IHTA::Threading::CIHTATicker::PreLoop( )
{
	std::this_thread::sleep_for( m_iStartDelay );
}

void IHTA::Threading::CIHTATicker::ThreadBody( )
{
	if( std::chrono::high_resolution_clock::now( ) < m_oLastExecution + std::chrono::milliseconds( m_iGranularity ) )
	{
		YieldThread( );
		return;
	}

	if( m_vpTriggers.empty( ) )
		return;

	{ // lock trigger vector from being changed during trigger activation loop
		std::lock_guard<std::mutex> guard( m_mTriggers );
		auto currentTrigger = m_vpTriggers.begin( );
		for( int i = 0; i < m_vpTriggers.size( ); ++i, ++currentTrigger )
		{
			( *currentTrigger )->TriggerEvent( );
		}
	} // trigger vector unlocked
}

bool IHTA::Threading::CIHTATicker::RegisterTrigger( std::shared_ptr<IIHTAThreadEventTrigger> pTrigger )
{
	// lock trigger vector for applying changes
	std::lock_guard<std::mutex> guard( m_mTriggers );
	m_vpTriggers.push_back( pTrigger );
	return true;
}

bool IHTA::Threading::CIHTATicker::UnregisterTrigger( std::shared_ptr<IIHTAThreadEventTrigger> pTrigger )
{
	std::lock_guard<std::mutex> guard( m_mTriggers );
	auto it = std::find( m_vpTriggers.begin( ), m_vpTriggers.end( ), pTrigger );
	if( it == m_vpTriggers.end( ) )
	{
		return false;
	}
	m_vpTriggers.erase( it );
	return true;
}