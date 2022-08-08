#include <IHTA/Tracking/tracking.h>
#include <memory>
#include <pybind11/pybind11.h>

namespace py = pybind11;

struct Tracker
{
	Tracker( IHTA::Tracking::CTrackingFactory::Types type, const std::string& localAddress, const std::string& serverAddress, int port = -1 )
	{
		tracker_ = IHTA::Tracking::CTrackingFactory::CreateTrackingClass( IHTA::Tracking::CTrackingFactory::Types::ART );

		tracker_->Initialize( localAddress, serverAddress, port );
	}

	std::unique_ptr<IHTA::Tracking::ITrackingInterface> tracker_;
};

PYBIND11_MODULE( PROJECT_NAME, m )
{
	py::class_<Tracker> tracker( m, "Tracker" );

	tracker.def( py::init<IHTA::Tracking::CTrackingFactory::Types, const std::string&, const std::string&, int>( ) );

	py::enum_<IHTA::Tracking::CTrackingFactory::Types>( tracker, "Type" )
	    .value( "OptiTrack", IHTA::Tracking::CTrackingFactory::Types::Optitrack )
	    .value( "ART", IHTA::Tracking::CTrackingFactory::Types::ART );
}