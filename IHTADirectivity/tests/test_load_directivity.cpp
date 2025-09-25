#include "IHTA/Directivity/directivity_SOFA.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE( "Load Directivity" )
{
	std::string path_to_file = "C:/Users/Tillmann/Documents/libraries/ihtautilitylibs/IHTADirectivity/tests/resources/";
	std::string file_name    = "ITA_Dodecahedron.sofa"; // directivity
	// std::string file_name    = "Trumpet_modern_a4_fortissimo.sofa"; // directivity
	// std::string file_name    = "Trumpet_modern_et_ff_a4_rawData.sofa"; // directivity
	// std::string file_name    = "Trumpet_modern_et_ff_all_tensorData.sofa"; // directivity
	// std::string file_name    = "mit_kemar_large_pinna.sofa"; // hrtf
	// @Q: relative paths?
	auto directivity = IHTA::Directivity::load_directivity( path_to_file + file_name );
	REQUIRE( directivity != nullptr );


	// auto ir = directivity->get_impulse_response( { 0, 0 } );
	auto tf = directivity->get_transfer_function( { 1.4, 1.57 } );

	// auto t = ir.value( ).time[5];
	// auto v = ir.value( ).value[5];
}