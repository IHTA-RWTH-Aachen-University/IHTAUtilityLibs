#include "IHTA/Directivity/directivity_SOFA.hpp"

#include <catch2/catch_test_macros.hpp>
#include <fstream>
#include <numbers>
#include <sstream>
#include <string>

TEST_CASE( "Load Directivity" )
{
	const auto pi             = std::numbers::pi_v<float>;
	const float cmp_tolerance = 0.001;

	// @TODO: Constant for relative path? -> "./resources/"
	std::string path_resources = "C:/Users/Tillmann/Documents/libraries/ihtautilitylibs/IHTADirectivity/tests/resources/";

	std::vector<std::string> file_names = {
		// "ITA_Dodecahedron.sofa",             // directivity 1.0!
		"mit_kemar_large_pinna.sofa",       // hrir
		"FABIAN_HRIR_measured_HATO_0.sofa", // hrir
		"SimpleFreeFieldHRTF_1.0.sofa",     // hrtf
		"FreeFieldHRTF_2.0.sofa",           // hrtf
		// "Trumpet_modern_a4_fortissimo.sofa", // directivity 1.0!
		"FreeFieldDirectivityTF_1.1.sofa", // directivity
		"qu_kemar_anechoic_0.5m.sofa",     // hrir
		"qu_kemar_anechoic_all.sofa"       // hrir(s)
	};

	for( size_t i = 0; i < file_names.size( ); i++ )
	{
		auto directivity = IHTA::Directivity::load_directivity( path_resources + file_names[i] );
		REQUIRE( directivity != nullptr );

		IHTA::Directivity::Direction direction = { 3.6, 0 };

		auto tf = directivity->get_transfer_function( direction );
		auto ir = directivity->get_impulse_response( direction );
	}

	// Use test_directivity to verify correct values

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

		bool direction_eq = abs( direction.azimuth - tf->direction.azimuth ) <= cmp_tolerance && abs( direction.elevation - tf->direction.elevation ) <= cmp_tolerance;
		INFO( "For direction " + std::to_string( i_dir ) + ":\nExtracted direction:\t(" + std::to_string( tf->direction.azimuth ) + ", " +
		      std::to_string( tf->direction.elevation ) + ")\nExpected direction:\t(" + std::to_string( direction.azimuth ) + ", " +
		      std::to_string( direction.elevation ) + ")" );
		CHECK( direction_eq );

		REQUIRE( tf->size == values[i_dir].size( ) );
		for( size_t i_val = 0; i_val < values[i_dir].size( ); i_val++ )
		{
			double value_extr = tf->value[i_val].real( );
			double value_cmp  = values[i_dir][i_val];
			bool value_eq     = abs( value_extr - value_cmp ) <= cmp_tolerance;
			INFO( "For direction " + std::to_string( i_dir ) + " and index " + std::to_string( i_val ) + ":\nExtracted value:\t" + std::to_string( value_extr ) +
			      "\nExpected value:\t" + std::to_string( value_cmp ) );
		}
	}
}