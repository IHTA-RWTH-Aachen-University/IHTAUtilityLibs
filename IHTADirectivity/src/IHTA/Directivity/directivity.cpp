#include "IHTA/Directivity/directivity.hpp"

#include "directivity_DAFF.hpp"
#include "directivity_SOFA.hpp"

#include <netcdf>
#include <numbers>

netCDF::NcVar nc_get_var( const netCDF::NcFile& nc_file, const std::string& name );
netCDF::NcGroupAtt nc_get_att( const netCDF::NcFile& nc_file, const std::string& name );

std::unique_ptr<IHTA::Directivity::DirectivityInterface> IHTA::Directivity::load_directivity( std::filesystem::path directivity_file )
{
	std::filesystem::path ext = directivity_file.extension( );
	netCDF::NcFile nc_file;
	try
	{
		nc_file.open( directivity_file.string( ), netCDF::NcFile::read );
	}
	catch( netCDF::exceptions::NcException& e )
	{
		throw std::runtime_error( "Could not read file: " + std::string( e.what( ) ) );
	}

	if( ext.string( ) == ".sofa" )
	{
		/*
		valid conventions:

		--- Impulse Responses ---
		SimpleFreeFieldHRIR (v0.4 -> v1.0) -> binaural
		FreeFieldHRIR (v1.0) -> binaural

		--- Transfer Functions ---
		SimpleFreeFieldHRTF (v1.0) -> binaural
		FreeFieldHRTF (v1.0) -> binaural
		FreeFieldDirectivityTF (v1.0 -> v1.1) -> monaural
		*/

		std::vector<std::tuple<std::string, std::vector<std::string>, Domain, ChannelComposition, DirectivityOrientation>> valid_conventions = {
			{ "SimpleFreeFieldHRIR", { "1.0" }, TIME, BINAURAL, INWARD },
			{ "FreeFieldHRIR", { "1.0" }, TIME, BINAURAL, INWARD },
			{ "SimpleFreeFieldHRTF", { "1.0" }, FREQUENCY, BINAURAL, INWARD },
			{ "FreeFieldHRTF", { "1.0" }, FREQUENCY, BINAURAL, INWARD },
			{ "FreeFieldDirectivityTF", { /* "1.0", */ "1.1" }, FREQUENCY, MONAURAL, OUTWARD }
		};

		// Load convention info
		auto nc_convention = nc_get_att( nc_file, "SOFAConventions" );
		std::string convention;
		nc_convention.getValues( convention );

		auto nc_version = nc_get_att( nc_file, "SOFAConventionsVersion" );
		std::string version;
		nc_version.getValues( version );

		// Check validity of convention
		bool valid = false;
		Domain domain;
		ChannelComposition channel_composition;
		DirectivityOrientation directivity_orientation;
		for( size_t c_idx = 0; c_idx < valid_conventions.size( ); c_idx++ )
		{
			if( std::get<std::string>( valid_conventions[c_idx] ) != convention )
			{
				continue;
			}

			auto valid_versions = std::get<std::vector<std::string>>( valid_conventions[c_idx] );

			if( /* version not in valid_versions */ std::find( valid_versions.begin( ), valid_versions.end( ), version ) == valid_versions.end( ) )
			{
				throw std::runtime_error( "The convention is supported but its version (" + version + ") is not." );
			}

			// Verify domain / data type
			netCDF::NcGroupAtt nc_data_type = nc_file.getAtt( "DataType" );
			if( nc_convention.isNull( ) )
			{
				throw std::runtime_error( "The provided file ('" + directivity_file.string( ) + "') does not provide the data type as per convention." );
			}
			domain = std::get<Domain>( valid_conventions[c_idx] );
			std::string data_type;
			nc_data_type.getValues( data_type );
			if( domain == TIME && data_type != "FIR" || domain == FREQUENCY && data_type != "TF" )
			{
				throw std::runtime_error( "The data type provided by the file ('" + directivity_file.string( ) + "') does not match the provided convention (" +
				                          convention + ")" );
			}

			channel_composition     = std::get<ChannelComposition>( valid_conventions[c_idx] );
			directivity_orientation = std::get<DirectivityOrientation>( valid_conventions[c_idx] );

			valid = true;
			break;
		}
		if( valid == false )
		{
			throw std::runtime_error( "The convention '" + convention + "' is not supported." );
		}

		// Create and populate directivity object with data of file
		auto directivity = std::make_unique<IHTA::Directivity::DirectivityInterfaceSOFA>( );

		// Store file name
		directivity->m_FileName = directivity_file.filename( ).string( );

		directivity->m_Domain             = domain;
		directivity->m_ChannelComposition = channel_composition;
		directivity->m_Orientation        = directivity_orientation;

		if( domain == FREQUENCY )
		{
			// Get and store the frequency bins for the transfer function
			auto nc_frequency_bins = nc_file.getVar( "N" );
			if( nc_frequency_bins.isNull( ) )
			{
				throw std::runtime_error( "The provided file ('" + directivity_file.string( ) + "') does not provide frequency bins." );
			}

			size_t num_bins              = nc_frequency_bins.getDim( 0 ).getSize( );
			directivity->m_FrequencyBins = std::vector<double>( num_bins );

			nc_frequency_bins.getVar( directivity->m_FrequencyBins.data( ) );
			directivity->m_N = num_bins;

			// Get data vectors
			auto nc_data_real = nc_get_var( nc_file, "Data.Real" );
			auto nc_data_imag = nc_get_var( nc_file, "Data.Imag" );

			// Check dimensions
			auto nc_data_dims = nc_data_real.getDims( );
			if( nc_data_dims != nc_data_imag.getDims( ) )
			{
				throw std::runtime_error( "The provided real and imaginary data in the file ('" + directivity_file.string( ) + "') do not have the same size." );
			}
			if( nc_data_dims.size( ) != 3 )
			{
				throw std::runtime_error( "The provided real and imaginary data in the file ('" + directivity_file.string( ) +
				                          "') do not have the right dimensionality." );
			}

			size_t data_num_measurements = nc_data_dims[0].getSize( );
			size_t data_num_receivers    = nc_data_dims[1].getSize( );
			size_t data_num_frequencies  = nc_data_dims[2].getSize( );

			// Number of measurements should be 1! All other measurements are discarded.
			if( data_num_measurements != 1 )
			{
				std::cerr << "The provided data in the file ('" << directivity_file.string( )
				          << "') contains more than one measurement. All but the first measurement will be discared!\n";
			}

			directivity->m_M = data_num_measurements;
			directivity->m_R = data_num_receivers;
			if( data_num_frequencies != num_bins )
			{
				throw std::runtime_error( "The number of frequency does not match the frequency dimension in the corresponding data." );
			}

			std::vector<size_t> start = { 0, 0, 0 };
			std::vector<size_t> count;
			size_t data_size;
			if( directivity_orientation == OUTWARD )
			{
				// (i) Source directivities only differ in receiver direction, multiple measurements are ignored
				data_size = data_num_receivers * data_num_frequencies;
				count     = { 1, data_num_receivers, data_num_frequencies };
			}
			else if( directivity_orientation == INWARD )
			{
				// (i) HRTFs and HRIRs are addressed by a combination of source and receiver (each measurement resembles a source)
				data_size = data_num_measurements * data_num_receivers * data_num_frequencies;
				count     = { data_num_measurements, data_num_receivers, data_num_frequencies };
			}

			std::vector<double> tmp_data_real( data_size );
			std::vector<double> tmp_data_imag( data_size );

			nc_data_real.getVar( start, count, tmp_data_real.data( ) );
			nc_data_imag.getVar( start, count, tmp_data_imag.data( ) );

			// Store complex data vector
			directivity->m_DataTF = std::vector<std::complex<double>>( data_size );
			for( size_t i = 0; i < data_size; i++ )
			{
				directivity->m_DataTF[i] = std::complex<double>( tmp_data_real[i], tmp_data_imag[i] );
			}
		}
		else if( domain == TIME )
		{
			// Get sampling rate
			auto nc_sampling_rate = nc_get_var( nc_file, "Data.SamplingRate" );
			nc_sampling_rate.getVar( &directivity->m_SamplingRate );

			// Get data
			auto nc_data = nc_get_var( nc_file, "Data.IR" );

			auto nc_data_dims = nc_data.getDims( );
			if( nc_data_dims.size( ) != 3 )
			{
				throw std::runtime_error( "The provided data in the file ('" + directivity_file.string( ) + "') does not have the right dimensionality." );
			}

			size_t data_num_measurements = nc_data_dims[0].getSize( );
			size_t data_num_receivers    = nc_data_dims[1].getSize( );
			size_t data_num_samples      = nc_data_dims[2].getSize( );

			directivity->m_M = data_num_measurements;
			directivity->m_R = data_num_receivers;
			directivity->m_N = data_num_samples;

			std::vector<double> data( data_num_measurements * data_num_receivers * data_num_samples );
			nc_data.getVar( data.data( ) );

			// Get data delay
			auto nc_data_delay      = nc_get_var( nc_file, "Data.Delay" );
			auto nc_data_delay_dims = nc_data_delay.getDims( );
			if( nc_data_delay_dims.size( ) != 2 )
			{
				throw std::runtime_error( "The provided data delay in the file ('" + directivity_file.string( ) + "') does not have the right dimensionality." );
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
			throw std::runtime_error( "The determined domain is not valid." );
		}

		// Get emitter directions
		auto nc_sources  = nc_get_var( nc_file, "SourcePosition" );
		auto nc_emitters = nc_get_var( nc_file, "EmitterPosition" );

		auto nc_source_dims = nc_sources.getDims( );
		// The directivity should have 1 source (or as many as there are measurements) with 3 coordinates (each)!
		if( ( nc_source_dims[0].getSize( ) != 1 && nc_source_dims[0].getSize( ) != directivity->m_M ) || nc_source_dims[1].getSize( ) != 3 )
		{
			throw std::runtime_error( "The source positions in the file ('" + directivity_file.string( ) + "') do not have the right dimensionality." );
		}

		auto nc_emitter_dims = nc_emitters.getDims( );
		// The source of the directivity should have at least 1 emitter with 3 coordinates (each) and if given the number of measurements must match the data
		// dimensions!
		if( nc_emitter_dims[0].getSize( ) < 1 || nc_emitter_dims[1].getSize( ) != 3 ||
		    ( nc_source_dims.size( ) > 2 && nc_source_dims[2].getSize( ) != directivity->m_M ) )
		{
			throw std::runtime_error( "The emitter positions in the file ('" + directivity_file.string( ) + "') do not have the right dimensionality." );
		}

		const size_t num_sources = nc_source_dims[0].getSize( );
		std::vector<double> source_positions( num_sources * 3 );
		nc_sources.getVar( source_positions.data( ) );

		auto nc_sources_type = nc_sources.getAtt( "Type" );
		std::string sources_type;
		nc_sources_type.getValues( sources_type );

		if( sources_type != "cartesian" )
		{
			if( sources_type == "spherical" )
			{
				for( size_t i = 0; i < source_positions.size( ) / 3; i++ )
				{
					std::vector<double> cart    = convert_spherical_to_cartesian_deg( source_positions[3 * i], source_positions[3 * i + 1], source_positions[3 * i + 2] );
					source_positions[3 * i]     = cart[0];
					source_positions[3 * i + 1] = cart[1];
					source_positions[3 * i + 2] = cart[2];
				}
			}
			else
			{
				throw std::runtime_error( "Unsupported position type." );
			}
		}

		const size_t num_emitters = nc_emitter_dims[0].getSize( );
		directivity->m_E          = num_emitters;
		std::vector<double> emitter_positions( num_emitters * 3 );
		nc_emitters.getVar( emitter_positions.data( ) );

		auto nc_emitters_type = nc_emitters.getAtt( "Type" );
		std::string emitters_type;
		nc_emitters_type.getValues( emitters_type );

		if( emitters_type != "cartesian" )
		{
			if( emitters_type == "spherical" )
			{
				for( size_t i = 0; i < emitter_positions.size( ) / 3; i++ )
				{
					std::vector<double> cart = convert_spherical_to_cartesian_deg( emitter_positions[3 * i], emitter_positions[3 * i + 1], emitter_positions[3 * i + 2] );
					emitter_positions[3 * i] = cart[0];
					emitter_positions[3 * i + 1] = cart[1];
					emitter_positions[3 * i + 2] = cart[2];
				}
			}
			else
			{
				throw std::runtime_error( "Unsupported position type." );
			}
		}

		auto tmp_EmitterPosition = std::vector<std::vector<double>>( num_sources * num_emitters );
		for( size_t i_src = 0; i_src < num_sources; i_src++ )
		{
			for( size_t i_emt = 0; i_emt < num_emitters; i_emt++ )
			{
				tmp_EmitterPosition[i_src] =
				    normalize( source_positions[3 * i_src + 0] + emitter_positions[3 * i_emt + 0], source_positions[3 * i_src + 1] + emitter_positions[3 * i_emt + 1],
				               source_positions[3 * i_src + 2] + emitter_positions[3 * i_emt + 2] );
			}
		}
		directivity->m_EmitterPosition = std::make_unique<KDTreePositions>( 3, std::make_shared<std::vector<std::vector<double>>>( tmp_EmitterPosition ) );
		directivity->m_NumEmitters     = num_sources;

		// Get receiver directions
		auto nc_listeners = nc_get_var( nc_file, "ListenerPosition" );
		auto nc_receivers = nc_get_var( nc_file, "ReceiverPosition" );

		auto nc_listener_dims = nc_listeners.getDims( );
		// The directivity should have 1 listener (or as many as there are measurements) with 3 coordinates (each)!
		if( ( nc_listener_dims[0].getSize( ) != 1 && nc_listener_dims[0].getSize( ) != directivity->m_M ) || nc_listener_dims[1].getSize( ) != 3 )
		{
			throw std::runtime_error( "The listener positions in the file ('" + directivity_file.string( ) + "') do not have the right dimensionality." );
		}

		auto nc_receiver_dims = nc_receivers.getDims( );
		// The listener of the directivity should have as many receivers as the data dimension suggests with 3 coordinates (each)!
		if( nc_receiver_dims[0].getSize( ) != directivity->m_R || nc_receiver_dims[1].getSize( ) != 3 )
		{
			throw std::runtime_error( "The receiver positions in the file ('" + directivity_file.string( ) + "') do not have the right dimensionality." );
		}

		const size_t num_listeners = nc_listener_dims[0].getSize( );
		std::vector<double> listener_positions( num_listeners * 3 );
		nc_listeners.getVar( listener_positions.data( ) );

		auto nc_listeners_type = nc_listeners.getAtt( "Type" );
		std::string listeners_type;
		nc_listeners_type.getValues( listeners_type );

		if( listeners_type != "cartesian" )
		{
			if( listeners_type == "spherical" )
			{
				for( size_t i = 0; i < listener_positions.size( ) / 3; i++ )
				{
					std::vector<double> cart =
					    convert_spherical_to_cartesian_deg( listener_positions[3 * i], listener_positions[3 * i + 1], listener_positions[3 * i + 2] );
					listener_positions[3 * i]     = cart[0];
					listener_positions[3 * i + 1] = cart[1];
					listener_positions[3 * i + 2] = cart[2];
				}
			}
			else
			{
				throw std::runtime_error( "Unsupported position type." );
			}
		}

		const size_t num_receivers = nc_receiver_dims[0].getSize( );
		std::vector<double> receiver_positions( num_receivers * 3 );
		nc_receivers.getVar( receiver_positions.data( ) );

		auto nc_receivers_type = nc_receivers.getAtt( "Type" );
		std::string receivers_type;
		nc_receivers_type.getValues( receivers_type );

		if( receivers_type != "cartesian" )
		{
			if( receivers_type == "spherical" )
			{
				for( size_t i = 0; i < receiver_positions.size( ) / 3; i++ )
				{
					std::vector<double> cart =
					    convert_spherical_to_cartesian_deg( receiver_positions[3 * i], receiver_positions[3 * i + 1], receiver_positions[3 * i + 2] );
					receiver_positions[3 * i]     = cart[0];
					receiver_positions[3 * i + 1] = cart[1];
					receiver_positions[3 * i + 2] = cart[2];
				}
			}
			else
			{
				throw std::runtime_error( "Unsupported position type." );
			}
		}

		auto tmp_ReceiverPosition = std::vector<std::vector<double>>( num_listeners * num_receivers );

		for( size_t i_lis = 0; i_lis < num_listeners; i_lis++ )
		{
			for( size_t i_rec = 0; i_rec < num_receivers; i_rec++ )
			{
				tmp_ReceiverPosition[i_rec] =
				    normalize( listener_positions[3 * i_lis + 0] + receiver_positions[3 * i_rec], listener_positions[3 * i_lis + 1] + receiver_positions[3 * i_rec + 1],
				               listener_positions[3 * i_lis + 2] + receiver_positions[3 * i_rec + 2] );
			}
		}
		directivity->m_ReceiverPosition = std::make_unique<KDTreePositions>( 3, std::make_shared<std::vector<std::vector<double>>>( tmp_ReceiverPosition ) );
		directivity->m_NumReceivers     = num_receivers;

		return directivity;
	}
	else if( ext.compare( ".daff" ) )
	{
		auto directivity = std::make_unique<IHTA::Directivity::DirectivityInterfaceDAFF>( );

		// read data using ??

		return directivity;
	}
	else
	{
		return nullptr;
	}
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

std::vector<double> IHTA::Directivity::convert_spherical_to_cartesian_deg( double azimuth_deg, double elevation_deg, double radius /* = 1 */ )
{
	if( std::isnan( azimuth_deg ) )
	{
		if( std::isnan( elevation_deg ) )
		{
			return std::vector<double>( 3, std::numeric_limits<double>::quiet_NaN( ) );
		}
		azimuth_deg = 0;
	}
	const auto pi = std::numbers::pi_v<float>;
	azimuth_deg   = azimuth_deg * pi / 180;
	elevation_deg = elevation_deg * pi / 180;

	double x = radius * cos( azimuth_deg ) * cos( elevation_deg );
	double y = radius * sin( azimuth_deg ) * cos( elevation_deg );
	double z = radius * sin( elevation_deg );

	return { x, y, z };
}

std::vector<double> IHTA::Directivity::convert_spherical_to_cartesian( double azimuth, double elevation, double radius /* = 1 */ )
{
	if( std::isnan( azimuth ) )
	{
		if( std::isnan( elevation ) )
		{
			return std::vector<double>( 3, std::numeric_limits<double>::quiet_NaN( ) );
		}
		azimuth = 0;
	}

	double x = radius * cos( azimuth ) * cos( elevation );
	double y = radius * sin( azimuth ) * cos( elevation );
	double z = radius * sin( elevation );

	return { x, y, z };
}

std::vector<double> IHTA::Directivity::normalize( double x, double y, double z )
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