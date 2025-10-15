#include "directivity_SOFA.hpp"

#include <iostream>
#include <limits>
#include <numbers>

std::unique_ptr<IHTA::Directivity::ImpulseResponse> IHTA::Directivity::DirectivityInterfaceSOFA::get_impulse_response( const Direction& direction, Ear ear )
{
	if( m_Domain != TIME )
	{
		return nullptr;
	}

	// Check validity of direction
	const auto pi        = std::numbers::pi_v<float>;
	bool azimuth_valid   = 0 <= direction.azimuth && direction.azimuth < 2 * pi;
	bool elevation_valid = -pi / 2 <= direction.elevation && direction.elevation <= pi / 2;
	if( !( azimuth_valid && elevation_valid ) )
	{
		throw std::runtime_error( "Direction was invalid." );
	}

	std::vector<Direction> candidate_directions;
	if( m_Orientation == OUTWARD )
	{
		candidate_directions = m_ReceiverDirection;
	}
	else if( m_Orientation == INWARD )
	{
		candidate_directions = m_EmitterDirection;
	}
	else
	{
		// Should never be reached
		throw std::runtime_error( "Directivity orientation is invalid" );
	}

	// Minimize angular distance / Maximize dot product
	size_t direction_idx = minimize_angular_distance( direction, candidate_directions );

	// Create and return IHTA::Directivity::ImpulseResponse using m_Data at found indices
	ImpulseResponse ir;
	ir.direction = candidate_directions[direction_idx];
	ir.size      = m_N;
	ir.time      = std::valarray<double>( m_N );
	ir.value     = std::valarray<double>( m_N );

	size_t index_start;
	if( m_ChannelComposition == MONAURAL && m_Orientation == OUTWARD )
	{
		index_start = get_flat_index( 0, direction_idx, 0 );
	}
	else if( m_ChannelComposition == BINAURAL && m_Orientation == INWARD )
	{
		index_start = get_flat_index( direction_idx, (int)ear, 0 );
	}
	else
	{
		// Should not be reachd as long as input files conform to their convention
		throw std::runtime_error( "The combination of channel configuration and orientation is not supported." );
	}

	for( size_t i = 0; i < m_N; i++ )
	{
		ir.time     = i / m_SamplingRate; // @Q: 'i / m_SamplingRate' OR '( i + 1 ) / m_SamplingRate'?
		ir.value[i] = m_DataIR[index_start + i];
	}

	return std::make_unique<ImpulseResponse>( ir );
}

std::unique_ptr<IHTA::Directivity::TransferFunction> IHTA::Directivity::DirectivityInterfaceSOFA::get_transfer_function( const Direction& direction, Ear ear )
{
	if( m_Domain != FREQUENCY )
	{
		return nullptr;
	}

	// Check validity of direction
	const auto pi        = std::numbers::pi_v<float>;
	bool azimuth_valid   = 0 <= direction.azimuth && direction.azimuth < 2 * pi;
	bool elevation_valid = -pi / 2 <= direction.elevation && direction.elevation <= pi / 2;
	if( !( azimuth_valid && elevation_valid ) )
	{
		throw std::runtime_error( "Direction was invalid." );
	}


	auto target = convert_spherical_to_cartesian( direction.azimuth, direction.elevation );
	std::vector<Direction> candidate_directions;
	if( m_Orientation == OUTWARD )
	{
		candidate_directions = m_ReceiverDirection;
	}
	else if( m_Orientation == INWARD )
	{
		candidate_directions = m_EmitterDirection;
	}
	else
	{
		// Should never be reached
		throw std::runtime_error( "Directivity orientation is invalid" );
	}

	// Minimize angular distance / Maximize dot product
	size_t direction_idx = minimize_angular_distance( direction, candidate_directions );

	// Create and return IHTA::Directivity::TransferFunction using m_Data at found indices and m_FrequencyBins
	TransferFunction tf;
	tf.direction = candidate_directions[direction_idx];
	tf.size      = m_N;
	tf.frequency = std::valarray<double>( m_N );
	tf.value     = std::valarray<std::complex<double>>( m_N );

	size_t start_index;
	if( m_ChannelComposition == MONAURAL && m_Orientation == OUTWARD )
	{
		start_index = get_flat_index( 0, direction_idx, 0 );
	}
	else if( m_ChannelComposition == BINAURAL && m_Orientation == INWARD )
	{
		start_index = get_flat_index( direction_idx, (int)ear, 0 );
	}
	else
	{
		// Should not be reachd as long as input files conform to their convention
		throw std::runtime_error( "The combination of channel configuration and orientation is not supported." );
	}
	for( size_t i = 0; i < m_N; i++ )
	{
		tf.frequency[i] = m_FrequencyBins[i];
		tf.value[i]     = m_DataTF[start_index + i];
	}
	return std::make_unique<TransferFunction>( tf );
}

size_t IHTA::Directivity::DirectivityInterfaceSOFA::get_flat_index( const size_t measurement, const size_t receiver, const size_t sample )
{
	if( receiver > m_R - 1 || sample > m_N - 1 )
	{
		throw std::runtime_error( "One of the indices passed is too large." );
	}
	size_t flat_index = ( measurement * m_R + receiver ) * m_N + sample;

	return flat_index;
}

size_t IHTA::Directivity::DirectivityInterfaceSOFA::minimize_angular_distance( Direction target_direction, std::vector<Direction>& candidate_directions )
{
	auto target = convert_spherical_to_cartesian( target_direction.azimuth, target_direction.elevation );

	// Minimize angular distance / Maximize dot product
	float dot_max             = 0;
	size_t best_candidate_idx = -1;
	for( size_t i = 0; i < candidate_directions.size( ); i++ )
	{
		auto candidate = convert_spherical_to_cartesian( candidate_directions[i].azimuth, candidate_directions[i].elevation );
		float dot      = candidate[0] * target[0] + candidate[1] * target[1] + candidate[2] * target[2];
		if( dot > dot_max )
		{
			dot_max            = dot;
			best_candidate_idx = i;
		}
	}

	if( dot_max == 0 || best_candidate_idx == -1 )
	{
		return -1;
	}
	else
	{
		return best_candidate_idx;
	}
}