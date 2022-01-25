#ifndef INCLUDE_WATCHER_IHTA_TRACKING
#define INCLUDE_WATCHER_IHTA_TRACKING

#include <IHTA_tracking_export.h>
#include <array>
#include <functional>

namespace IHTA::Tracking
{
	class IHTATRACKING_EXPORT ITrackingInterface
	{
	public:
		struct STrackingDataPoint
		{
			bool bValid = false;
			std::array<double, 3> oLocation { 0., 0., 0. };       // Location in cartesian coordinates; unit: 1m
			std::array<double, 4> oQuaternion { 0., 0., 0., 0. }; // Quaternion as {x, y, z, w}
		};

		virtual ~ITrackingInterface( );

		virtual bool Initialize( const std::string& sLocalAddress, const std::string& sServerAddress, int port = -1 ) = 0;

		virtual bool RegisterCallback( std::function<void( const std::vector<STrackingDataPoint>& oDataPoints )> callback ) = 0;
	};

	class IHTATRACKING_EXPORT CTrackingFactory
	{
	public:
		enum class Types
		{
			Optitrack,
			ART
		};

		static std::unique_ptr<ITrackingInterface> CreateTrackingClass( Types type );
	};
} // namespace IHTA::Tracking
#endif