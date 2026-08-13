#include "directivity_SOFA.hpp"

#include <iostream>
#include <limits>
#include <netcdf>
#include <numbers>

netCDF::NcVar nc_get_var( const netCDF::NcFile& nc_file, const std::string& name );
netCDF::NcGroupAtt nc_get_att( const netCDF::NcFile& nc_file, const std::string& name );

std::vector<double> import_sofa_positions( const netCDF::NcVar& nc_var, size_t num );
bool check_dimensionality( std::vector<netCDF::NcDim>& dims_file, std::vector<std::vector<std::reference_wrapper<size_t>>>& vec_dims_conv );
bool check_dimensionality( std::vector<netCDF::NcDim>& dims_file, std::vector<std::reference_wrapper<size_t>>& dims_conv );

std::unique_ptr<const IHTA::Directivity::ImpulseResponse> IHTA::Directivity::DirectivityInterfaceSOFA::get_impulse_response( const Direction& direction,
                                                                                                                             const size_t channel ) const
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
	std::array<double, 3> matched_position;

	find_closest_direction( ret_index, matched_position, direction );

	// Create and return IHTA::Directivity::ImpulseResponse using m_Data at found indices
	auto impulse_response           = std::make_unique<ImpulseResponse>( );
	impulse_response->direction     = convert_position_to_direction( matched_position[0], matched_position[1], matched_position[2] );
	impulse_response->size          = m_N;
	impulse_response->time          = std::valarray<double>( m_N );
	impulse_response->value         = std::valarray<double>( m_N );
	impulse_response->sampling_rate = m_SamplingRate;
	size_t start_index              = get_flat_index( ret_index, channel );

	for( size_t i = 0; i < m_N; i++ )
	{
		impulse_response->time[i]  = i / m_SamplingRate;
		impulse_response->value[i] = m_DataIR[start_index + i];
	}

	return impulse_response;
}

std::unique_ptr<const IHTA::Directivity::TransferFunction> IHTA::Directivity::DirectivityInterfaceSOFA::get_transfer_function( const Direction& direction,
                                                                                                                               const size_t channel ) const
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
	std::array<double, 3> matched_position;

	find_closest_direction( ret_index, matched_position, direction );

	// Create and return IHTA::Directivity::TransferFunction using m_Data at found indices and m_FrequencyBins
	auto transfer_function       = std::make_unique<TransferFunction>( );
	transfer_function->direction = convert_position_to_direction( matched_position[0], matched_position[1], matched_position[2] );
	transfer_function->size      = m_N;
	transfer_function->frequency = std::valarray<double>( m_N );
	transfer_function->value     = std::valarray<std::complex<double>>( m_N );
	size_t start_index           = get_flat_index( ret_index, channel );

	for( size_t i = 0; i < m_N; i++ )
	{
		transfer_function->frequency[i] = m_FrequencyBins[i];
		transfer_function->value[i]     = m_DataTF[start_index + i];
	}
	return transfer_function;
}

void IHTA::Directivity::DirectivityInterfaceSOFA::find_closest_direction( size_t& ret_index, std::array<double, 3>& matched_position, Direction direction ) const
{
	// Check validity of direction
	const auto pi        = std::numbers::pi_v<float>;
	bool azimuth_valid   = 0 <= direction.azimuth && direction.azimuth <= 2 * pi;
	bool elevation_valid = -pi / 2 <= direction.elevation && direction.elevation <= pi / 2;
	if( !( azimuth_valid && elevation_valid ) )
	{
		throw std::runtime_error( "The given direction was invalid: ( " + std::to_string( direction.azimuth ) + ", " + std::to_string( direction.elevation ) + " )" );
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
		throw std::runtime_error( "Impossible error: Directivity orientation is invalid." );
	}

	auto target_vec = convert_direction_to_position( direction.azimuth, direction.elevation );
	nanoflann::KNNResultSet<double> result_set( 1 );
	double ret_distance_sqr;
	result_set.init( &ret_index, &ret_distance_sqr );

	canditate_positions->index->findNeighbors( result_set, &target_vec[0] );
	matched_position = canditate_positions->m_data->at( ret_index );
}

size_t IHTA::Directivity::DirectivityInterfaceSOFA::get_flat_index( const size_t index, const size_t channel, const size_t sample ) const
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
		// Should never be reached
		throw std::runtime_error( "Impossible error: Directivity orientation is invalid." );
	}

	if( receiver > m_R - 1 || sample > m_N - 1 )
	{
		throw std::runtime_error( "One of the indices passed is too large." );
	}
	size_t flat_index = ( measurement * m_R + receiver ) * m_N + sample;

	return flat_index;
}

std::unique_ptr<const IHTA::Directivity::DirectivityInterface> IHTA::Directivity::load_directivity_sofa( std::filesystem::path directivity_file )
{
	netCDF::NcFile nc_file;
	try
	{
		nc_file.open( directivity_file.string( ), netCDF::NcFile::read );
	}
	catch( netCDF::exceptions::NcException& e )
	{
		throw std::runtime_error( "Could not read file: " + std::string( e.what( ) ) );
	}

	/*
	    valid conventions:

	    --- Impulse Responses ---
	    SimpleFreeFieldHRIR (v0.4 -> v1.0)
	    ~~FreeFieldHRIR (v1.0)~~

	    --- Transfer Functions ---
	    SimpleFreeFieldHRTF (v1.0)
	    ~~FreeFieldHRTF (v1.0)~~
	    FreeFieldDirectivityTF (v1.0 -> v1.1)
	    */

	size_t E = -1, R = -1, M = -1, N = -1, C = 3, I = 1;
	std::vector<SOFAConvention> valid_conventions = { { "SimpleFreeFieldHRIR",
		                                                { "1.0" },
		                                                Domain::TIME,
		                                                Orientation::INWARD,
		                                                { M, R, N },
		                                                { { I, C }, { M, C } },
		                                                { { E, C, I }, { E, C, M } },
		                                                { { I, C }, { M, C } },
		                                                { { R, C, I }, { R, C, M } },
		                                                DimensionDefiner::EMITTER,
		                                                DimensionDefiner::RECEIVER,
		                                                DimensionDefiner::DATA_IR,
		                                                DimensionDefiner::DATA_IR },
		                                              /* { "FreeFieldHRIR",
		                                                { "1.0" },
		                                                Domain::TIME,
		                                                Orientation::INWARD,
		                                                { M, R, N, E },
		                                                { { I, C }, { M, C } },
		                                                { { I, C }, { E, C, I }, { E, C, M } },
		                                                { { I, C }, { M, C } },
		                                                { { R, C, I }, { R, C, M } },
		                                                DimensionDefiner::DATA_IR,
		                                                DimensionDefiner::DATA_IR,
		                                                DimensionDefiner::DATA_IR,
		                                                DimensionDefiner::DATA_IR }, */
		                                              { "SimpleFreeFieldHRTF",
		                                                { "1.0" },
		                                                Domain::FREQUENCY,
		                                                Orientation::INWARD,
		                                                { M, R, N },
		                                                { { I, C }, { M, C } },
		                                                { { E, C, I }, { E, C, M } },
		                                                { { I, C }, { M, C } },
		                                                { { R, C, I }, { R, C, M } },
		                                                DimensionDefiner::EMITTER,
		                                                DimensionDefiner::RECEIVER,
		                                                DimensionDefiner::DATA_REAL,
		                                                DimensionDefiner::DATA_REAL },
		                                              /* { "FreeFieldHRTF",
		                                                { "1.0" },
		                                                Domain::FREQUENCY,
		                                                Orientation::INWARD,
		                                                { M, R, N, E },
		                                                { { I, C }, { M, C } },
		                                                { { I, C }, { E, C, I }, { E, C, M } },
		                                                { { I, C }, { M, C } },
		                                                { { R, C, I }, { R, C, M } },
		                                                DimensionDefiner::DATA_REAL,
		                                                DimensionDefiner::DATA_REAL,
		                                                DimensionDefiner::DATA_REAL,
		                                                DimensionDefiner::DATA_REAL }, */
		                                              { "FreeFieldDirectivityTF",
		                                                { "1.0", "1.1" },
		                                                Domain::FREQUENCY,
		                                                Orientation::OUTWARD,
		                                                { M, R, N },
		                                                { { I, C }, { M, C } },
		                                                { { I, C }, { M, C }, { E, C }, { E, C, M } },
		                                                { { I, C }, { M, C } },
		                                                { { I, C }, { R, C }, { R, C, M } },
		                                                DimensionDefiner::EMITTER,
		                                                DimensionDefiner::DATA_REAL,
		                                                DimensionDefiner::DATA_REAL,
		                                                DimensionDefiner::DATA_REAL } };

	// Load convention info
	auto nc_convention = nc_get_att( nc_file, "SOFAConventions" );
	std::string convention_name;
	nc_convention.getValues( convention_name );

	auto nc_version = nc_get_att( nc_file, "SOFAConventionsVersion" );
	std::string convention_version;
	nc_version.getValues( convention_version );

	// Check validity of convention
	bool valid = false;
	Domain domain;
	Orientation directivity_orientation;
	SOFAConvention convention;
	for( size_t c_idx = 0; c_idx < valid_conventions.size( ); c_idx++ )
	{
		if( valid_conventions[c_idx].name != convention_name )
		{
			continue;
		}

		convention = valid_conventions[c_idx];

		auto valid_versions = convention.valid_versions;

		if( /* version not in valid_versions */ std::find( valid_versions.begin( ), valid_versions.end( ), convention_version ) == valid_versions.end( ) )
		{
			throw std::runtime_error( "The SOFA convention is supported but version " + convention_version + " is not." );
		}

		// Verify domain / data type
		netCDF::NcGroupAtt nc_data_type = nc_file.getAtt( "DataType" );
		if( nc_convention.isNull( ) )
		{
			throw std::runtime_error( "The provided file does not provide the data type as per convention." );
		}
		domain = convention.domain;
		std::string data_type;
		nc_data_type.getValues( data_type );
		if( domain == Domain::TIME && data_type != "FIR" || domain == Domain::FREQUENCY && data_type != "TF" )
		{
			throw std::runtime_error( "The data type provided by the file does not match the SOFA convention " + convention_name + "." );
		}

		directivity_orientation = convention.orientation;

		valid = true;
		break;
	}
	if( valid == false )
	{
		throw std::runtime_error( "The SOFA convention '" + convention_name + "' is not supported." );
	}

	// Create and populate directivity object with data of file
	auto directivity = std::make_unique<IHTA::Directivity::DirectivityInterfaceSOFA>( );

	// Store metadata
	directivity->m_FileName       = directivity_file.filename( ).string( );
	directivity->m_SofaConvention = convention_name + " v" + convention_version;
	directivity->m_Domain         = domain;
	directivity->m_Orientation    = directivity_orientation;

	// Import data
	std::vector<netCDF::NcDim> nc_data_dims;
	if( domain == Domain::FREQUENCY )
	{
		// Get and store the frequency bins for the transfer function
		auto nc_frequency_bins = nc_get_var( nc_file, "N" );

		size_t num_bins              = nc_frequency_bins.getDim( 0 ).getSize( );
		directivity->m_FrequencyBins = std::vector<double>( num_bins );

		nc_frequency_bins.getVar( directivity->m_FrequencyBins.data( ) );

		// Get data vectors
		auto nc_data_real = nc_get_var( nc_file, "Data.Real" );
		auto nc_data_imag = nc_get_var( nc_file, "Data.Imag" );

		// Check dimensions
		nc_data_dims = nc_data_real.getDims( );
		if( nc_data_dims != nc_data_imag.getDims( ) )
		{
			throw std::runtime_error( "The provided real and imaginary data do not have the same size." );
		}
		if( nc_data_dims.size( ) != convention.dimensionality_data.size( ) )
		{
			throw std::runtime_error( "The provided data does not have the correct number of dimensions." );
		}

		size_t data_num_measurements = nc_data_dims[0].getSize( );
		size_t data_num_receivers    = nc_data_dims[1].getSize( );
		size_t data_num_frequencies  = nc_data_dims[2].getSize( );

		if( data_num_frequencies != num_bins )
		{
			throw std::runtime_error( "The number of frequencies does not match the frequency dimension in the corresponding data." );
		}

		if( convention.definition_M == DimensionDefiner::DATA_REAL )
		{
			M = data_num_measurements;
		}
		if( convention.definition_R == DimensionDefiner::DATA_REAL )
		{
			R = data_num_receivers;
		}
		if( convention.definition_N == DimensionDefiner::DATA_REAL )
		{
			N = data_num_frequencies;
		}

		size_t data_size = data_num_measurements * data_num_receivers * data_num_frequencies;

		std::vector<double> tmp_data_real( data_size );
		std::vector<double> tmp_data_imag( data_size );

		// nc_data_real.getVar( start, count, tmp_data_real.data( ) );
		// nc_data_imag.getVar( start, count, tmp_data_imag.data( ) );
		nc_data_real.getVar( tmp_data_real.data( ) );
		nc_data_imag.getVar( tmp_data_imag.data( ) );

		// Store complex data vector
		directivity->m_DataTF = std::vector<std::complex<double>>( data_size );
		for( size_t i = 0; i < data_size; i++ )
		{
			directivity->m_DataTF[i] = std::complex<double>( tmp_data_real[i], tmp_data_imag[i] );
		}
	}
	else if( domain == Domain::TIME )
	{
		// Get sampling rate
		auto nc_sampling_rate = nc_get_var( nc_file, "Data.SamplingRate" );
		nc_sampling_rate.getVar( &directivity->m_SamplingRate );

		// Get data
		auto nc_data = nc_get_var( nc_file, "Data.IR" );

		nc_data_dims = nc_data.getDims( );
		if( nc_data_dims.size( ) != convention.dimensionality_data.size( ) )
		{
			throw std::runtime_error( "The provided data does not have the correct number of dimensions." );
		}

		size_t data_num_measurements = nc_data_dims[0].getSize( );
		size_t data_num_receivers    = nc_data_dims[1].getSize( );
		size_t data_num_samples      = nc_data_dims[2].getSize( );

		if( convention.definition_M == DimensionDefiner::DATA_IR )
		{
			M = data_num_measurements;
		}
		if( convention.definition_R == DimensionDefiner::DATA_IR )
		{
			R = data_num_receivers;
		}
		if( convention.definition_N == DimensionDefiner::DATA_IR )
		{
			N = data_num_samples;
		}

		std::vector<double> data( data_num_measurements * data_num_receivers * data_num_samples );
		nc_data.getVar( data.data( ) );

		// Get data delay
		auto nc_data_delay      = nc_get_var( nc_file, "Data.Delay" );
		auto nc_data_delay_dims = nc_data_delay.getDims( );
		if( nc_data_delay_dims.size( ) != 2 )
		{
			throw std::runtime_error( "The provided data delay does not have the correct number of dimensions." );
		}

		size_t delay_num_measurements = nc_data_delay_dims[0].getSize( );
		size_t delay_num_receivers    = nc_data_delay_dims[1].getSize( );

		if( delay_num_measurements != 1 && delay_num_measurements != data_num_measurements || delay_num_receivers != data_num_receivers )
		{
			throw std::runtime_error( "The dimensions of data delay do not match the dimensions of the data." );
		}

		std::vector<double> data_delay( delay_num_measurements * delay_num_receivers );
		nc_data_delay.getVar( data_delay.data( ) );

		// Apply delay to data
		for( size_t r = 0; r < data_num_receivers; r++ )
		{
			for( size_t m = 0; m < data_num_measurements; m++ )
			{
				size_t data_index       = ( m * data_num_receivers + r ) * data_num_samples /* + 0 */;
				size_t data_delay_index = ( delay_num_measurements == 1 ? 0 : m ) * data_num_receivers + r;

				size_t num_delayed_samples = data_delay[data_delay_index];
				data.insert( data.begin( ) + data_index, num_delayed_samples, 0.0 );
			}
		}

		// Store (delayed) data
		directivity->m_DataIR = data;
	}
	else
	{
		// Should not be reached!
		throw std::runtime_error( "Impossible error: The determined domain is not valid." );
	}

	// Get positions

	auto nc_sources          = nc_get_var( nc_file, "SourcePosition" );
	auto nc_source_dims      = nc_sources.getDims( );
	const size_t num_sources = nc_source_dims[0].getSize( );

	auto nc_emitters          = nc_get_var( nc_file, "EmitterPosition" );
	auto nc_emitter_dims      = nc_emitters.getDims( );
	const size_t num_emitters = nc_emitter_dims[0].getSize( );
	if( convention.definition_E == DimensionDefiner::EMITTER )
	{
		E = num_emitters;
	}

	auto nc_listeners          = nc_get_var( nc_file, "ListenerPosition" );
	auto nc_listener_dims      = nc_listeners.getDims( );
	const size_t num_listeners = nc_listener_dims[0].getSize( );

	auto nc_receivers          = nc_get_var( nc_file, "ReceiverPosition" );
	auto nc_receiver_dims      = nc_receivers.getDims( );
	const size_t num_receivers = nc_receiver_dims[0].getSize( );
	if( convention.definition_R == DimensionDefiner::RECEIVER )
	{
		R = num_receivers;
	}

	// Check dimensionality

	if( !check_dimensionality( nc_data_dims, convention.dimensionality_data ) )
	{
		throw std::runtime_error( "The dimensionality of the data does not conform to the convention." );
	}
	if( !check_dimensionality( nc_source_dims, convention.dimensionality_source ) )
	{
		throw std::runtime_error( "The dimensionality of the sources does not conform to the convention." );
	}
	if( !check_dimensionality( nc_emitter_dims, convention.dimensionality_emitter ) )
	{
		throw std::runtime_error( "The dimensionality of the emitters does not conform to the convention." );
	}
	if( !check_dimensionality( nc_listener_dims, convention.dimensionality_listener ) )
	{
		throw std::runtime_error( "The dimensionality of the listeners does not conform to the convention." );
	}
	if( !check_dimensionality( nc_receiver_dims, convention.dimensionality_receiver ) )
	{
		throw std::runtime_error( "The dimensionality of the receivers does not conform to the convention." );
	}

	// Set conventional dimensions

	directivity->m_E = E;
	directivity->m_R = R;
	directivity->m_M = M;
	directivity->m_N = N;
	if( directivity_orientation == Orientation::OUTWARD )
	{
		directivity->m_NumChannels = M;
	}
	if( directivity_orientation == Orientation::INWARD )
	{
		directivity->m_NumChannels = R;
	}

	// Import positions

	auto source_positions   = import_sofa_positions( nc_sources, num_sources );
	auto emitter_positions  = import_sofa_positions( nc_emitters, num_emitters );
	auto listener_positions = import_sofa_positions( nc_listeners, num_listeners );
	auto receiver_positions = import_sofa_positions( nc_receivers, num_receivers );

	// Merge positions into single emitter positions set

	// Emitters
	auto tmp_EmitterPosition = std::vector<std::array<double, 3>>( num_sources * num_emitters );
	for( size_t i_src = 0; i_src < num_sources; i_src++ )
	{
		for( size_t i_emt = 0; i_emt < num_emitters; i_emt++ )
		{
			tmp_EmitterPosition[i_src] =
			    normalize( source_positions[3 * i_src + 0] + emitter_positions[3 * i_emt + 0], source_positions[3 * i_src + 1] + emitter_positions[3 * i_emt + 1],
			               source_positions[3 * i_src + 2] + emitter_positions[3 * i_emt + 2] );
		}
	}
	directivity->m_EmitterPosition = std::make_unique<KDTreePositions>( 3, std::make_shared<std::vector<std::array<double, 3>>>( tmp_EmitterPosition ) );
	directivity->m_NumEmitters     = num_sources;

	// Receivers
	auto tmp_ReceiverPosition = std::vector<std::array<double, 3>>( num_listeners * num_receivers );

	for( size_t i_lis = 0; i_lis < num_listeners; i_lis++ )
	{
		for( size_t i_rec = 0; i_rec < num_receivers; i_rec++ )
		{
			tmp_ReceiverPosition[i_rec] =
			    normalize( listener_positions[3 * i_lis + 0] + receiver_positions[3 * i_rec], listener_positions[3 * i_lis + 1] + receiver_positions[3 * i_rec + 1],
			               listener_positions[3 * i_lis + 2] + receiver_positions[3 * i_rec + 2] );
		}
	}
	directivity->m_ReceiverPosition = std::make_unique<KDTreePositions>( 3, std::make_shared<std::vector<std::array<double, 3>>>( tmp_ReceiverPosition ) );
	directivity->m_NumReceivers     = num_receivers;

	// Return directivity
	return directivity;
}

IHTA::Directivity::Direction IHTA::Directivity::convert_position_to_direction( double x, double y, double z )
{
	// Desmos:
	// A_{rctan2}\left(y,x\right)=\left\{x\ge0:\arctan\left(\frac{y}{x}\right),xy\le0:\arctan\left(\frac{y}{x}\right)+\pi,\ x<0:\arctan\left(\frac{y}{x}\right)-\pi\right\}

	if( x == 0 && y == 0 && z == 0 )
	{
		// return { NaN, NaN };
		return { std::numeric_limits<float>::quiet_NaN( ), std::numeric_limits<float>::quiet_NaN( ) };
	}

	const auto pi = std::numbers::pi_v<float>;

	float az;
	if( x != 0 || y != 0 )
	{
		az = atan2( -y, -x ) + pi;
	}
	else
	{
		// az = NaN;
		az = std::numeric_limits<float>::quiet_NaN( );
	}

	float el = atan2( z, sqrt( x * x + y * y ) );

	return { az, el };
}

std::array<double, 3> IHTA::Directivity::convert_direction_to_position( double azimuth, double elevation )
{
	if( std::isnan( azimuth ) )
	{
		if( std::isnan( elevation ) )
		{
			return std::array<double, 3> { std::numeric_limits<double>::quiet_NaN( ), std::numeric_limits<double>::quiet_NaN( ),
				                           std::numeric_limits<double>::quiet_NaN( ) };
		}
		azimuth = 0;
	}

	double x = cos( azimuth ) * cos( elevation );
	double y = sin( azimuth ) * cos( elevation );
	double z = sin( elevation );

	return { x, y, z };
}

std::array<double, 3> IHTA::Directivity::normalize( double x, double y, double z )
{
	double length = sqrt( x * x + y * y + z * z );
	return { x / length, y / length, z / length };
}

netCDF::NcVar nc_get_var( const netCDF::NcFile& nc_file, const std::string& name )
{
	auto nc_var = nc_file.getVar( name );
	if( nc_var.isNull( ) )
	{
		throw std::runtime_error( "The provided file does not provide the variable '" + name + "'." );
	}
	return nc_var;
}

netCDF::NcGroupAtt nc_get_att( const netCDF::NcFile& nc_file, const std::string& name )
{
	auto nc_att = nc_file.getAtt( name );
	if( nc_att.isNull( ) )
	{
		throw std::runtime_error( "The provided file does not provide the attribute '" + name + "'." );
	}
	return nc_att;
}

std::vector<double> import_sofa_positions( const netCDF::NcVar& nc_var, size_t num )
{
	const auto pi = std::numbers::pi_v<float>;
	std::vector<double> positions( num * 3 );
	nc_var.getVar( positions.data( ) );

	auto nc_var_type = nc_var.getAtt( "Type" );
	std::string type;
	nc_var_type.getValues( type );

	if( type != "cartesian" )
	{
		if( type == "spherical" )
		{
			auto nc_var_unit = nc_var.getAtt( "Units" );
			std::string unit;
			nc_var_unit.getValues( unit );

			for( size_t i = 0; i < positions.size( ) / 3; i++ )
			{
				float azimuth   = positions[3 * i];
				float elevation = positions[3 * i + 1];

				if( unit != "radians, radians, meter" || unit != "radians, radians, metre" )
				{
					if( unit == "degree, degree, meter" || unit == "degree, degree, metre" )
					{
						azimuth   = azimuth * pi / 180;
						elevation = elevation * pi / 180;
					}
					else
					{
						throw std::runtime_error( "Unsupported unit '" + unit + "'." );
					}
				}

				auto cart            = IHTA::Directivity::convert_direction_to_position( azimuth, elevation );
				positions[3 * i]     = cart[0];
				positions[3 * i + 1] = cart[1];
				positions[3 * i + 2] = cart[2];
			}
		}
		else
		{
			throw std::runtime_error( "Unsupported coordinates type '" + type + "'." );
		}
	}

	return positions;
}

bool check_dimensionality( std::vector<netCDF::NcDim>& dims_file, std::vector<std::vector<std::reference_wrapper<size_t>>>& vec_dims_conv )
{
	size_t num_dims_conv = vec_dims_conv.size( );
	for( auto& dims_conv: vec_dims_conv )
	{
		if( check_dimensionality( dims_file, dims_conv ) )
		{
			return true;
		}
	}

	return false;
}

bool check_dimensionality( std::vector<netCDF::NcDim>& dims_file, std::vector<std::reference_wrapper<size_t>>& dims_conv )
{
	// Number of dimensions cannot be smaller than expected
	if( dims_file.size( ) < dims_conv.size( ) )
	{
		return false;
	}

	// If number of dimensions is larger than expected make sure extra dimensions are 1!
	for( size_t i_dim = dims_conv.size( ) + 1; i_dim < dims_file.size( ); i_dim++ )
	{
		if( dims_file[i_dim].getSize( ) != 1 )
		{
			return false;
		}
	}

	// Check each dimension size
	for( size_t i_dim = 0; i_dim < dims_conv.size( ); i_dim++ )
	{
		if( dims_conv[i_dim].get( ) != dims_file[i_dim].getSize( ) )
		{
			return false;
		}
	}

	// All dimensions check out
	return true;
}