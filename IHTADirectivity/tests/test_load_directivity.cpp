#include "IHTA/Directivity/directivity_SOFA.hpp"

#include <catch2/catch_test_macros.hpp>
#include <fstream>
#include <numbers>
#include <sstream>
#include <string>


// @TODO: Constant for relative path? -> "./resources/"
std::string path_resources = "C:/Users/Tillmann/Documents/libraries/ihtautilitylibs/IHTADirectivity/tests/resources/";

TEST_CASE( "Load SOFA" )
{
	const auto pi                 = std::numbers::pi_v<float>;
	const float dir_cmp_tolerance = 0.000001; // float precision

	SECTION( "Verifiy metadata on real data sets" )
	{
		// default values, determined via sofar
		// filename, TF/IR, num bins/samples, num emitters, num receivers, num channels (measurements or left/right)
		std::vector<std::tuple<std::string, std::string, size_t, size_t, size_t, size_t>> sofas = { { "ITA_Dodecahedron.sofa", "TF", 31, 1, 614, 3 },
			                                                                                        { "mit_kemar_large_pinna.sofa", "IR", 512, 710, 2, 2 },
			                                                                                        { "FABIAN_HRIR_measured_HATO_0.sofa", "IR", 256, 11950, 2, 2 },
			                                                                                        { "SimpleFreeFieldHRTF_1.0.sofa", "TF", 4, 1550, 2, 2 },
			                                                                                        { "FreeFieldHRTF_2.0.sofa", "TF", 129, 2354, 2, 2 },
			                                                                                        { "FreeFieldDirectivityTF_1.1.sofa", "TF", 31, 1, 614, 3 },
			                                                                                        { "Trumpet_modern_a4_fortissimo.sofa", "TF", 45, 1, 32, 1 },
			                                                                                        { "qu_kemar_anechoic_0.5m.sofa", "FIR", 2048, 360, 2, 2 } };

		for( size_t i = 0; i < sofas.size( ); i++ )
		{
			auto directivity = IHTA::Directivity::load_directivity( path_resources + std::get<0>( sofas[i] ) );
			REQUIRE( directivity != nullptr );

			IHTA::Directivity::Direction direction = { 0, 0 };

			// Check number of bins / samples using dummy direction
			if( std::get<1>( sofas[i] ) == "TF" )
			{
				auto tf = directivity->get_transfer_function( direction );
				{
					INFO( "Expecting a transfer function but none is returned." );
					REQUIRE( tf != nullptr );
				}
				{
					size_t num_bins_exp = std::get<2>( sofas[i] );
					INFO( "Expected " + std::to_string( num_bins_exp ) + " bins\nReceived " + std::to_string( tf->size ) + " bins" );
					CHECK( tf->size == num_bins_exp );
				}
			}

			else if( std::get<1>( sofas[i] ) == "IR" )
			{
				auto ir = directivity->get_impulse_response( direction );
				{
					INFO( "Expecting an impulse response but none is returned." );
					REQUIRE( ir != nullptr );
				}
				{
					size_t num_samples_exp = std::get<2>( sofas[i] );
					INFO( "Expected " + std::to_string( num_samples_exp ) + " samples\nReceived " + std::to_string( ir->size ) + " samples" );
					CHECK( ir->size == num_samples_exp );
				}
			}

			// Check number of emitters and receivers
			{
				size_t num_emitters_exp = std::get<3>( sofas[i] );
				INFO( "Expected " + std::to_string( num_emitters_exp ) + " emitters\nReceived " + std::to_string( directivity->m_NumEmitters ) + " emitters" );
				CHECK( directivity->m_NumEmitters == num_emitters_exp );
			}
			{
				size_t num_receiver_exp = std::get<4>( sofas[i] );
				INFO( "Expected " + std::to_string( num_receiver_exp ) + " receivers\nReceived " + std::to_string( directivity->m_NumEmitters ) + " receivers" );
				CHECK( directivity->m_NumReceivers == num_receiver_exp );
			}

			// Check number of channels
			{
				size_t num_channels_exp = std::get<5>( sofas[i] );
				INFO( "Expected " + std::to_string( directivity->m_NumChannels ) + " emitters\nReceived " + std::to_string( num_channels_exp ) + " emitters" );
				CHECK( num_channels_exp == directivity->m_NumChannels );
			}

			// Check availability of all channels
			for( size_t i_chn = 0; i_chn < std::get<5>( sofas[i] ); i_chn++ )
			{
				if( std::get<1>( sofas[i] ) == "TF" )
				{
					auto tf = directivity->get_transfer_function( direction, i_chn );
					CHECK( tf != nullptr );
				}
				else if( std::get<1>( sofas[i] ) == "IR" )
				{
					auto ir = directivity->get_impulse_response( direction, i_chn );
					CHECK( ir != nullptr );
				}
			}
		}
	}

	// Use test_directivity to verify correct values
	SECTION( "Verifiy values" )
	{
		// Read data values from csv
		std::string file_path = path_resources + "test_directivity_values.csv";
		std::ifstream file( file_path, std::ios::binary );
		if( !file.is_open( ) )
		{
			throw std::runtime_error( "Could not open file: " + std::string( file_path ) );
		}

		std::string line;
		std::vector<float> azimuth, elevation;
		std::vector<std::vector<double>> values;
		while( file >> line )
		{
			std::stringstream line_stream( line );

			std::string value;
			std::getline( line_stream, value, ',' );
			azimuth.push_back( std::stof( value ) / 180 * pi );
			std::getline( line_stream, value, ',' );
			elevation.push_back( std::stof( value ) / 180 * pi );

			std::vector<double> values_cur;
			while( std::getline( line_stream, value, ',' ) )
			{
				values_cur.push_back( std::stod( value ) );
			}
			values.push_back( values_cur );
		}

		// Read test_directivity
		auto directivity = IHTA::Directivity::load_directivity( path_resources + "test_directivity.sofa" );
		REQUIRE( directivity != nullptr );

		for( size_t i_dir = 0; i_dir < values.size( ); i_dir++ )
		{
			IHTA::Directivity::Direction direction = { azimuth[i_dir], elevation[i_dir] };
			if( direction.elevation >= 1.5707 || direction.elevation <= -1.5707 )
			{
				i_dir += 0;
			}
			auto tf = directivity->get_transfer_function( direction );

			bool direction_eq =
			    abs( direction.azimuth - tf->direction.azimuth ) <= dir_cmp_tolerance && abs( direction.elevation - tf->direction.elevation ) <= dir_cmp_tolerance;
			INFO( "For direction " + std::to_string( i_dir ) + ":\nExtracted direction:\t(" + std::to_string( tf->direction.azimuth ) + ", " +
			      std::to_string( tf->direction.elevation ) + ")\nExpected direction:\t(" + std::to_string( direction.azimuth ) + ", " +
			      std::to_string( direction.elevation ) + ")" );
			CHECK( direction_eq );

			REQUIRE( tf->size == values[i_dir].size( ) );
			for( size_t i_val = 0; i_val < values[i_dir].size( ); i_val++ )
			{
				double value_extr = tf->value[i_val].real( );
				double value_cmp  = values[i_dir][i_val];
				bool value_eq     = value_extr == value_cmp;
				INFO( "For direction " + std::to_string( i_dir ) + " and index " + std::to_string( i_val ) + ":\nExtracted value:\t" + std::to_string( value_extr ) +
				      "\nExpected value:\t" + std::to_string( value_cmp ) );
				CHECK( value_eq );
			}
		}
	}
}

TEST_CASE( "Load DAFF" )
{
	std::vector<std::tuple<std::string, std::string, size_t, size_t, size_t, size_t>> daffs = { { "ITAKunstkopfAcademicFreeFieldEqualized.v17.ir.daff", "X", 0, 0, 0, 0 },
		                                                                                        { "ITAKunstkopfAcademicStandard.v17.ir.daff", "X", 0, 0, 0, 0 } };

	auto directivity = IHTA::Directivity::load_directivity( path_resources + std::get<0>( daffs[0] ) );
}