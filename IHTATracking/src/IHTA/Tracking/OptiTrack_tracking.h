#ifndef INCLUDE_WATCHER_IHTA_OPTITRACK_TRACKING
#define INCLUDE_WATCHER_IHTA_OPTITRACK_TRACKING

#include <IHTA/Tracking/tracking.h>
#include <atomic>
#include <sstream>
#include <thread>

// NatNet includes
#include <NatNetClient.h>
#include <NatNetTypes.h>

namespace IHTA::Tracking
{
	class COptiTrackTracking : public ITrackingInterface
	{
	public:
		virtual ~COptiTrackTracking( )
		{
			if( m_bConnected )
			{
				pNatNetClient->Uninitialize( );
				m_bConnected = false;
			}
		}

		bool Initialize( const std::string& sLocalAddress, const std::string& sServerAddress, int port ) override
		{
			pNatNetClient = std::make_unique<NatNetClient>( ConnectionType_Multicast );
			pNatNetClient->SetDataCallback(
			    []( sFrameOfMocapData* sFrame, void* pUserData )
			    {
				    const auto pClassPointer = static_cast<COptiTrackTracking*>( pUserData );

				    if( !pClassPointer )
					    return;

				    std::vector<STrackingDataPoint> dataPoints;
				    dataPoints.reserve( sFrame->nRigidBodies );

				    for( int i = 0; i < sFrame->nRigidBodies; i++ )
				    {
					    const auto& body = sFrame->RigidBodies[i];
					    dataPoints.emplace_back( );

					    dataPoints.back( ).bValid = true;

					    dataPoints.back( ).oLocation =
					        std::array<double, 3> { static_cast<double>( body.x ), static_cast<double>( body.y ), static_cast<double>( body.z ) };
					    dataPoints.back( ).oQuaternion = std::array<double, 4> { static_cast<double>( body.qx ), static_cast<double>( body.qy ),
						                                                         static_cast<double>( body.qz ), static_cast<double>( body.qw ) };
				    }

				    if( pClassPointer->oCallback )
				    {
					    pClassPointer->oCallback( dataPoints );
				    }
			    },
			    this );

			const int iError = pNatNetClient->Initialize( const_cast<char*>( sLocalAddress.c_str( ) ), const_cast<char*>( sServerAddress.c_str( ) ) );
			m_bConnected     = ( iError == ErrorCode_OK );

			return m_bConnected;
		}

		bool RegisterCallback( std::function<void( const std::vector<STrackingDataPoint>& oDataPoints )> callback ) override
		{
			oCallback = callback;
			return false;
		}

		std::unique_ptr<NatNetClient> pNatNetClient;

		std::function<void( const std::vector<STrackingDataPoint>& )> oCallback;

		bool bIsInitialized = false;

		bool m_bConnected = false;
	};
} // namespace IHTA::Tracking
#endif