#include <IHTA/Tracking/tracking.h>
#include <memory>
#include <pybind11/functional.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

struct Tracker
{
	Tracker( IHTA::Tracking::CTrackingFactory::Types type, const std::string& serverAddress, int port = -1 )
	{
		tracker_ = IHTA::Tracking::CTrackingFactory::CreateTrackingClass( IHTA::Tracking::CTrackingFactory::Types::ART );

		if( !tracker_->Initialize( "127.0.0.1", serverAddress, port ) )
		{
			throw std::runtime_error( "Could not connect to tracker." );
		}
	}

	bool registerCallback( const std::function<void( const std::vector<IHTA::Tracking::ITrackingInterface::STrackingDataPoint>& oDataPoints )>& callback )
	{
		return tracker_->RegisterCallback( callback );
	}

	std::unique_ptr<IHTA::Tracking::ITrackingInterface> tracker_;
};

PYBIND11_MODULE( PROJECT_NAME, m )
{
	py::class_<Tracker> tracker( m, "Tracker" );

	tracker.def( py::init<IHTA::Tracking::CTrackingFactory::Types, const std::string&>( ) )
	    .def( py::init<IHTA::Tracking::CTrackingFactory::Types, const std::string&, int>( ) )
	    .def( "registerCallback", &Tracker::registerCallback );

	py::enum_<IHTA::Tracking::CTrackingFactory::Types>( tracker, "Type" )
	    .value( "OptiTrack", IHTA::Tracking::CTrackingFactory::Types::Optitrack )
	    .value( "ART", IHTA::Tracking::CTrackingFactory::Types::ART );

	py::class_<IHTA::Tracking::ITrackingInterface::STrackingDataPoint>( m, "TrackingDataPoint" )
	    .def( py::init<>( ) )
	    .def_readwrite( "valid", &IHTA::Tracking::ITrackingInterface::STrackingDataPoint::bValid )
	    .def_readwrite( "location", &IHTA::Tracking::ITrackingInterface::STrackingDataPoint::oLocation )
	    .def_readwrite( "quaternion", &IHTA::Tracking::ITrackingInterface::STrackingDataPoint::oQuaternion );
}