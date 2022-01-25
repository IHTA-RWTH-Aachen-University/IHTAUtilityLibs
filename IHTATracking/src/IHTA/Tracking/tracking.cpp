#include "IHTA/Tracking/tracking.h"

#include "ART_tracking.h"
#include "OptiTrack_tracking.h"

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
			return std::make_unique<COptiTrackTracking>( );
		default:
			throw std::runtime_error( "It seems, a new tracking type was added without adding a method to the factory." );
	}
}
