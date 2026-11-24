/**
 * Copyright 2021-2025 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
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

#include "IHTA/Tracking/tracking.h"

#include "ART_tracking.h"
#ifdef _WIN32
#	include "OptiTrack_tracking.h"
#endif

#include <memory>
#include <stdexcept>

IHTA::Tracking::ITrackingInterface::~ITrackingInterface( ) {}


std::unique_ptr<IHTA::Tracking::ITrackingInterface> IHTA::Tracking::CTrackingFactory::CreateTrackingClass( Types type )
{
	switch( type )
	{
		case Types::ART:
			return std::make_unique<CARTTracking>( );
		case Types::Optitrack:
#ifdef _WIN32
			return std::make_unique<COptiTrackTracking>( );
#else
			throw std::runtime_error( "The OptiTrack backend is only available on Windows in this build." );
#endif
		default:
			throw std::runtime_error( "It seems, a new tracking type was added without adding a method to the factory." );
	}
}
