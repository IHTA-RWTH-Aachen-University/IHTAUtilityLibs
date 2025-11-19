#include "directivity_SOFA.hpp"

#include <iostream>
#include <limits>
#include <numbers>

std::unique_ptr<IHTA::Directivity::ImpulseResponse> IHTA::Directivity::DirectivityInterfaceSOFA::get_impulse_response( const Direction& direction, const size_t channel )
{
	if( m_Domain != Domain::TIME )
	{
		return nullptr;
	}

	if( m_NumChannels <= channel )
	{
		std::cout << "Channel ID is too large. Only " << m_NumChannels << " channels exist.\n";
		return nullptr;
	}

	size_t ret_index;
	std::vector<double> matched_position( 3 );

	find_closest_direction( ret_index, matched_position, direction );

	// Create and return IHTA::Directivity::ImpulseResponse using m_Data at found indices
	ImpulseResponse impulse_response;
	impulse_response.direction = convert_position_to_direction( matched_position[0], matched_position[1], matched_position[2] );
	impulse_response.size      = m_N;
	impulse_response.time      = std::valarray<double>( m_N );
	impulse_response.value     = std::valarray<double>( m_N );

	size_t start_index = get_flat_index( ret_index, channel );

	for( size_t i = 0; i < m_N; i++ )
	{
		impulse_response.time     = i / m_SamplingRate; // @Q: 'i / m_SamplingRate' OR '( i + 1 ) / m_SamplingRate'?
		impulse_response.value[i] = m_DataIR[start_index + i];
	}

	return std::make_unique<ImpulseResponse>( impulse_response );
}

std::unique_ptr<IHTA::Directivity::TransferFunction> IHTA::Directivity::DirectivityInterfaceSOFA::get_transfer_function( const Direction& direction,
                                                                                                                         const size_t channel )
{
	if( m_Domain != Domain::FREQUENCY )
	{
		return nullptr;
	}

	if( m_NumChannels <= channel )
	{
		std::cout << "Channel ID is too large. Only " << m_NumChannels << " channels exist.\n";
		return nullptr;
	}

	size_t ret_index;
	std::vector<double> matched_position( 3 );

	find_closest_direction( ret_index, matched_position, direction );

	// Create and return IHTA::Directivity::TransferFunction using m_Data at found indices and m_FrequencyBins
	TransferFunction transfer_function;
	transfer_function.direction = convert_position_to_direction( matched_position[0], matched_position[1], matched_position[2] );
	transfer_function.size      = m_N;
	transfer_function.frequency = std::valarray<double>( m_N );
	transfer_function.value     = std::valarray<std::complex<double>>( m_N );

	size_t start_index = get_flat_index( ret_index, channel );

	for( size_t i = 0; i < m_N; i++ )
	{
		transfer_function.frequency[i] = m_FrequencyBins[i];
		transfer_function.value[i]     = m_DataTF[start_index + i];
	}
	return std::make_unique<TransferFunction>( transfer_function );
}

void IHTA::Directivity::DirectivityInterfaceSOFA::find_closest_direction( size_t& ret_index, std::vector<double>& matched_position, Direction direction )
{
	// Check validity of direction
	const auto pi        = std::numbers::pi_v<float>;
	bool azimuth_valid   = 0 <= direction.azimuth && direction.azimuth < 2 * pi;
	bool elevation_valid = -pi / 2 <= direction.elevation && direction.elevation <= pi / 2;
	if( !( azimuth_valid && elevation_valid ) )
	{
		throw std::runtime_error( "Direction was invalid." );
	}

	std::shared_ptr<KDTreePositions> canditate_positions;
	if( m_Orientation == Orientation::OUTWARD )
	{
		canditate_positions = m_ReceiverPosition;
	}
	else if( m_Orientation == Orientation::INWARD )
	{
		canditate_positions = m_EmitterPosition;
	}
	else
	{
		// Should never be reached
		throw std::runtime_error( "Directivity orientation is invalid" );
	}

	auto target_vec = convert_direction_to_position( direction.azimuth, direction.elevation );
	nanoflann::KNNResultSet<double> result_set( 1 );
	double ret_distance_sqr;
	result_set.init( &ret_index, &ret_distance_sqr );

	canditate_positions->index->findNeighbors( result_set, &target_vec[0] );
	matched_position = canditate_positions->m_data->at( ret_index );
}

size_t IHTA::Directivity::DirectivityInterfaceSOFA::get_flat_index( const size_t index, const size_t channel, const size_t sample )
{
	size_t measurement, receiver;
	if( m_Orientation == Orientation::OUTWARD )
	{
		measurement = channel;
		receiver    = index;
	}
	else if( m_Orientation == Orientation::INWARD )
	{
		measurement = index;
		receiver    = channel;
	}
	else
	{
		// Should not be reachd as long as input files conform to their convention
		throw std::runtime_error( "The combination of channel configuration and orientation is not supported." );
	}

	if( receiver > m_R - 1 || sample > m_N - 1 )
	{
		throw std::runtime_error( "One of the indices passed is too large." );
	}
	size_t flat_index = ( measurement * m_R + receiver ) * m_N + sample;

	return flat_index;
}