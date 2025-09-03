#include "directivity_SOFA.hpp"

#include <numbers>

std::optional<IHTA::Directivity::ImpulseResponse> IHTA::Directivity::DirectivityInterfaceSOFA::get_impulse_response( const Direction& direction )
{
	// See get TF below
	return std::nullopt;
}

std::optional<IHTA::Directivity::TransferFunction> IHTA::Directivity::DirectivityInterfaceSOFA::get_transfer_function( const Direction& direction )
{
	// check if tf is present
	// Check validity of direction
	const auto pi = std::numbers::pi_v<float>;
	bool azimuth_valid   = 0 <= direction.azimuth && direction.azimuth < 360;
	bool elevation_valid = -90 <= direction.elevation && direction.elevation <= 90;

	if( !( azimuth_valid && elevation_valid ) )
	{
		throw std::runtime_error( "Direction was invalid." );
	}

	//--- Find indices for receiver (R: receiver) of specified direction (@Q: What about Emitter (M: measurement?)
	

	// Create and return IHTA::Directivity::TransferFunction using m_Data at found indices and m_FrequencyBins

    // temp impl
	return std::nullopt;
}